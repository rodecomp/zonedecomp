// PCMsg.obj: CPC's message handlers (base build PDB; no source): the item server's replies, the CM_ messages a
// character gets, the property and race tolerance changes, and the rune, poison and gunslinger-class making requests.
#include "AegisChanges.h"
#include "GameNames.h"
#include "PartyBookingPacket.h"
#include <string.h>
#include <vector>
#include <map>
#include "PC.h"
#include "TestTrace.h"
#include "CVarLenPacketPtr.h"
#include "CListPacket.h"
#include "SkillID.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "Skill.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "MAKABLEITEM_INFO.h"
#include "CRACE_INFO.h"
#include "RuneItemInfo.h"
#include "NewPoisonItemInfo.h"
#include "SKcastingTMvar.h"
#include "CSKCastingApplyObjMgr.h"
#include <stdlib.h>
#include "ZoneScript.h"
#include "ITZMsg.h"
#include "NPCMercenaryV2.h"
#include "ZGuildMgr.h"
#include <set>
#include <utility>
#include "ZoneEnums.h"
#include "RoomMgr.h"
#include "Item.h"
#include "PCItem.h"
#include "MapRes.h"
#include "PCPacketHandlerPackets.h"  // REPAIRITEM_INFO
#include "C2CharacterServerClient.h"
#include "ItemServer/specialitemmgr.h"
#include "CMapInfoMgr.h"
#include "NCriticalErrorLog.h"
#include <new>
#include "CStoreAssistant.h"
extern int w_index;  // specialitemmgr.cpp: the place of the item in use

#define g_characterMgr (*InstanceCCharacterMgr())
#include "ScriptFunc.h"

// the account is taken out of the property's walk list

// OFFSET: 0x00509A6A
// FUNCTION: fn_05741
void RemovePropertyWalkList(std::map<unsigned short, fatsovector<unsigned long> >* map, unsigned short key,
	unsigned long value)
{
	std::map<unsigned short, fatsovector<unsigned long> >::iterator it = map->find(key);
	if (it == map->end())
		return;
	std::vector<unsigned long>::iterator i = std::find(it->second.begin(), it->second.end(), value);
	if (i != it->second.end())
		it->second.erase(i);
}

// CSKCastingApplyObjMgr::m_cpSelf: friends only
class AegisPcmsgApplyer
{
public:
	static const SKcastingTMvarStuff::CApply* Get(unsigned int type)
	{
		return CSKCastingApplyObjMgr::GetObj()->GetApplyer(type);
	}
};

namespace
{
// the item's skill-use cost changes by an amount or a permill while the effect lasts
void operationFUNC_ADD_SFCT_CONSUME_AMOUNT(CActor* actor, int id, int value, int)
{
	actor->SetEffective(EFST_FIXEDCASTINGTM_REDUCE, id, 1, value, 0, 0);
}

void operationFUNC_ADD_SFCT_CONSUME_PERMILL(CActor* actor, int id, int value, int)
{
	actor->SetEffective(EFST_FIXEDCASTINGTM_REDUCE, id, 1, 0, value, 0);
}

// the equipped item's fixed casting time changes by an amount or a permill
// base: the 3rd argument (p[1], negated by the "sub" commands) is the amount and the 4th (p[2]) the applyer type
void operationFUNC_ADD_SFCT_EQUIP_AMOUNT(CActor* actor, int id, int value, int applyType)
{
	SKcastingTMvarStuff::CIdentity identity(SKcastingTMvarStuff::IDENTITY_ITEM, id);
	actor->FixedSKcastingTMPropertyAmountAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(
		new (std::nothrow) SKcastingTMvarStuff::CItem(identity, AegisPcmsgApplyer::Get(applyType), value)));
}

void operatorFUNC_ADD_SFCT_EQUIP_PERMILL(CActor* actor, int id, int value, int applyType)
{
	SKcastingTMvarStuff::CIdentity identity(SKcastingTMvarStuff::IDENTITY_ITEM, id);
	actor->FixedSKcastingTMPropertyPermillAdd(std::tr1::shared_ptr<SKcastingTMvarStuff::CItem>(
		new (std::nothrow) SKcastingTMvarStuff::CItem(identity, AegisPcmsgApplyer::Get(applyType), value)));
}

// and what the equipped item changed goes again
void operatorFUNC_DEL_SFCT_EQUIP_AMOUNT(CActor* actor, int id)
{
	actor->FixedSKcastingTMPropertyAmountRemove(SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_ITEM, id));
}

void operatorFUNC_DEL_SFCT_EQUIP_PERMILL(CActor* actor, int id)
{
	actor->FixedSKcastingTMPropertyPermillRemove(SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_ITEM, id));
}
}

namespace
{
// the item server's command as OnMsgFromItemServer reads it: parameters at +0..+0x10, the function at +0x14 (ASB7:
// 64-bit parameters, the function at +0x28: 0x506e18)
struct AegisPcmsg58ItzMsg
{
	AEGIS_ITZPAR par[5];
	int func;
	int unknown2c;
	int par6;
};

// CLASS_INFO (12 bytes; CharacterInfo::classInfo is an int[18] here): a short field at the given byte offset
__forceinline short& AegisPcmsg58ClassInfoShort(CharacterInfo& info, int cls, int offset)
{
	return *reinterpret_cast<short*>(reinterpret_cast<char*>(&info.classInfo[cls * 3]) + offset);
}

}

// INLINED
inline bool operator==(const DisappearAmount& in_lhs, const DisappearAmount& in_rhs)
{
	return in_lhs.ITEMID == in_rhs.ITEMID;
}

// OFFSET: 0x00506E18
// FUNCTION: fn_05737
void CPC::OnMsgFromItemServer(unsigned long par1, CITZMsg* msg)
{
	AegisPcmsg58ItzMsg* m = reinterpret_cast<AegisPcmsg58ItzMsg*>(msg);
	AEGIS_ITZPAR* p = m->par;
	switch (m->func)
	{
	case SF_dec:
		p[1] = -p[1];
	case SF_inc:
		switch (p[0])
		{
		case 0xd: UpdateParameterValue(VAR_STRAMOUNT, p[1]); break;
		case 0xe: UpdateParameterValue(VAR_AGIAMOUNT, p[1]); break;
		case 0xf: UpdateParameterValue(VAR_VITAMOUNT, p[1]); break;
		case 0x10: UpdateParameterValue(VAR_INTAMOUNT, p[1]); break;
		case 0x11: UpdateParameterValue(VAR_DEXAMOUNT, p[1]); break;
		case 0x12: UpdateParameterValue(VAR_LUKAMOUNT, p[1]); break;
		case 0x31: UpdateParameterValue((unsigned short)p[0], p[1]); break;
		case 0x33:
			m_fvars_PerfectDodge.Set((int)p[1]);
			m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, GetPlusAvoidableSucPerOnClient());
			break;
		case 0x34:
			m_characterInfo.criPercent += p[1];
			UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
			m_pcClientUpdater.NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
			break;
		}
		break;
	case SF_EnableSkill:
		m_pcSkill.AddSkillFromItemServer((unsigned short)p[0], p[1], 1, -1);
		break;
	case SF_DisableSkill:
		m_pcSkill.DeleteSkillFromItemServer((unsigned short)p[0], p[1]);
		if (p[0] == 10)
			ResetEffectState(EFFECTSTATE_SIGHT);
		if (p[0] == 0x33 || p[0] == 0xbb9)
			ResetEffectState(EFFECTSTATE_BURROW);
		else if (p[0] == 0x87)
			ResetEffectState(EFFECTSTATE_HIDING);
		break;
	case SF_Skill:
		if (!m_pcSkill.PreAddSkillFromItemServer((unsigned short)p[0], p[1], 2, (unsigned short)w_index, -1))
			break;
		m_pcSkill.AddSkillFromItemServer((unsigned short)p[0], p[1], 2, -1);
		break;
	case SF_Summon:
		OnSummon(p[0]);
		break;
	case SF_CreateItem:
		if (p[0] != 0)
		{
			ITEMID itemID = (ITEMID)g_summonItemTable.GetRandomMatch(p[0]);
			g_characterMgr.SendMsg(this, this, CM_ADD_ITEM, itemID, 5, 1, MSGpar::CVar());
		}
		break;
	case SF_HealHP:
		if (p[1] == 0)
			UpdateParameterValue(VAR_HP, GetMaxHP() * p[0] / 100);
		else
		{
			const int amount = abs(p[1] - m_HPAmount);
			UpdateParameterValue(VAR_HP, amount + GetMaxHP() * p[0] / 100);
		}
		break;
	case SF_HealSP:
		if (p[1] == 0)
			UpdateParameterValue(VAR_SP, GetMaxSP() * p[0] / 100);
		else
		{
			const int amount = abs(p[1] - m_SPAmount);
			UpdateParameterValue(VAR_SP, amount + GetMaxSP() * p[0] / 100);
		}
		break;
	case SF_HealAll:
		UpdateParameterValue(VAR_HP, GetMaxHP());
		UpdateParameterValue(VAR_SP, GetMaxSP());
		break;
	case SF_Condition:
	{
		int time = 9999;
		if (p[1] != 9999)
			time = p[1] * 1000;
		switch (p[0])
		{
		case 1: case 2: case 3: case 4: case 5: case 6:
		case 7: case 8: case 9: case 10: case 11: case 12:
		case 0x1d: case 0x1e: case 0x1f:
			SetHandicapState(p[0], this, p[2], 0, time, 0, 0);
			break;
		case 0xd:
			SetEffective(EFST_ENDURE, time, 1, 0, 0, 1);
			SetEffective(EFST_ENDURE_MDEF, time, 1, 0, 0, 1);
			break;
		case 0xe:
			if (p[2] == 0x32)
				SetEffective(EFST_MOVHASTE_INFINITY, time, GetEffective(EFST_MOVHASTE_INFINITY, 0) + 0x10, 0, 0, 0);
			else
				SetEffective(EFST_MOVHASTE_INFINITY, time, GetEffective(EFST_MOVHASTE_INFINITY, 0) + 0x19, 0, 0, 0);
			break;
		case 0xf:
			if (p[2] == 10)
				SetEffective(EFST_ATTHASTE_POTION1, time, 10, 0, 0, 0);
			else if (p[2] == 15)
				SetEffective(EFST_ATTHASTE_POTION2, time, 15, 0, 0, 0);
			else if (p[2] == 20)
				SetEffective(EFST_ATTHASTE_POTION3, time, 20, 0, 0, 0);
			else if (p[2] == 25)
				SetEffective(EFST_ATTHASTE_POTION3, time, 13, 0, 0, 0);
			break;
		case 0x10: SetEffective(EFST_MOVESLOW_POTION, time, p[2], 0, 0, 1); break;
		case 0x11: SetEffective(EFST_MOVHASTE_POTION, time, p[2], 0, 0, 0);
			break;
		case 0x12: SetEffectStateTimeInfo(time, 0x10000); break;
		case 0x17:
			if (m_marriageInfo.bMarried != 0)
				SetEffectStateTimeInfo(time, 0x1000);
			break;
		case 0x18: SetEffective(EFST_PLUSATTACKPOWER, time, p[2], 0, 0, 1); break;
		case 0x19: SetEffective(EFST_PLUSMAGICPOWER, time, p[2], 0, 0, 1); break;
		case 0x1a: SetEffective(EFST_CLAIRVOYANCE, time, GetEffective(EFST_CLAIRVOYANCE, 0) + 0x19, 0, 0, 1); break;  // 0x5073e6
		case 0x1b: SetEffective(EFST_MOVHASTE_HORSE, time, p[2], 0, 0, 0); break;
		case 0x1c: SetEffectStateTimeInfo(time, 0x40000); break;
		case 0x26: SetEffectStateTimeInfo(time, 0x8000000); break;  // ASB6 0x4b7349
		case 0x24: SetEffective(EFST_ATTHASTE_CASH, time, p[2], 0, 0, 0); break;
		}
		break;
	}
	case SF_Cure:
		switch (p[0])
		{
		case 1: case 2: case 3: case 4: case 5:
			SetBodyStateTimeInfo(0, 0, 0);
			break;
		case 6: case 7: case 8: case 9: case 10: case 11: case 12:
			SetHealthStateTimeInfo(0, 0, 0);
			break;
		case 0xd:
			ResetEffective(EFST_ENDURE, 0);
			ResetEffective(EFST_ENDURE_MDEF, 0);
			break;
		case 0xe:
			// the base calls ResetEffective (vtable +0x8c) with the lowered value, not UpdateEffective
			if (p[2] == 0x32)
				ResetEffective(EFST_MOVHASTE_INFINITY, GetEffective(EFST_MOVHASTE_INFINITY, 0) - 0x10);
			else
				ResetEffective(EFST_MOVHASTE_INFINITY, GetEffective(EFST_MOVHASTE_INFINITY, 0) - 0x19);
			break;
		case 0x1a:
			ResetEffective(EFST_CLAIRVOYANCE, GetEffective(EFST_CLAIRVOYANCE, 0) - 0x19);  // 0x5074d1
			break;
		}
		break;
	case SF_RaceAddDamage:
		SetRaceInfo(p[0], CRACE_INFO::FIELD_PLUSBYRACE, p[1], 0);
		break;
	case SF_RaceSubDamage:
		SetRaceInfo(p[0], CRACE_INFO::FIELD_PLUSBYRACE, -p[1], 0);
		break;
	case SF_AddAttrTolerace:
		ChangePropertyTolerance(p[0], p[1], p[2]);
		break;
	case SF_SubAttrTolerace:
		ChangePropertyTolerance(p[0], -p[1], p[2]);
		break;
	case SF_AddRaceTolerace:
		ChangeRaceTolerance(p[0], p[1]);
		break;
	case SF_SubRaceTolerace:
		ChangeRaceTolerance(p[0], -p[1]);
		break;
	case SF_SubHealPercent_ITEM:
		p[2] = -p[2];
	case SF_AddHealPercent_ITEM:
		m_pcBattle.SetHealPercent_ITEM((ITEMID)p[1], p[2]);
		break;
	case SF_SubHealAmount_Kill:
		p[1] = -p[1];
	case SF_AddHealAmount_Kill:
		if (p[0] == 5)
			m_pcBattle.m_optionInfo.healHP_Kill += p[1];
		else
			m_pcBattle.m_optionInfo.healSP_Kill += p[1];
		break;
	case SF_SubDamage_Property:
		p[2] = -p[2];
	case SF_AddDamage_Property:
		m_pcBattle.SetDamagePercent_PROP((unsigned short)p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubDamage_SKID:
		p[2] = -p[2];
	case SF_AddDamage_SKID:
		m_pcBattle.SetDamagePercent_SKID((unsigned short)p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubDamage_Name:
		p[2] = -p[2];
	case SF_AddDamage_Name:
		m_pcBattle.SetDamagePercent_MON((unsigned short)p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubDamage_Size:
		p[2] = -p[2];
	case SF_AddDamage_Size:
		if (p[0] == 0)
			m_fvarind_AttackedDamagePercent_Scale.Set((int)p[1], (int)p[2]);
		else
			m_fvarind_AttackDamagePercent_Scale.Set((int)p[1], (int)p[2]);
		break;
	case SF_AddDamage_CRI: m_pcBattle.m_optionInfo.damagePercent_CRI[p[0]] += p[1]; break;
	case SF_SubDamage_CRI: m_pcBattle.m_optionInfo.damagePercent_CRI[p[0]] -= p[1]; break;
	case SF_SubState_MLEATK:
		p[2] = -p[2];
	case SF_AddState_MLEATK:
		m_pcBattle.SetBadState_MLEATK(p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubState_MLEAttacked:
		p[2] = -p[2];
	case SF_AddState_MLEAttacked:
		m_pcBattle.SetBadState_MLEAttacked(p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubState_RANGEATK:
		p[1] = -p[1];
	case SF_AddState_RANGEATK:
		m_pcBattle.SetBadState_ArrowATK(p[0], p[1], 1);
		break;
	case SF_IndestructibleArmor:
		if (p[0] > 0)
			++m_characterInfo.isNeverBreakArmor;
		else
			--m_characterInfo.isNeverBreakArmor;
		break;
	case SF_IndestructibleWeapon:
		if (p[0] > 0)
			++m_characterInfo.isNeverBreakWeapon;
		else
			--m_characterInfo.isNeverBreakWeapon;
		break;
	// attackDamageArmor[1 + p[0]]: the base build indexes from +0x188 of CharacterInfo
	case SF_AddStateTolerace:
		m_fvars_ResistHandicapState.Set((int)p[0], (int)p[1]);
		break;
	case SF_SubStateTolerace:
		m_fvars_ResistHandicapState.Set((int)p[0], -(int)p[1]);
		break;
	case SF_BodyAttribute:
		if (p[0] == 0)
		{
			if (m_pcBattle.m_optionInfo.reservedArmorProperty != 0)
			{
				m_characterPInfo.armor = m_pcBattle.m_optionInfo.reservedArmorProperty;
				m_pcBattle.m_optionInfo.reservedArmorProperty = 0;
			}
			else
				m_characterPInfo.armor = 0;
		}
		else
		{
			if (m_characterPInfo.armor != 0)
				m_pcBattle.m_optionInfo.reservedArmorProperty = m_characterPInfo.armor;
			m_characterPInfo.armor = p[0];
		}
		if (GetEffective(EFST_BENEDICTIO, 0) == 0 && GetEffective(EFST_PROPERTYUNDEAD, 0) == 0)
			SetCurrentState((short)m_characterPInfo.armor);
		break;
	case SF_SubRangeAttackDamage:
		p[1] = -p[1];
	case SF_AddRangeAttackDamage:
		if (p[0] == 0)
			m_fvars_AttackedDamagePercent_RNG.Set((int)p[1]);
		else
			m_fvars_AttackDamagePercent_RNG.Set((int)p[1]);
		break;
	case SF_NoDispell:
	{
		int& noDispel = m_characterInfo.noDispel;
		if (p[0] > 0)
			++noDispel;
		else
			--noDispel;
		if (noDispel < 0)
			noDispel = 0;
		break;
	}
	case SF_AddHPdrain:
		m_characterInfo.HPdrain[0] += p[0];
		m_characterInfo.HPdrain[1] += p[1];
		break;
	case SF_SubHPdrain:
		m_characterInfo.HPdrain[0] -= p[0];
		m_characterInfo.HPdrain[1] -= p[1];
		break;
	case SF_AddSPdrain:
		m_characterInfo.SPdrain[0] += p[0];
		m_characterInfo.SPdrain[1] += p[1];
		break;
	case SF_SubSPdrain:
		m_characterInfo.SPdrain[0] -= p[0];
		m_characterInfo.SPdrain[1] -= p[1];
		break;
	case SF_Magicimmune: m_characterInfo.magicImmune = p[0]; break;
	case SF_NoJamstone:
		if (p[0] > 0)
			++m_characterInfo.noJamstone;
		else
			--m_characterInfo.noJamstone;
		if (m_characterInfo.noJamstone < 0)
			m_characterInfo.noJamstone = 0;
		break;
	case SF_AddMeleeAttackReflect: m_characterInfo.reflectPercent += p[0]; break;
	case SF_SubMeleeAttackReflect: m_characterInfo.reflectPercent -= p[0]; break;
	case SF_PerfectDamage:
		if (p[0] > 0)
			++m_characterInfo.perfectDamage;
		else if (--m_characterInfo.perfectDamage < 0)
			m_characterInfo.perfectDamage = 0;
		break;
	case SF_Reincarnation: m_characterInfo.reinCarnation = p[0]; break;
	case SF_SubSpellCastTime: m_characterInfo.reduceSpellCastTime += p[0]; break;
	case SF_AddSpellCastTime: m_characterInfo.reduceSpellCastTime -= p[0]; break;
	case SF_SplashAttack: m_characterInfo.splashRange = p[0]; break;
	case SF_SubSPconsumption: m_pcBattle.m_reduceSPcostPercent[p[1]] += p[0]; break;  // the second value is the skill, 0 = all (0x507a6b)
	case SF_AddSPconsumption: m_pcBattle.m_reduceSPcostPercent[p[1]] -= p[0]; break;
	case SF_SubExtParam:
		p[2] = -p[2];
	case SF_AddExtParam:
		switch (p[1])
		{
		case 5: case 7: case 0x29:
		case 0x31:
		case 0x36:
		case 0x67: case 0x68: case 0x69: case 0x6a: case 0x6b: case 0x6c: case 0x6d:
		case 0x6e: case 0x6f: case 0x70: case 0x71: case 0x72:
		case 0x8c: case 0xa7: case 0xc8:
		case 0xea: case 0xeb: case 0xec: case 0xed: case 0xee: case 0xef:  // 0x507be5
			UpdateParameterValue((unsigned short)p[1], p[2]);
			break;
		case 0x2d:
			m_characterInfo.plusDEF += p[2];
			UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
			break;
		case 0x2f:
			m_characterInfo.extMagicDefPower += p[2];
			UpdateParameterValue(VAR_MDEFPOWER, 0);
			break;
		case 0x32:
			m_characterInfo.extDodgePercent += p[2];
			UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
			break;
		case 0x33:
			m_fvars_PerfectDodge.Set((int)p[2]);
			m_pcClientUpdater.NotifyParameter(VAR_PLUSAVOIDSUCCESSVALUE, GetPlusAvoidableSucPerOnClient());
			break;
		case 0x34:
			m_characterInfo.criPercent += p[2];
			UpdateParameterValue(VAR_CRITICALSUCCESSVALUE, 0);
			m_pcClientUpdater.NotifyParameter(VAR_CRITICALSUCCESSVALUE, GetCriticalSuccessValue());
			break;
		case 0xcf:  // 0x507bf7
			m_fvarshistory_INC_ItemATK_Percent.Set(0xcf, p[2]);
			break;
		}
		break;
	case SF_SetMakableWpnItemList: OnNotifyMakableWeaponItemList(); break;
	case SF_SetMakableMtlItemList: OnNotifyMakableMetalItemList(); break;
	case SF_StartCapture: StartCapture(p[0]); break;
	case SF_Incubation: OnUseIncubator(); break;
	case SF_SubAtk_DamageWeapon:
		p[1] = -p[1];
	case SF_AddAtk_DamageWeapon:
		m_characterInfo.attackDamageWeapon[p[0]] += p[1];
		break;
	case SF_SubAtk_DamageArmor:
		p[1] = -p[1];
	case SF_AddAtk_DamageArmor:
		m_characterInfo.attackDamageArmor[p[0]] += p[1];
		break;
	case SF_SubReceiveItem_Race:
		p[2] = -p[2];
	case SF_AddReceiveItem_Race:
		m_pcBattle.SetDropItemOfRace_KILL(p[0], (ITEMID)p[1], p[2]);
		break;
	case SF_SubGetItem_Kill:
		p[1] = -p[1];
	case SF_AddGetItem_Kill:
	{
		for (int race = 0; race < CRACE_INFO::RACE_COUNT; ++race)
			m_pcBattle.SetDropItemOfRace_KILL(race, (ITEMID)p[0], p[1]);
		break;
	}
	case SF_SetIgnoreDEFClass:
		++m_characterInfo.classInfo[p[0] * 3];
		break;
	case SF_ResetIgnoreDEFClass:
		--m_characterInfo.classInfo[p[0] * 3];
		break;
	case SF_SetDisappearHPAmount:
	{
		DisappearAmount da;
		da.ITEMID = (ITEMID)p[0];
		da.msTime = p[1] * 1000;
		da.stampTime = timeGetTime() + p[1] * 1000;
		da.Amount = p[2];
		m_disappearHP_ItemList.insert(std::move(da));
		break;
	}
	case SF_ResetDisappearHPAmount:
	{
		DisappearAmount da;
		da.ITEMID = (ITEMID)p[0];
		da.msTime = 0;
		da.stampTime = 0;
		da.Amount = 0;
		std::multiset<DisappearAmount, DisappearAmountPrority>::iterator it =
			std::find(m_disappearHP_ItemList.begin(), m_disappearHP_ItemList.end(), da);
		if (it != m_disappearHP_ItemList.end())
			m_disappearHP_ItemList.erase(it);
		break;
	}
	case SF_SetDisappearSPAmount:
	{
		DisappearAmount da;
		da.ITEMID = (ITEMID)p[0];
		da.msTime = p[1] * 1000;
		da.stampTime = timeGetTime() + p[1] * 1000;
		da.Amount = p[2];
		m_disappearSP_ItemList.insert(std::move(da));
		break;
	}
	case SF_ResetDisappearSPAmount:
	{
		DisappearAmount da;
		da.ITEMID = (ITEMID)p[0];
		da.msTime = 0;
		da.stampTime = 0;
		da.Amount = 0;
		std::multiset<DisappearAmount, DisappearAmountPrority>::iterator it =
			std::find(m_disappearSP_ItemList.begin(), m_disappearSP_ItemList.end(), da);
		if (it != m_disappearSP_ItemList.end())
			m_disappearSP_ItemList.erase(it);
		break;
	}
	case SF_SetAutoSpell:
		if (p[0] == 0)
			ResetEffective(EFST_AUTOSPELL, 0);
		else
			SetEffective(EFST_AUTOSPELL, 9999, p[0], 0, 0, 0);
		break;
	case SF_SetIgnoreDEFRace: case SF_ResetIgnoreDEFRace: case SF_AddAtk_ComaRace: case SF_SubAtk_ComaRace: case SF_AddSPAmount_AtkRace: case SF_SubSPAmount_AtkRace: case SF_AddSPAmount_KillRace: case SF_SubSPAmount_KillRace: case SF_AddEXPPercent_KillRace: case SF_SubEXPPercent_KillRace:
	case SF_RaceAddDamageSelf: case SF_RaceSubDamageSelf: case SF_AddCRIPercent_Race: case SF_SubCRIPercent_Race: case SF_AddMdamage_Race: case SF_SubMdamage_Race: case SF_SetIgnoreMdefRace: case SF_ResetIgnoreMdefRace: case SF_SetIgnoreDefRace_Percent: case SF_ResetIgnoreDefRace_Percent:
		UpdateRaceInfo(m->func, p[0], p[1], p[2]);
		break;
	case SF_SubAtk_Coma:
		p[0] = -p[0];
	case SF_AddAtk_Coma:
		SetRaceInfo(9999, CRACE_INFO::FIELD_COMAPERCENT, (int)p[0], 0);
		break;
	case SF_SubSPAmount_Action:
		p[1] = -p[1];
	case SF_AddSPAmount_Action:
		if (p[0] == 0)
			m_fvars_SPAmount_Action.Set((int)p[1]);
		break;
	case SF_SubSPAmount_Attack:
		p[1] = -p[1];
	case SF_AddSPAmount_Attack:
		SetRaceInfo(9999, CRACE_INFO::FIELD_SPAMOUNT_ATTACK, (int)p[1], (int)p[0]);
		// no break in the original: falls into 0x60
	case SF_SubDestroySP_Attack:
		p[1] = -p[1];
		p[2] = -p[2];
	case SF_AddDestroySP_Attack:
		if (p[0] == 1)
		{
			m_fvars_DestroySP_Probability.Set((int)p[1]);
			m_fvars_DestroySP_Percent.Set((int)p[2]);
		}
		break;
	case SF_ClassSubDamage:
		p[2] = -p[2];
	case SF_ClassAddDamage:
		if (p[1] == 0)
			m_fvarind_AttackedDamage_Class.Set((int)p[0], (int)p[2]);
		else
			m_fvarind_AttackDamage_Class.Set((int)p[0], (int)p[2]);
		break;
	case SF_SetInvestigate: ++m_characterInfo.investigateCount; break;
	case SF_ResetInvestigate: --m_characterInfo.investigateCount; break;
	case SF_ModifyDEF_Fraction:
		m_characterInfo.extDEFPercent = (float)p[0] * m_characterInfo.extDEFPercent / (float)p[1];
		UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
		CPC::NotifyParameter(VAR_VIT, 0);
		break;
	case SF_ModifyMDEF_Fraction:
		m_characterInfo.extMDEFPercent = (float)p[0] * m_characterInfo.extMDEFPercent / (float)p[1];
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		break;
	case SF_AddAllDEF_Fluctuation: m_characterInfo.DEFFluctuation += p[0]; break;
	case SF_SubAllDEF_Fluctuation: m_characterInfo.DEFFluctuation -= p[0]; break;
	case SF_AddAllMDEF_Fluctuation: m_characterInfo.MDEFFluctuation += p[0]; break;
	case SF_SubAllMDEF_Fluctuation: m_characterInfo.MDEFFluctuation -= p[0]; break;
	case SF_SubGuideAttack:
		p[0] = -p[0];
	case SF_AddGuideAttack:
		m_characterInfo.guidedAttackPercent += p[0];
		break;
	case SF_SubChangeMonster:
		p[0] = -p[0];
	case SF_AddChangeMonster:
		m_characterInfo.changeMonPercent += p[0];
		break;
	case SF_SetPushingSkill: m_pcBattle.SetPushingSkill(p[0], p[1]); break;
	case SF_ResetPushingSkill: m_pcBattle.ResetPushingSkill(p[0]); break;
	case SF_GetZeny_Range:
	{
		int zeny = GetServerRandom(p[0], p[1]);
		AddMoney(zeny);
		break;
	}
	case SF_MulticastEffect:
		OnShowEffect(p[0]);
		break;
	case SF_SetAutoSpell2: m_pcBattle.SetAutoSpell2(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_MLEATKED: m_pcBattle.SetAutoSpell2_MLEATKED(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_MLEATKED_Short: m_pcBattle.SetAutoSpell2_MLEATKED_Short(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_MLEATKED_Long: m_pcBattle.SetAutoSpell2_MLEATKED_Long(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_MAGATKED: m_pcBattle.SetAutoSpell2_MAGATKED(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_MLEATK: m_pcBattle.SetAutoSpell2_MLEATK(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_SetAutoSpell2_RANGEATK: m_pcBattle.SetAutoSpell2_RANGEATK(p[0], p[1], p[2], p[3], p[4]); break;
	case SF_ResetAutoSpell2: m_pcBattle.ResetAutoSpell2(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_MLEATKED: m_pcBattle.ResetAutoSpell2_MLEATKED(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_MLEATKED_Short: m_pcBattle.ResetAutoSpell2_MLEATKED_Short(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_MLEATKED_Long: m_pcBattle.ResetAutoSpell2_MLEATKED_Long(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_MAGATKED: m_pcBattle.ResetAutoSpell2_MAGATKED(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_MLEATK: m_pcBattle.ResetAutoSpell2_MLEATK(p[0], p[1], p[2]); break;
	case SF_ResetAutoSpell2_RANGEATK: m_pcBattle.ResetAutoSpell2_RANGEATK(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2: m_pcBattle.PauseAutoSpell2(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_MLEATKED: m_pcBattle.PauseAutoSpell2_MLEATKED(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_MLEATKED_Short: m_pcBattle.PauseAutoSpell2_MLEATKED_Short(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_MLEATKED_Long: m_pcBattle.PauseAutoSpell2_MLEATKED_Long(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_MAGATKED: m_pcBattle.PauseAutoSpell2_MAGATKED(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_MLEATK: m_pcBattle.PauseAutoSpell2_MLEATK(p[0], p[1], p[2]); break;
	case SF_PauseAutoSpell2_RANGEATK: m_pcBattle.PauseAutoSpell2_RANGEATK(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2: m_pcBattle.ResumeAutoSpell2(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_MLEATKED: m_pcBattle.ResumeAutoSpell2_MLEATKED(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_MLEATKED_Short: m_pcBattle.ResumeAutoSpell2_MLEATKED_Short(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_MLEATKED_Long: m_pcBattle.ResumeAutoSpell2_MLEATKED_Long(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_MAGATKED: m_pcBattle.ResumeAutoSpell2_MAGATKED(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_MLEATK: m_pcBattle.ResumeAutoSpell2_MLEATK(p[0], p[1], p[2]); break;
	case SF_ResumeAutoSpell2_RANGEATK: m_pcBattle.ResumeAutoSpell2_RANGEATK(p[0], p[1], p[2]); break;
	case SF_SetReceiveZENY_Kill:
		m_pcBattle.m_optionInfo.receiveZENYInfo.data1 = p[0];
		m_pcBattle.m_optionInfo.receiveZENYInfo.data2 = p[1];
		m_pcBattle.m_optionInfo.receiveZENYInfo.data3 = p[2];
		break;
	case SF_SubCRI_RANGEATK:
		p[0] = -p[0];
	case SF_AddCRI_RANGEATK:
		m_pcBattle.m_optionInfo.plusCRI_RANGE += p[0];
		break;
	case SF_AddGuildEXP:
		if (m_characterInfo.GuildID != 0)
			g_ZGuildMgr.AddGuildExp(m_characterInfo.GuildID, m_characterInfo.characterID, GetServerRandom(p[0], p[1]));
		break;
	case SF_SetReceiveItem_Group:
		if (p[0] == 0)
			memset(m_pcBattle.m_optionInfo.receiveITMGROUP_ID, 0, sizeof(m_pcBattle.m_optionInfo.receiveITMGROUP_ID));
		else
			m_pcBattle.m_optionInfo.receiveITMGROUP_ID[p[0]] = true;
		break;
	case SF_SubReflectMagic:
		p[0] = -p[0];
	case SF_AddReflectMagic:
		m_pcBattle.m_optionInfo.reflectMagic += p[0];
		break;
	case SF_ItemCreate: OnAddItem(p[0], 0, p[1], 0, false, 2); break;
	case SF_AddParameterValue:
		if (p[0] == 1 || p[0] == 2)
			UpdateParameterValue((unsigned short)p[0], p[1]);
		break;
	case SF_EvolutionHomun: m_pcBattle.EvolutionHomun(); break;
	case SF_AddParamTime:
		OnAddParamTimeByFood((unsigned short)p[0], p[2] * 1000, p[1], p[3]);
		break;
	case SF_AddDamageTM_Prop:
		p[2] = -p[2];
	case SF_SubDamageTM_Prop:
		m_pcBattle.SetDamage_PropTM((ITEMID)m->par6, (unsigned short)p[1], p[2], p[3] * 1000, (unsigned short)p[0]);
		break;
	case SF_Cooking: OnCooking((unsigned short)p[0]); break;
	case SF_SubMercenaryFaith: m_pcBattle.m_Mercenary.SubFaith(p[0], p[1]); break;
	case SF_AddMercenaryFaith: m_pcBattle.m_Mercenary.AddFaith(p[0], p[1]); break;
	case SF_Mercenary_Summon: m_pcBattle.MercenaryCall(CPCBattle::CREATE, p[0]); break;
	case SF_Mercenary_HealSP:
	{
		CNpcMercenary* merc = m_pcBattle.GetMercenary();
		if (merc != NULL)
			merc->OnHEAL_SP(p[0]);
		break;
	}
	case SF_Mercenary_HealHP:
	{
		CNpcMercenary* merc = m_pcBattle.GetMercenary();
		if (merc != NULL)
			merc->OnHEAL_HP(p[0]);
		break;
	}
	case SF_Mercenary_Condition:
	{
		CNpcMercenary* merc = m_pcBattle.GetMercenary();
		if (merc != NULL)
		{
			int time = 9999;
			if (p[1] != 9999)
				time = p[1] * 1000;
			if (p[0] == 15)
			{
				if (p[2] == 10)
					merc->SetEffective(EFST_ATTHASTE_POTION1, time, p[2], 0, 0, 0);
				else if (p[2] == 15)
					merc->SetEffective(EFST_ATTHASTE_POTION2, time, p[2], 0, 0, 0);
				else if (p[2] == 20)
					merc->SetEffective(EFST_ATTHASTE_POTION3, time, p[2], 0, 0, 0);
			}
		}
	}
		// no break in the original: falls into 0x226
	case SF_SubReceiveItem_Name:
		p[2] = -p[2];
	case SF_AddReceiveItem_Name:
		m_pcBattle.SetDropItemOfMonster_Kill((unsigned short)p[0], (ITEMID)p[1], p[2]);
		break;
	case SF_Partycall: OnPartyCall(); break;
	case SF_UseBossPerception: OnUseBossPerception(p[0] * 60000); break;
	case SF_SkillToMe: m_pcSkill.AddSkillFromItemServer((unsigned short)p[0], p[1], 2, 4); break;
	case SF_WeaponProperty: SetEffective(EFST_WEAPONPROPERTY, p[1] * 1000, p[0], 0, 0, 1); break;
	case SF_SubNeverknockback:
		p[0] = -p[0];
	case SF_AddNeverknockback:
		m_pcBattle.m_optionInfo.neverKnockBack += (short)p[0];
		break;
	case SF_SubHealValue:
		p[0] = -p[0];
	case SF_AddHealValue:
		m_pcBattle.m_optionInfo.healSkillPercent += (short)p[0];
		break;
	case SF_SubHPAmount_MAGKill:
		p[0] = -p[0];
	case SF_AddHPAmount_MAGKill:
		m_pcBattle.m_optionInfo.healHP_Kill_Magic += p[0];
		break;
	case SF_SubSPAmount_MAGKill:
		p[0] = -p[0];
	case SF_AddSPAmount_MAGKill:
		m_pcBattle.m_optionInfo.healSP_Kill_Magic += p[0];
		break;
	case SF_AddSpellDelay:
		p[0] = -p[0];
	case SF_SubSpellDelay:
		m_characterInfo.reducePostDelay += p[0];
		break;
	case SF_SubSpecificSpellCastTime:
		p[1] = -p[1];
	case SF_AddSpecificSpellCastTime:
		m_pcBattle.SetSkillCastTimePercent((unsigned short)p[0], p[1]);
		break;
	case SF_SubMdamage_Class:
		p[1] = -p[1];
	case SF_AddMdamage_Class:
		AegisPcmsg58ClassInfoShort(m_characterInfo, p[0], 4) += (short)p[1];  // CLASS_INFO::plusMDamagePercent
		break;
	case SF_ResetIgnoreMdefClass:
		p[1] = -p[1];
	case SF_SetIgnoreMdefClass:
		AegisPcmsg58ClassInfoShort(m_characterInfo, p[0], 6) += (short)p[1];  // CLASS_INFO::ignoreMDEFPercent
		break;
	case SF_ResetIgnoreDefClass_Percent:
		p[1] = -p[1];
	case SF_SetIgnoreDefClass_Percent:
		AegisPcmsg58ClassInfoShort(m_characterInfo, p[0], 8) += (short)p[1];  // CLASS_INFO::ignoreDEFPercent
		break;
	case SF_ResetHPAmountTime:
		p[2] = -p[2];
	case SF_SetHPAmountTime:
		m_pcBattle.SetHPAmountTime((ITEMID)p[0], p[1], (short)p[2]);
		break;
	case SF_ResetSPAmountTime:
		p[2] = -p[2];
	case SF_SetSPAmountTime:
		m_pcBattle.SetSPAmountTime((ITEMID)p[0], p[1], (short)p[2]);
		break;
	case SF_SetAutoWeapon: m_pcBattle.AddAutoActItem(0, p[0], (short)p[1], (short)p[2]); break;
	case SF_ResetAutoWeapon: m_pcBattle.SubAutoActItem(0, p[0], (short)p[1], (short)p[2]); break;
	case SF_SetAutoMweapon: m_pcBattle.AddAutoActItem(1, p[0], (short)p[1], (short)p[2]); break;
	case SF_ResetAutoMweapon: m_pcBattle.SubAutoActItem(1, p[0], (short)p[1], (short)p[2]); break;
	case SF_SetAutoAttacked: m_pcBattle.AddAutoActItem(2, p[0], (short)p[1], (short)p[2]); break;
	case SF_ResetAutoAttacked: m_pcBattle.SubAutoActItem(2, p[0], (short)p[1], (short)p[2]); break;
	case SF_SetAutoMAttacked: m_pcBattle.AddAutoActItem(3, p[0], (short)p[1], (short)p[2]); break;
	case SF_ResetAutoMAttacked: m_pcBattle.SubAutoActItem(3, p[0], (short)p[1], (short)p[2]); break;
	case SF_ResetReceiveItem_Group: m_pcBattle.m_optionInfo.receiveITMGROUP_ID[p[0]] = false; break;
	case SF_SubHealModifyPercent:
		p[0] = -p[0];
	case SF_AddHealModifyPercent:
		m_charBuff2.m_heal.hp_modifyPercent += p[0];
		break;
	case SF_ResetHPPercentTime:
		p[2] = -p[2];
	case SF_SetHPPercentTime:
		m_pcBattle.SetHPPercentTime((ITEMID)p[0], p[1], (short)p[2]);
		break;
	case SF_ResetSPPercentTime:
		p[2] = -p[2];
	case SF_SetSPPercentTime:
		m_pcBattle.SetSPPercentTime((ITEMID)p[0], p[1], (short)p[2]);
		break;
	case SF_SetTargetAttacked_Buff: m_pcBattle.SetTargetAttackedBuff(p[0], (short)p[1], (unsigned short)p[2], p[3], p[4]); break;
	case SF_ResetTargetAttacked_Buff: m_pcBattle.ResetTargetAttackedBuff(p[0], (short)p[1], (unsigned short)p[2], p[3], p[4]); break;
	case SF_SubState_MATK:
		p[2] = -p[2];
	case SF_AddState_MATK:
		m_pcBattle.SetBadState_MATK(p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubState_MAttacked:
		p[2] = -p[2];
	case SF_AddState_MAttacked:
		m_pcBattle.SetBadState_MAttacked(p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_SubHPDrain_100:
		p[0] = -p[0];
	case SF_AddHPDrain_100:
		m_characterInfo.HPDrain_100 += p[0];
		break;
	case SF_SubReceiveItem_Equip:
		p[0] = -p[0];
	case SF_AddReceiveItem_Equip:
		m_pcBattle.m_optionInfo.receiveItem_Equip += p[0];
		break;
	case SF_AddOnlyJobExpTime: SetEffective(EFST_CASH_PLUSONLYJOBEXP, p[1] * 60000, p[0], 0, 0, 0); break;
	case SF_SetSkillAutoSpell: m_pcBattle.SetSkillAutoSpell(p[0], p[1], p[2], (short)p[3], (short)p[4]); break;
	case SF_ResetSkillAutoSpell: m_pcBattle.ResetSkillAutoSpell(p[0], p[1], p[2], (short)p[3], (short)p[4]); break;
	case SF_SetSkillActivate: m_pcBattle.SetSkillActivate(p[0], p[1], p[2], p[3]); break;
	case SF_ResetSkillActivate: m_pcBattle.ResetSkillActivate(p[0], p[1], p[2], p[3]); break;
	case SF_AddState_SKID: m_pcBattle.AddState_SKID((short)p[0], p[1], (short)p[2], p[3]); break;
	case SF_SubState_SKID: m_pcBattle.SubState_SKID((short)p[0], p[1], (short)p[2], p[3]); break;
	case SF_SetAutoSpellMagic: m_pcBattle.SetAutoSpellMagic(p[0], (short)p[1], (short)p[2], p[3]); break;
	case SF_ResetAutoSpellMagic: m_pcBattle.ResetAutoSpellMagic(p[0], (short)p[1], (short)p[2], p[3]); break;
	case SF_SetMakableRuneItemList: OnNotifyMakableRuneItemList(p[0]); break;
	case SF_SetMakableNewPoisonList: OnNotifyMakableNewPoisonList(); break;
	case SF_SubMDamage_Name:
		p[2] = -p[2];
	case SF_AddMDamage_Name:
		m_pcBattle.SetMagicDamagePercent_MON((unsigned short)p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_AddSFCTConsumeAmount: operationFUNC_ADD_SFCT_CONSUME_AMOUNT(this, p[0], p[1], p[2]); break;
	case SF_SubSFCTConsumeAmount: operationFUNC_ADD_SFCT_CONSUME_AMOUNT(this, p[0], -p[1], p[2]); break;
	case SF_AddSFCTConsumePermill: operationFUNC_ADD_SFCT_CONSUME_PERMILL(this, p[0], p[1], p[2]); break;
	case SF_SubSFCTConsumePermill: operationFUNC_ADD_SFCT_CONSUME_PERMILL(this, p[0], -p[1], p[2]); break;
	case SF_AddSFCTEquipAmount: operationFUNC_ADD_SFCT_EQUIP_AMOUNT(this, p[0], p[1], p[2]); break;
	case SF_SubSFCTEquipAmount: operationFUNC_ADD_SFCT_EQUIP_AMOUNT(this, p[0], -p[1], p[2]); break;
	case SF_AddSFCTEquipPermill: operatorFUNC_ADD_SFCT_EQUIP_PERMILL(this, p[0], p[1], p[2]); break;
	case SF_SubSFCTEquipPermill: operatorFUNC_ADD_SFCT_EQUIP_PERMILL(this, p[0], -p[1], p[2]); break;
	case SF_SubSkillSP:
		p[1] = -p[1];
	case SF_AddSkillSP:
		m_pcBattle.OperateFUNC_ADDSKILLSP((unsigned short)p[0], p[1]);
		break;
	case SF_SubSkillDelay:
		p[1] = -p[1];
	case SF_AddSkillDelay:
		m_pcBattle.OperateFUNC_ADDSKILLDELAY((unsigned short)p[0], p[1]);
		break;
	case SF_SubStateCastTime:
		p[1] = -p[1];
	case SF_AddStateCastTime:
		m_pcBattle.OperateFUNC_ADDSTATECASTTIME((unsigned short)p[0], p[1]);
		break;
	case SF_SubSkillMDamage:
		p[1] = -p[1];
	case SF_AddSkillMDamage:
		m_pcBattle.SetMagicDamagePercent_PROP((unsigned short)p[0], p[1]);
		break;
	case SF_GetLocation:
		p[1] = m_pcitemInventoryMgr.GetEquipeditemLocation((short)p[0]);
		break;
	case SF_SubMDamage_Property:
		p[2] = -p[2];
	case SF_AddMDamage_Property:
		m_pcBattle.SetSkillMagicDamagePercent_PROP((unsigned short)p[1], p[2], (unsigned short)p[0]);
		break;
	case SF_RemoveSFCTEquipAmount: operatorFUNC_DEL_SFCT_EQUIP_AMOUNT(this, p[0]); break;
	case SF_RemoveSFCTEquipPermill: operatorFUNC_DEL_SFCT_EQUIP_PERMILL(this, p[0]); break;
	case SF_AddBowAttackDamage: m_characterInfo.modifyDamge_BOW[p[0]] += p[1]; break;
	case SF_SubBowAttackDamage: m_characterInfo.modifyDamge_BOW[p[0]] -= p[1]; break;
	case SF_WeaponAttribute:  // WeaponAttribute, 0x508d77: a random option of the item worn at w_index
	{
		const unsigned long location = m_pcitemInventoryMgr.GetEquipLocationbyIndex(w_index);
		if (location & LOCATION_RARM)
			SetInstantVar(CInstantVar::WEAPON_ATTRIBUTE, (int)p[0]);
		if (location & LOCATION_LARM)
			SetInstantVar(CInstantVar::WEAPON_ATTRIBUTE_LEFT, (int)p[0]);
		break;
	}
	case SF_SubBaseStatus: LowerStatus((unsigned short)p[0], p[1]); break;  // 0x508cc4
	case SF_SubHealAmount_KillRange:
		p[1] = -p[1];
	case SF_AddHealAmount_KillRange:
		if (p[0] == 5)
			m_pcBattle.m_optionInfo.healHP_KillRange += p[1];
		else
			m_pcBattle.m_optionInfo.healSP_KillRange += p[1];
		break;
	case SF_SubMDamage_Size:
		p[2] = -p[2];
	case SF_AddMDamage_Size:
		if (p[0] == 0)
			m_fvarind_AttackedMDamagePercent_Scale.Set((int)p[1], (int)p[2]);
		else
			m_fvarind_AttackMDamagePercent_Scale.Set((int)p[1], (int)p[2]);
		break;
	case SF_SubAttackedWeaponPowerRaceTolerance:
		p[1] = -p[1];
	case SF_AddAttackedWeaponPowerRaceTolerance:
		if (p[0] == 9999)
		{
			for (int race = 0; race < CRACE_INFO::RACE_COUNT; ++race)
				m_fvars_AttackedWeaponPowerPercent_Race.Set(race, (int)p[1]);
		}
		else
			m_fvars_AttackedWeaponPowerPercent_Race.Set((int)p[0], (int)p[1]);
		break;
	case SF_SubAttackRangeWeaponPower:
		p[0] = -p[0];
	case SF_AddAttackRangeWeaponPower: m_fvars_AttackRangeWeaponPowerPercent.Set((int)p[0]); break;
	case SF_SubAttackedRangeWeaponPower:
		p[0] = -p[0];
	case SF_AddAttackedRangeWeaponPower: m_fvars_AttackedRangeWeaponPowerPercent.Set((int)p[0]); break;
	}
}

namespace
{
// the group's master changed: the two characters' flag is set and the client told
// OFFSET: 0x00504ADD
// FUNCTION: fn_05727
void ChangeGroupMaster(CPC* pc, unsigned long oldAID, unsigned long newAID)
{
	if (oldAID == pc->GetAccountID())
		pc->m_characterInfo.isGroupMaster = 0;
	if (newAID == pc->GetAccountID())
		pc->m_characterInfo.isGroupMaster = 1;
#pragma pack(push, 1)
	struct
	{
		short header;
		unsigned long oldAID;
		unsigned long newAID;
	} p;
#pragma pack(pop)
	p.header = 0x7fc;
	p.oldAID = oldAID;
	p.newAID = newAID;
	pc->Send(10, (const char*)&p);
}
}


// OFFSET: 0x00505110
// FUNCTION: fn_05733
void CPC::OnCM_MODIFY_SKILLCOUNT(CCharacter* ch, int id, int b, int c)
{
	switch (id)
	{
	case SKID_MG_FIREWALL:
		m_pcSkill.SetFireWallCount(b, c);
		break;
	case SKID_AL_WARP:
		--m_pcSkill.m_warpCount;
		break;
	case SKID_WE_CALLPARTNER:
		m_pcSkill.SetLimitedSkill(SKID_WE_CALLPARTNER, -1);
		break;
	case SKID_WZ_FIREPILLAR:
		m_pcSkill.SetLimitedSkill(SKID_WZ_FIREPILLAR, -1);
		break;
	case SKID_WZ_QUAGMIRE:
		if (b == 0)
			m_pcSkill.SetLimitedSkill(SKID_WZ_QUAGMIRE, -1);
		break;
	case SKID_RG_GRAFFITI:
		if (((CSkill*)ch)->m_trapState == 0)
			m_pcSkill.m_graffitiAID = 0;
		break;
	case SKID_SG_SUN_WARM: case SKID_SG_MOON_WARM: case SKID_SG_STAR_WARM:
	case SKID_CG_HERMODE:
	case SKID_DE_AURA:
	case SKID_NC_NEUTRALBARRIER: case SKID_NC_STEALTHFIELD:
		m_pcSkill.DeletePlayingSkill(ch->GetAccountID());
		break;
	case SKID_RA_CLUSTERBOMB:
		m_pcSkill.SetLimitedSkill(SKID_RA_CLUSTERBOMB, -1);
		break;
	case SKID_PF_FOGWALL:
		if (b != 0)
			break;
		// fall through
	case SKID_PF_SPIDERWEB:
	case SKID_WE_CALLPARENT: case SKID_WE_CALLBABY:
		m_pcSkill.SetLimitedSkill(id, -1);
		break;
	case SKID_SO_FIREWALK: case SKID_SO_ELECTRICWALK:
		if (ch)
			RemovePropertyWalkList(&m_PropertyWalkList, (unsigned short)id, ch->GetAccountID());
		break;
	}
}

// OFFSET: 0x00505276
// FUNCTION: fn_05734
void CPC::OnCM_NOTIFY_HP_PARTY(CCharacter* ch, int a, int b, int c)
{
	if (m_mapRes != NULL && c == m_characterInfo.GroupID && m_characterInfo.GroupID != 0 && IsMyArea(ch, 0x12))
		Send(a, (const char*)b);
}

extern int g_storePasswordCheck;  // ZoneProcess.cpp, no source
extern int g_castleMapMoveCheck;
  // ZoneProcess.cpp, no source

// CM_HEAL_HP's handler: folded with CNpcMercenary::OnHEAL_HP in the base build (same body).
void CPC::OnHealHP(int amount)
{
	UpdateParameterValue(VAR_HP, amount);
}

#include "PCMsgAsb7.inl"  // the switch in the order of the program

// The base build folds these into CNPC's twins (ICF; the cut names them CNPC's), as OnChangeAGI/DEX in PC.cpp.
void CPC::OnChangeINT(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_INT, in_Time, in_Value);
}

void CPC::OnChangeLUK(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_LUK, in_Time, in_Value);
}

void CPC::OnChangeSTR(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_STR, in_Time, in_Value);
}

void CPC::OnChangeVIT(int in_Value, int in_Time, int in_Type)
{
	OnChangeStatusAmount(in_Type, VAR_VIT, in_Time, in_Value);
}

// OFFSET: 0x00504B49
// FUNCTION: fn_05728
void CPC::ChangePropertyTolerance(int in_Property, int in_Amount, int in_Flag)
{
	if (in_Property == 10)
	{
		for (int i = 0; i <= 9; i++)
			ChangePropertyTolerance(i, in_Amount, in_Flag);
		return;
	}
	if (in_Property == 11)  // 0x504b70: all but the neutral one
	{
		for (int i = 1; i <= 9; i++)
			ChangePropertyTolerance(i, in_Amount, in_Flag);
		return;
	}
	if (in_Flag == 0)
		m_resistByProperty.Set(in_Property, in_Amount);
	else if (in_Flag == 1)
		m_fvarind_MeleeTolerance_Property.Set(in_Property, in_Amount);
	else if (in_Flag == 2)
		m_fvarind_MagicTolerance_Property.Set(in_Property, in_Amount);
}

// OFFSET: 0x00504BC4
// FUNCTION: fn_05729
void CPC::ChangeRaceTolerance(int race, int amount)
{
	if (race == RACETYPE_ALL)
		SetRaceInfo(9999, CRACE_INFO::FIELD_RESISTBYRACE, amount, 0);
	else
		SetRaceInfo(race, CRACE_INFO::FIELD_RESISTBYRACE, amount, 0);  // 0x504bc4
}

// a race's tables changed: id is the script function (ScriptFunc.h), race and a, b come from its parameters
// OFFSET: 0x00509AB3
// FUNCTION: fn_05742
void CPC::UpdateRaceInfo(int id, int race, int a, int b)
{
	int value = a;
	int value2 = b;
	switch (id)
	{
	case SF_SubAtk_ComaRace:
		value = -value;
	case SF_AddAtk_ComaRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_COMAPERCENT, value, 0);
		break;
	case SF_SetIgnoreDEFRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_IGNOREDEFCOUNT, 1, 0);
		break;
	case SF_ResetIgnoreDEFRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_IGNOREDEFCOUNT, -1, 0);
		break;
	case SF_SubSPAmount_AtkRace:
		value2 = -value2;
	case SF_AddSPAmount_AtkRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_SPAMOUNT_ATTACK, value2, value);
		break;
	case SF_SubSPAmount_KillRace:
		value = -value;
	case SF_AddSPAmount_KillRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_SPAMOUNT_KILL, value, 0);
		break;
	case SF_SubEXPPercent_KillRace:
		value = -value;
	case SF_AddEXPPercent_KillRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_PLUSEXPPERCENT, value, 0);
		break;
	case SF_RaceSubDamageSelf:
		value = -value;
	case SF_RaceAddDamageSelf:
		SetRaceInfo(race, CRACE_INFO::FIELD_PLUSDAMAGESELF, value, 0);
		break;
	case SF_SubCRIPercent_Race:
		value = -value;
	case SF_AddCRIPercent_Race:
		SetRaceInfo(race, CRACE_INFO::FIELD_PLUSCRIPERCENT, value, 0);
		break;
	case SF_SubMdamage_Race:
		value = -value;
	case SF_AddMdamage_Race:
		SetRaceInfo(race, CRACE_INFO::FIELD_PLUSMDAMAGEPERCENT, value, 0);
		break;
	case SF_ResetIgnoreMdefRace:
		value = -value;
	case SF_SetIgnoreMdefRace:
		SetRaceInfo(race, CRACE_INFO::FIELD_IGNOREMDEFPERCENT, value, 0);
		break;
	case SF_ResetIgnoreDefRace_Percent:
		value = -value;
	case SF_SetIgnoreDefRace_Percent:
		SetRaceInfo(race, CRACE_INFO::FIELD_IGNOREDEFPERCENT, value, 0);
		break;
	}
}

// the runes the player can make: the packet holds an 8-byte entry for each, the raw rune's id is kept for the request
// OFFSET: 0x00509678
// FUNCTION: fn_05739
void CPC::OnNotifyMakableRuneItemList(int rawRuneID)
{
	if (m_lockCounter > 0 || m_eventNo != 0)
	{
		SendZCMsg(MSI_BUSY);
		return;
	}
#pragma pack(push, 1)
	struct
	{
		short header;
		short length;
	} p;
	struct
	{
		ITEMID ITID;
		ITEMID material_ID[3];
	} entry;  // the materials stay unset, as in the original
#pragma pack(pop)
	p.header = 0x18d;
	char items[0x400] = { 0 };
	short size = 0;
	int level = m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0);
	for (int i = 1; i <= level; i++)
	{
		int id = g_runeItemInfo.GetMakableRuneItemByLevel(i);
		if (id == -1)
			continue;
		if (GetItemCount((ITEMID)id) >= g_runeItemInfo.GetRuneItemMaxCount(id))
			continue;
		std::list<CRuneItemInfo::RUNE_MATERIAL>* mats = g_runeItemInfo.GetRuneMaterial(id);
		if (!mats)
			continue;
		bool ok = true;
		for (std::list<CRuneItemInfo::RUNE_MATERIAL>::iterator m = mats->begin(); m != mats->end(); ++m)
		{
			if (GetItemCount((ITEMID)m->ITID) < m->count)
			{
				ok = false;
				break;
			}
		}
		if (!ok)
			continue;
		entry.ITID = (ITEMID)id;
		memcpy_s(items + size, sizeof(items) - size, &entry, sizeof(entry));
		size += sizeof(entry);
	}
	p.length = (short)(size + 4);
	Send(4, (const char*)&p);
	Send(size, items);
	if (size > 0)
	{
		SetInstantVar(CInstantVar::RK_MAKE_RAWRUNESTONEID, rawRuneID);
		m_makingItemFlag = 1;
		OnDisableItemMove();
		++m_lockCounter;
	}
}

// the poisons the player can make, as above
// OFFSET: 0x00509550
// FUNCTION: fn_05738
void CPC::OnNotifyMakableNewPoisonList()
{
	if (GetLockCounter() > 0 || GetEventNo() != 0)
	{
		SendZCMsg(MSI_BUSY);
		return;
	}
	struct PACKET_ZC_MAKABLEITEMLIST  // the entries follow
	{
		short PacketType;
		short PacketLength;
	};
	CListPacket<PACKET_ZC_MAKABLEITEMLIST, 0x20> packet;
	int level = m_pcSkill.GetSkillLevel(SKID_GC_RESEARCHNEWPOISON, 0);
	for (int i = 1; i <= level; i++)
	{
		int id = CNewPoisonItemInfo::GetObj()->GetMakableNewPoisonByLevel(i);
		if (id == 0)
			continue;
		const std::list<CNewPoisonItemInfo::NEWPOISON_MATERIAL>* mats = CNewPoisonItemInfo::GetObj()->GetNewPoisonMaterial(id);
		if (!mats)
			continue;
		bool ok = true;
		for (std::list<CNewPoisonItemInfo::NEWPOISON_MATERIAL>::const_iterator m = mats->begin(); m != mats->end(); ++m)
		{
			if (GetItemCount((ITEMID)m->ITID) < m->num)
			{
				ok = false;
				break;
			}
		}
		if (!ok)
			continue;
		unsigned char entry[4 * sizeof(ITEMID)] = {};
		*(ITEMID*)entry = (ITEMID)id;
		packet.Add((const char*)entry, sizeof(entry));
	}
	const unsigned int size = packet.size();
	packet.GetHeader()->PacketType = HEADER_ZC_MAKABLEITEMLIST;
	packet.GetHeader()->PacketLength = (short)size;
	Send(size, (const char*)packet.GetHeader());
	if (size > 4)
	{
		m_makingItemFlag = 1;
		OnDisableItemMove();
		++m_lockCounter;
	}
}

// a rune is made from the materials the player has, with the raw rune the list was asked with
// OFFSET: 0x00509833
// FUNCTION: fn_05740
void CPC::RK_ReqMakingItem(MAKABLEITEM_INFO* info)
{
	if (!info)
		return;
	int rawID = GetInstantVar(CInstantVar::RK_MAKE_RAWRUNESTONEID);
	if (rawID == 0)
		return;
#pragma pack(push, 1)
	struct
	{
		short header;
		short result;
		ITEMID itemID;
	} p;
#pragma pack(pop)
	p.header = 0x18f;
	p.itemID = info->ITID;
	int level = m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0);
	for (int i = 1; i <= level; i++)
	{
		int id = g_runeItemInfo.GetMakableRuneItemByLevel(i);
		if (id == info->ITID)
		{
		std::list<CRuneItemInfo::RUNE_MATERIAL>* mats = g_runeItemInfo.GetRuneMaterial(info->ITID);
		if (!mats)
			return;
		for (std::list<CRuneItemInfo::RUNE_MATERIAL>::iterator m = mats->begin(); m != mats->end(); ++m)
		{
			if (GetItemCount((ITEMID)m->ITID) < m->count)
				return;
		}
		int count = g_runeItemInfo.GetMakableRuneItemRandomCount(level);
		if (GetItemCount(info->ITID) + count > g_runeItemInfo.GetRuneItemMaxCount(info->ITID))
		{
			short err[2];
			err[0] = 0x291;
			err[1] = 0x61b;
			Send(4, (const char*)err);
			return;
		}
		int levelPercent = g_runeItemInfo.GetMakeSuccessPercentByLevel(level);
		int rawPercent = g_runeItemInfo.GetRawRuneSuccessPercent(rawID);
		int rankPercent = g_runeItemInfo.GetRuneRankSuccessPercent(info->ITID);
		int bonus = GetDexValue() / 30 + GetLukValue() / 10 + m_characterInfo.joblevel / 10;
		for (std::list<CRuneItemInfo::RUNE_MATERIAL>::iterator m = mats->begin(); m != mats->end(); ++m)
			ConsumeItem((ITEMID)m->ITID, m->count, 0, 0);
		const int percent = levelPercent + bonus + rawPercent + rankPercent;
		const int random = GetServerRandom(0, 20000) % 100;
		TestTrace(this, "RK_ReqMakingItem, Percent = %d, Random = %d", percent, random);
		if (random < percent)
		{
			OnAddItem(info->ITID, 0, count, 0, false, 2);
			p.result = 2;
			Send(sizeof(p), (const char*)&p);
			MulticastEffect(5);
		}
		else
		{
			p.result = 3;
			Send(sizeof(p), (const char*)&p);
			MulticastEffect(6);
		}
		SetInstantVar(CInstantVar::RK_MAKE_RAWRUNESTONEID, 0);
		return;
		}
	}
}

void SendPacket_ZC_NOTIFY_ACT(CCharacter*, unsigned long src, unsigned long dst, unsigned long tick, int, int, int,
                              short, unsigned char, int);


// OFFSET: 0x00504BE4
// FUNCTION: fn_05730
void CPC::GC_ReqMakingItem(const MAKABLEITEM_INFO& info)
{
	int level = m_pcSkill.GetSkillLevel(SKID_GC_RESEARCHNEWPOISON, 0);
	for (int i = 1; i <= level; ++i)
	{
		if (CNewPoisonItemInfo::GetObj()->GetMakableNewPoisonByLevel(i) != info.ITID)
			continue;
	const std::list<CNewPoisonItemInfo::NEWPOISON_MATERIAL>* mats = CNewPoisonItemInfo::GetObj()->GetNewPoisonMaterial(info.ITID);
	if (!mats)
		return;
	std::list<CNewPoisonItemInfo::NEWPOISON_MATERIAL>::const_iterator m;
	for (m = mats->begin(); m != mats->end(); ++m)
		if (GetItemCount((ITEMID)m->ITID) < m->num)
			return;
	int successBase = CNewPoisonItemInfo::GetObj()->GetMakeSuccessPercentByLevel(level);
	int bonus = GetDexValue() / 30 + GetLukValue() / 10 + m_characterInfo.joblevel / 10;
	int minCount = CNewPoisonItemInfo::GetObj()->GetMakableNewPoisonMinCount(level);
	int maxCount = CNewPoisonItemInfo::GetObj()->GetMakableNewPoisonMaxCount(level);
	int count = (minCount >= maxCount) ? minCount : GetServerRandom(minCount, maxCount);
	for (m = mats->begin(); m != mats->end(); ++m)
		ConsumeItem((ITEMID)m->ITID, m->num, 0, 0);
#pragma pack(push, 1)
	struct MakingItemAck
	{
		short header;
		short result;
		ITEMID itemID;
	};
#pragma pack(pop)
	const int percent = successBase + bonus;
	const int random = GetServerRandom(0, 20000) % 100;
	TestTrace(this, "GC_ReqMakingItem, Percent = %d, Random = %d, Count = %d", percent, random, count);
	if (random < percent)
	{
		MakingItemAck p;
		OnAddItem(info.ITID, 0, count, 0, false, (2));
		p.header = 0x18f;
		p.itemID = info.ITID;
		p.result = 2;
		Send(sizeof(p), (const char*)&p);
		MulticastEffect(5);
	}
	else
	{
		MakingItemAck p;
		p.header = 0x18f;
		p.itemID = info.ITID;
		p.result = 3;
		Send(sizeof(p), (const char*)&p);
		MulticastEffect(6);
	}
	return;
	}
}

// OFFSET: 0x00504E0B
// FUNCTION: fn_05732
int CPC::IsSuccessRuneUse(int arg)
{
	int lvl = m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0);
	if (GetPureJob(m_characterInfo.job) != JT_RUNE_KNIGHT)
		return 0;
	int percent = g_runeItemInfo.GetUseSuccessPercentByLevel(lvl);
	percent += (GetDexValue() + GetLukValue()) / 20 + 30;
	const int random = GetServerRandom(0, 20000) % 100;
	TestTrace(this, "IsSuccessRuneUse, Percent = %d, Random = %d", percent, random);
	if (random < percent)
		return 1;
	const int r = GetServerRandom(0, 20000) % 100;
	TestTrace(this, "IsSuccessRuneUse, Fail, Random = %d", r);
	if (r < 3)
	{
		CITP* itp = g_itpMgr.GetITP((ITEMID)arg);
		if (!itp)
			return 0;
		int d = itp->m_weight * 1000 - GetModifiedTargetTotalMDEF(this);
		int a, b;
		GetParameterValue(VAR_ATTACKMT, a);
		GetParameterValue(VAR_ATTACKEDMT, b);
		SendPacket_ZC_NOTIFY_ACT(this, GetAccountID(), GetAccountID(), timeGetTime(), a, b, d, 1, 0, 0);
		COMMAND_QUEUE cq;
		cq.commandID = ATTACKED_IN;
		cq.executionTime = timeGetTime() + a;
		cq.sender = GetAccountID();
		cq.par1 = d;
		cq.par2 = 1;
		InsertCommand(&cq);
	}
	else if (r < 13)
	{
		int states[6] = {10, 8, 4, 6, 3, 2};
		const int index = GetServerRandom(0, 20000) % 6;
		SetHandicapState(states[index], this, 1000, 0, 0, 0, 0);
	}
	else if (r < 15)
	{
		if (IsItPossible(1))
			OnTeleportCharacter((int)"Random", 0, 0);
	}
	else if (r < 18)
	{
		CITP* itp = g_itpMgr.GetITP((ITEMID)arg);
		if (itp)
			UpdateParameterValue(VAR_HP, itp->m_weight * 1000);
	}
	else if (r < 19)
	{
		int maxHP = GetMaxHP();
		int maxSP = GetMaxSP();
		UpdateParameterValue(VAR_HP, maxHP);
		UpdateParameterValue(VAR_SP, maxSP);
	}
	else if (r < 20)
	{
		for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
		{
			CCharacter* ch = g_characterMgr.FindCharacter(*it, 0);
			int v;
			if (ch && (ch->GetParameterValue(VAR_STATE, v), v == 5) && ch->GetEffective(EFST_TRICKDEAD, 0) == 0
			    && IsMyArea(ch, 0x12))
				g_characterMgr.SendMsg(this, ch, CM_RESURRECTION, 0x64, 0, 0, MSGpar::CVar());
		}
	}
	return 0;
}
