// PC2_2_2_.obj: CPC's second-class skill dispatch (PC2_2(2).cpp): the 22_2 skill functions, the making/refine requests,
// the SP cost of a skill, and CPC::ForceMapMove_To_RestartMap (base build PDB).
#include "AegisChanges.h"
#include "GameNames.h"
#include <string.h>
#include <vector>
#include "PC.h"
#include "ExpParameter.h"
#include "ActorFormula_CommonSupport.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "RefiningLog.h"
#include "MakerRankMgr.h"
#include "MAKABLEITEM_INFO.h"
#include "PCPacketHandlerPackets.h"
#include "FactorVAR.h"
#include "GVar.h"
#include "ZoneEnums.h"
#include "EFFECTIVE_INFO.h"
#include "PosInfo.h"
#include "MAPMOVE_MSG.h"
#include "CharSkill.h"
#include "SKILLATTACK_MSG.h"
#include "MapRes.h"
#include "MonParameterMgr.h"
#include "SectionMgr.h"
#include "Skill.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "NpcHomun.h"
#include "NpcEvt.h"
#include "PCBattle.h"
#include "PCPacketHandler.h"
#include "NCriticalErrorLog.h"
#include "CPCFriendClass.h"
#include "TestTrace.h"
#include "Refining/CRefiningMgr.h"

#define g_characterMgr (*InstanceCCharacterMgr())
extern CItemList g_potionItemList;
extern CRefiningLog g_refiningLog;
// the effect ids Hermode's Rod clears (linker/CIL.obj in the base build, values from there)
// GLOBAL: gl_03889
unsigned short g_ResetIndexTable[109] = {
	0, 2, 6, 7, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18, 19, 49, 20, 21,
	22, 23, 24, 25, 26, 29, 30, 31, 37, 38, 39, 41, 3, 58, 59, 60, 61, 62,
	63, 64, 66, 68, 67, 85, 86, 87, 95, 97, 102, 103, 104, 105, 106, 107, 108, 109,
	110, 111, 112, 113, 124, 125, 126, 127, 128, 181, 182, 150, 151, 54, 55, 56, 57, 185,
	186, 187, 188, 191, 133, 145, 149, 153, 161, 147, 157, 158, 146, 148, 50, 51, 52, 53,
	116, 115, 207, 206, 213, 214, 215, 216, 218, 219, 220, 232, 227, 233, 234, 235, 236, 239,
	240,
};
// GLOBAL: gl_03888
int g_ResetIndexTableCount = 109;



// OFFSET: 0x004B3064
// FUNCTION: fn_04529
inline bool MSGpar::IsNotifySkillAck(int id, CVar v)
{
	// 0x4b3064: ASB7 lists every skill that shows itself without the acknowledgement
	switch (id)
	{
	case SKID_SC_STRIPACCESSARY:
		return IsSC_STRIPACCESSARY_BlockClientNotify(v) == false;
	case SKID_WL_TETRAVORTEX_FIRE:
	case SKID_WL_TETRAVORTEX_WATER:
	case SKID_WL_TETRAVORTEX_WIND:
	case SKID_WL_TETRAVORTEX_GROUND:
		return false;
	case SKID_WM_REVERBERATION_MELEE:
	case SKID_WM_REVERBERATION_MAGIC:
		return false;
	case SKID_WM_SEVERE_RAINSTORM_MELEE:
		return false;
	case SKID_RG_STRIPWEAPON:
		return IsRG_STRIPWEAPON_BlockClientNotify(v) == false;
	case SKID_RG_STRIPSHIELD:
		return IsRG_STRIPSHIELD_BlockClientNotify(v) == false;
	case SKID_RG_STRIPARMOR:
		return IsRG_STRIPARMOR_BlockClientNotify(v) == false;
	case SKID_RG_STRIPHELM:
		return IsRG_STRIPHELM_BlockClientNotify(v) == false;

	case SKID_BD_ADAPTATION: case SKID_BD_LULLABY: case SKID_BD_RICHMANKIM: case SKID_BD_ETERNALCHAOS: case SKID_BD_DRUMBATTLEFIELD: case SKID_BD_RINGNIBELUNGEN: case SKID_BD_ROKISWEIL: case SKID_BD_INTOABYSS: case SKID_BD_SIEGFRIED:
	case SKID_BA_DISSONANCE: case SKID_BA_WHISTLE: case SKID_BA_ASSASSINCROSS: case SKID_BA_POEMBRAGI: case SKID_BA_APPLEIDUN: case SKID_DC_UGLYDANCE:
	case SKID_DC_HUMMING: case SKID_DC_DONTFORGETME: case SKID_DC_FORTUNEKISS: case SKID_DC_SERVICEFORYOU: case SKID_AB_CLEMENTIA: case SKID_AB_CANTO: case SKID_AB_CHEAL: case SKID_AB_PRAEFATIO:
	case SKID_AB_LAUDAAGNUS: case SKID_AB_LAUDARAMUS:
	case SKID_RL_RICHS_COIN: case SKID_RL_B_TRAP: case SKID_RL_FLICKER: case SKID_RL_E_CHAIN: case SKID_RL_QD_SHOT: case SKID_RL_FIREDANCE: case SKID_RL_H_MINE: case SKID_RL_P_ALTER:
	case SKID_RL_R_TRIP: case SKID_RL_D_TAIL: case SKID_RL_HEAT_BARREL: case SKID_SJ_LIGHTOFMOON: case SKID_SJ_LUNARSTANCE: case SKID_SJ_FULLMOONKICK: case SKID_SJ_LIGHTOFSTAR: case SKID_SJ_STARSTANCE: case SKID_SJ_NEWMOONKICK:
	case SKID_SJ_STAREMPEROR: case SKID_SJ_UNIVERSESTANCE: case SKID_SJ_FALLINGSTAR: case SKID_SJ_GRAVITYCONTROL: case SKID_SJ_BOOKOFDIMENSION: case SKID_SJ_DOCUMENT: case SKID_SJ_LIGHTOFSUN: case SKID_SJ_SUNSTANCE: case SKID_SJ_SOLARBURST:
	case SKID_SJ_FALLINGSTAR_ATK: case SKID_SP_SOULGOLEM: case SKID_SP_SOULSHADOW: case SKID_SP_SOULFALCON: case SKID_SP_SOULFAIRY: case SKID_SP_SOULCURSE:
	case SKID_SP_SOULUNITY: case SKID_SP_SOULDIVISION: case SKID_SP_SOULREAPER: case SKID_SP_SOULREVOLVE: case SKID_SP_SOULCOLLECT: case SKID_SP_KAUTE: case SKID_SU_HIDE: case SKID_SU_STOOP: case SKID_SU_ARCLOUSEDASH:
	case SKID_SU_TUNABELLY: case SKID_SU_TUNAPARTY: case SKID_SU_BUNCHOFSHRIMP: case SKID_SU_FRESHSHRIMP: case SKID_SU_POWEROFFLOCK: case SKID_SU_HISS:
	case SKID_SU_GROOMING: case SKID_SU_PURRING: case SKID_SU_SHRIMPARTY: case SKID_SU_MEOWMEOW: case SKID_SU_CHATTERING: case SKID_WE_CALLALLFAMILY: case SKID_WE_ONEFOREVER: case SKID_WE_CHEERUP:
	case SKID_CG_SPECIALSINGER: case SKID_AB_VITUPERATUM:
		return false;
	}
	return true;
}

// OFFSET: 0x004B2AFB
// FUNCTION: fn_04526
void CPC::ForceMapMove_To_RestartMap()
{
	MAPMOVE_MSG move = { 0 };
	memcpy_s(move.mapName, 0x10, m_characterInfo.restartMapName, 0x10);
	move.xPos = m_characterInfo.sxPos;
	move.yPos = m_characterInfo.syPos;
	move.type = 0;
	g_characterMgr.SendMsg(this, this, CM_MAPMOVE, (int)&move, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x004B40FA
// FUNCTION: fn_04532
void CPC::OnNotifyMakablePotionItemList()
{
	if (m_lockCounter > 0 || m_eventNo != 0)
	{
		SendZCMsg(MSI_BUSY);
		return;
	}
	// head and length go out as one 4 byte header
	struct { short head; short length; } header;
	header.head = 0x18d;
	char items[0x400];
	// the base writes only the ITID word of each 8-byte entry and keeps the size in 16 bits
	struct
	{
		ITEMID id;
		ITEMID material[3];
	} entry;
	unsigned short size = 0;
	int index = 0;
	int id;
	while ((id = g_potionItemList.GetNth(index)) != -1)
	{
		if (m_pcSkill.IsMakableItemByItem((ITEMID)id))
		{
			entry.id = (ITEMID)id;
			memcpy_s(items + size, 0x400 - size, &entry, sizeof(entry));
			size += sizeof(entry);
			if (size > 0x3e8)
			{
				size -= sizeof(entry);
				break;
			}
		}
		index++;
	}
	header.length = (short)(size + 4);
	Send(4, (const char*)&header);
	Send(size, items);
	if (size != 0)
	{
		m_makingItemFlag = 1;
		OnDisableItemMove();
		++m_lockCounter;
	}
}

// OFFSET: 0x004B22D8
// FUNCTION: fn_04524
void CPC::AM_ReqMakingItem(MAKABLEITEM_INFO* info)
{
	if (!info)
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
	if (m_pcSkill.AM_IsMakableItemBySkill(info->ITID) && m_pcSkill.AM_IsMakableItemByItem(info->ITID)
		&& m_pcSkill.AM_ManufactureItem(info->ITID, 0, 1, NULL))
	{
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
}

// OFFSET: 0x004B2242
// FUNCTION: fn_04523
void CPC::AM_ReqMakingHomun()
{
	if (ConsumeItem(0x3e5, 1, 0, 0) && ConsumeItem(0x3e6, 1, 0, 0) && ConsumeItem(0x3e7, 1, 0, 0))
	{
		g_skillTypeInfoMgr.SendMsg(0, SKID_AM_CULTIVATION, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AM_CULTIVATION, 0), 0, 0, MSGpar::CVar());
		m_pcSkill.GetSkillLevel(SKID_AM_FLAMECONTROL, 0);
		GetIntValue();
		GetLukValue();
		GetServerRandom(0, 20000);
	}
}

// OFFSET: 0x004B7387
// FUNCTION: fn_04537
void CPC::ReqItemRepair(const REPAIRITEM_INFO& info)
{
	const int isOperator = GetEffective(EFST_BS_REPAIRWEAPON_OPERATOR, 0);
	unsigned long aid = m_pcSkill.m_weaponMasterAID;
	if (!isOperator)  // no list was sent
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(2).cpp", 4694,
			"AID[ %d ] have been failed repairing for no EFST_BS_REPAIRWEAPON_OPERATOR with AID[ %d ]", GetAccountID(),
			aid);
		return;
	}
	CPC* target = (CPC*)g_characterMgr.FindCharacter(aid, 0);
	if (!target)
	{
		ResetEffective(EFST_BS_REPAIRWEAPON_OPERATOR, 0);
		return;
	}
	ResetEffective(EFST_BS_REPAIRWEAPON_OPERATOR, 0);  // the state opens the owner's item window and clears m_weaponMasterAID
	if (target->m_isMapLoading == 1)
		return;
#pragma pack(push, 1)
	struct
	{
		short header;
		short index;
		char result;
	} p;
#pragma pack(pop)
	p.header = 0x1fe;
	p.index = info.index;
	p.result = 1;
	{
		IVItItem* item = target->m_pcitemInventoryMgr.SearchItem(0, info.index);
		if (item && info.ITID == item->m_ID && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM
			&& info.refiningLevel == ((IVItEquipItem*)item)->GetRefiningLevel()
			&& memcmp(&info.slot, &item->m_slotInfo, sizeof(info.slot)) == 0)
		{
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp)
			{
				int level = itp->GetItemLevel();
				if (level <= 0)
					level = 5;
				const int tbl[5] = { 0x3ea, 0x3e6, 0x3e7, 0x2f4, 0x3e7 };
				if (level > 5)
					level = 5;
				if (IsMyArea(target, 2) && ConsumeItem((ITEMID)tbl[level - 1], 1, 0, 0))
				{
					((IVItEquipItem*)item)->m_isDamaged = 0;
					target->m_pcitemInventoryMgr.NotifyEquipItemInfo(item->GetIndex(), false, ((IVItEquipItem*)item)->GetRefiningLevel(), item->m_slotInfo, *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption);
					p.result = 0;
				}
			}
		}
	}
	target->Send(5, (const char*)&p);
}

// OFFSET: 0x004B7549
// FUNCTION: fn_04538
void CPC::ReqWeaponRefine(short index)
{
	static int ores[5] = { 0x3d8, 0x3f2, 0x3f3, 0x3d8, 0x3d8 };
	if (!GetEffective(EFST_WS_WEAPONREFINE_OPERATOR, 0))  // no list was sent
	{
		AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pc2_2(2).cpp", 4863, 4, timeGetTime());
		return;
	}
	ResetEffective(EFST_WS_WEAPONREFINE_OPERATOR, 0);
	if (-1 == index)
		return;
	if (GetItemCount(index) >= 99)
		return;
	IVItItem* item = m_pcitemInventoryMgr.SearchItem(0, index);
	if (item == NULL)
		return;
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp != NULL)
	{
		IVItEquipItem* equipItem = (IVItEquipItem*)item;
		const ITEMID itemID = item->m_ID;
		const int refiningLevel = equipItem->GetRefiningLevel();
		const int itemLevel = itp->GetItemLevel();
#pragma pack(push, 1)
		struct
		{
			short header;
			int result;
			ITEMID itemID;
		} result;
		struct
		{
			short header;
			short result;
			short index;
			short refiningLevel;
		} ack;
#pragma pack(pop)
		memset(&result, 0, sizeof(result));
		result.header = 0x223;
		result.itemID = itemID;
		result.result = 1;
		if (!itp->IsWeapon())
		{
			Send(sizeof(result), (const char*)&result);
			return;
		}
		if (m_pcitemInventoryMgr.IsSwapEquipItem(index, true))
			return;
		if (refiningLevel >= m_pcSkill.GetSkillLevel(SKID_WS_WEAPONREFINE, 0))
		{
			result.result = 2;
			Send(sizeof(result), (const char*)&result);
			return;
		}
		if (!ConsumeItem(ores[itemLevel], 1, 0, 0))
		{
			result.result = 3;
			result.itemID = ores[itemLevel];
			Send(sizeof(result), (const char*)&result);
			return;
		}
		int chance = CRefiningMgr::GetObj()->GetPercent(itemLevel, refiningLevel, false) * 10;
		chance += GetPlusRefinerySuccessPercent();
		if (JT_MECHANIC_H == m_characterInfo.job)
			chance += 100;
		else if (m_characterInfo.joblevel - 50 > 0)
			chance += (m_characterInfo.joblevel - 50) * 5;
		ack.header = 0x188;
		ack.result = 1;
		ack.index = index;
		ack.refiningLevel = refiningLevel;
		if (GetServerRandom(0, 20000) % 1000 < chance && itp->IsRefinable())
		{
			result.result = 0;
			Send(sizeof(result), (const char*)&result);
			ack.refiningLevel = refiningLevel + 1;
			ack.result = 0;
			equipItem->m_refiningLevel = equipItem->GetRefiningLevel() + 1;
			Send(sizeof(ack), (const char*)&ack);
			MulticastEffect(3);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
			CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
			if (refiningLogDB != NULL)
			{
				refiningLogDB->SetRefiningLog(this, 1, item->m_ID, ack.refiningLevel, item->m_unique_identity_number, 0);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			if (equipItem->GetRefiningLevel() == 10 && item->GetMakerGID() == GetCharacterID())
				(*CMakerRankMgr::GetObj()).UpdateMakerRank(this, BLACKSMITH_VERSION, itp->GetItemLevel(), m_makerRankPoint);
			UpdateAchievement(this, ACHEVENT_REFINING_WEAPON, 1, itemLevel, equipItem->GetRefiningLevel());
		}
		else
		{
			Send(sizeof(result), (const char*)&result);
			equipItem->m_refiningLevel = 0;
			ack.refiningLevel = equipItem->GetRefiningLevel();
			ack.result = 1;
			const int remain = m_pcitemInventoryMgr.DeleteItem(0, index, 1);
			NotifyDeleteItemFromBody(index, 1, 2);
			Send(sizeof(ack), (const char*)&ack);
			MulticastEffect(2);
			if (remain == 0)
				ack.refiningLevel += 2000;
			ack.refiningLevel += 10000;
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
			CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
			if (refiningLogDB != NULL)
			{
				refiningLogDB->SetRefiningLog(this, 0, item->m_ID, ack.refiningLevel, item->m_unique_identity_number, 0);
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
	}
}

// OFFSET: 0x004B21DA
// FUNCTION: fn_04522
int CPCBattle::REDUCE_SPCOST_PERCENT::Apply(const int in_SKID, const int in_SP)  // 0x4b21da
{
	int result = in_SP;
	for (std::map<int, int>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		if (iter->first == 0 || in_SKID == iter->first)
			result = (int)(result - iter->second * result / 100.0);
	}
	if (result < 1)
		result = 1;
	return result;
}
// OFFSET: 0x004B2B6F
// FUNCTION: fn_04527
int CPC::GetSPcostForSkill(const int skid, const int level, const int par, CSkillTypeInfo* ti)
{
	int base = 0;
	int tmp;
	switch (skid)
	{
	case SKID_AB_ANCILLA:
		tmp = 0;
		GetParameterValue(VAR_MAXSP, tmp);
		base = (int)(tmp * 0.1);
		break;
	case SKID_SO_PSYCHIC_WAVE:
		if (ti != NULL)
			base = ti->GetSPCost((short)level);
		else
		{
			CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SO_PSYCHIC_WAVE);
			if (info != NULL)
				base = info->GetSPCost((short)level);
		}
		if (GetEffective(EFST_COOLER_OPTION, 0) || GetEffective(EFST_HEATER_OPTION, 0) || GetEffective(EFST_BLAST_OPTION, 0) || GetEffective(EFST_CURSED_SOIL_OPTION, 0))
			base = (int)(base * 1.5);
		break;
	case SKID_SO_EL_CURE:
		tmp = 0;
		GetParameterValue(VAR_MAXSP, tmp);
		base = (int)(tmp * 0.1);
		break;
	default:
		if (ti != NULL)
			base = ti->GetSPCost((short)level);
		else
		{
			CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)skid);
			if (info != NULL)
				base = info->GetSPCost((short)level);
		}
		break;
	}
	if (GetEffective(EFST_RECOGNIZEDSPELL, 0))
		base = (int)(base + ti->GetSPCost((short)level) * 0.25);
	base += GetAdditionalSkillSPCost(skid);
	if (base < 0)
		base = 0;
	if (GetEffective(EFST_LAZINESS, 0))
		base += (GetEffective(EFST_LAZINESS, 1) << 8) >> 24;  // the third byte
	int v = GetEffective(EFST_UNLIMITED_HUMMING_VOICE, 1);
	if (v)
		base = (int)(base + base * (v / 100.0));
	if (skid == SKID_SR_RAMPAGEBLASTER && GetEffective(EFST_COMBOATTACK, 0) == 8)
		base /= 2;
	// the base clamps a negative result to 0 (a max() that evaluates the percent twice)
	base = (int)(0.0 > base + base * (m_fvarindminhistory_UseSkill_SPcost_Percent(skid) / 100.0)
		? 0.0
		: base + base * (m_fvarindminhistory_UseSkill_SPcost_Percent(skid) / 100.0));
	switch (GetEffective(EFST_SOULLINK, 0))
	{
	case 0x13:
		if (GetType() == 0)
		{
			int cat = GetCategorySecondJob((short)m_characterInfo.job);
			switch (skid)
			{
			case SKID_BA_WHISTLE:
			case SKID_BA_ASSASSINCROSS:
			case SKID_BA_POEMBRAGI:
			case SKID_BA_APPLEIDUN:
				if (cat == 0x14)
					base += base / 2;
				break;
			case SKID_DC_HUMMING:
			case SKID_DC_DONTFORGETME:
			case SKID_DC_FORTUNEKISS:
			case SKID_DC_SERVICEFORYOU:
				if (cat == 0x13)
					base += base / 2;
				break;
			}
		}
		break;
	case 12:
		if (skid == SKID_AS_SONICBLOW)
			base *= 2;
		break;
	}
	if (par != 2 && par != 3)
	{
		if (m_pcSkill.m_isEncoreSkill != 0 && skid == (unsigned short)m_pcSkill.m_encoreSKID)
			base /= 2;
		base = m_pcBattle.m_reduceSPcostPercent.Apply(skid, base);
		if ((skid == SKID_TF_HIDING && (GetEffectState() & EFFECTSTATE_BURROW))
			|| (skid == SKID_ST_CHASEWALK && (GetEffectState() & EFFECTSTATE_HIDING))
			|| (skid == SKID_BS_MAXIMIZE && GetEffective(EFST_MAXIMIZE, 0) != 0)
			|| (skid == SKID_NV_TRICKDEAD && GetEffective(EFST_TRICKDEAD, 0) != 0)
			|| (skid == SKID_AS_CLOAKING && (GetEffectState() & EFFECTSTATE_HIDING))
			|| (skid == SKID_CR_AUTOGUARD && GetEffective(EFST_AUTOGUARD, 0) != 0)
			|| (skid == SKID_TK_RUN && GetEffective(EFST_RUN, 0) != 0)
			|| (skid == SKID_PA_GOSPEL && GetEffective(EFST_GOSPEL, 0) != 0 && GetEffective(EFST_GOSPEL, 0) <= 10)
			|| (skid == SKID_GC_CLOAKINGEXCEED && (GetEffectState() & EFFECTSTATE_HIDING))
			|| (skid == SKID_RA_CAMOUFLAGE && GetEffective(EFST_CAMOUFLAGE, 0) != 0))
			base = 0;
	}
	const int offertorium = GetEffective(EFST_OFFERTORIUM, 1);  // Offertorium: this percent of the SP
	if (offertorium != 0)
		base = (int)(offertorium / 100.0 * base);
	return base;
}

// Second-class skills that spend SP and hit a character (SN_SHARPSHOOTING and the like).
#include "SkillOperationAsb7.h"

namespace
{
// RTTI name, 0x829218: everyone at most one cell beside the line from the player to one cell behind the target
class SN_SHARPSHOOTINGoperation : public SkillStuff::Operation_BT_V2
{
public:
	SN_SHARPSHOOTINGoperation(CPC* in_cpPC, const int in_xPos, const int in_yPos)  // 0x4b20ae
		: m_cpPC(in_cpPC), m_cpMapRes(in_cpPC->m_mapRes), m_xEnd(in_xPos), m_yEnd(in_yPos)
	{
		in_cpPC->GetParameterValue(VAR_CURXPOS, m_xPos);
		in_cpPC->GetParameterValue(VAR_CURYPOS, m_yPos);
		// 0x4b2118: the y distance isn't used, a fixed 2 is added (the original's fault: a pow() is missing before the bracket)
		const float distance = (float)sqrt(std::pow(m_xPos - m_xEnd, 2) + (m_yPos - m_yEnd, 2));
		const float xStep = (m_xEnd - m_xPos) / distance;
		const float yStep = (m_yEnd - m_yPos) / distance;
		m_xEnd = (int)((distance + 1.0f) * xStep + m_xPos);
		m_yEnd = (int)((distance + 1.0f) * yStep + m_yPos);
	}
	~SN_SHARPSHOOTINGoperation() {}
	// FOLDED: fn_02695
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (!in_cpCharacter->IsTarget(m_cpPC, 0) || in_cpCharacter == m_cpPC)
			return;
		int xPos = 0;
		int yPos = 0;
		in_cpCharacter->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpCharacter->GetParameterValue(VAR_CURYPOS, yPos);
		if (in_cpCharacter->GetType() == SKILL_TYPE)
		{
			if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpCharacter)->GetSKID())
				return;
		}
		else
		{
			if (!in_cpCharacter->IsActor())
				return;
			if (!m_cpMapRes->IsDirectPath2(m_xPos, m_yPos, xPos, yPos, true))
				return;
		}
		const float fromStart = (float)((m_xEnd - m_xPos) * (xPos - m_xPos) + (m_yEnd - m_yPos) * (yPos - m_yPos));
		if (0 > fromStart)
			return;
		const float fromEnd = (float)((m_xPos - m_xEnd) * (xPos - m_xEnd) + (m_yPos - m_yEnd) * (yPos - m_yEnd));
		if (0 > fromEnd)
			return;
		const float distance = (float)(std::pow(xPos - m_xPos, 2) + std::pow(yPos - m_yPos, 2));
		const float length = (float)(std::pow(m_xEnd - m_xPos, 2) + std::pow(m_yEnd - m_yPos, 2));
		if (distance - fromStart * fromStart / length > 1.0f)
			return;
		m_targets.push_back(static_cast<CActor*>(in_cpCharacter));
	}
	void final(const int in_SKLevel, const int in_Percent, const int in_Property)  // 0x4b7c42
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_SN_SHARPSHOOTING;
		msg.m_SKLevel = in_SKLevel;
		msg.skLevel = in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_HitCount = 1;
		msg.srcAID = m_cpPC->GetAccountID();
		msg.m_Cell1 = (short)m_xPos;
		msg.m_Cell2 = (short)m_yPos;
		for (std::vector<CActor*>::const_iterator iter = m_targets.begin(); iter != m_targets.end(); ++iter)
		{
			msg.targetAID = (*iter)->GetAccountID();
			msg.Property = (char)in_Property;
			msg.bSilenceSkill = false;
			m_cpPC->SkillAttack_Manual(&msg, in_Percent, 100);
		}
	}

private:
	CPC* const m_cpPC;
	mutable std::vector<CActor*> m_targets;
	CMapRes* const m_cpMapRes;
	int m_xPos;
	int m_yPos;
	int m_xEnd;
	int m_yEnd;
};
}

// OFFSET: 0x004B79EB
// FUNCTION: fn_04539
// OFFSET: 0x004B79EB
// FUNCTION: fn_04539
void CPC::SPAttSkillToChar22_2(int SKID, int targetAID, int par)
{
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}

	int useArrow = 0;
	const int xPos = (int)target->GetParameterValue64(VAR_CURXPOS);
	const int yPos = (int)target->GetParameterValue64(VAR_CURYPOS);
	if (SKID == SKID_SN_SHARPSHOOTING)
	{
		if (m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			SkillUseAck(SKID_SN_SHARPSHOOTING, 0, false, USESKILL_FAIL);
			return;
		}
		if (m_pathInfo.m_moveInfo.xPos == xPos && m_pathInfo.m_moveInfo.yPos == yPos)  // 0x4b7a66: not on one's own cell
		{
			SkillUseAck(SKID_SN_SHARPSHOOTING, 0, false, USESKILL_FAIL_INVALID_DIR);
			return;
		}
		useArrow = 1;
	}

	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	UpdateParameterValue(VAR_SP, -data->data4);

	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)SKID;
	msg.targetAID = targetAID;
	msg.m_SKLevel = (unsigned short)data->data5;
	msg.skLevel = (unsigned short)data->data5;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)xPos;
	msg.m_Cell2 = (short)yPos;
	msg.msgtype = 1;
	msg.actionType = ACTION_SKILL;
	msg.par1 = -30000;
	unsigned short result = (unsigned short)static_cast<CActor*>(this)->SkillAttack(&msg, 100, 100, false);

	switch (SKID)
	{
	case SKID_SN_SHARPSHOOTING:
	{
		SN_SHARPSHOOTINGoperation operation(this, xPos, yPos);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(m_mapRes, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos,
			(int)data->data2), operation);
		operation.final(msg.skLevel, (int)(max(100, m_characterInfo.clevel) / 100.0 * data->data1), -1);
		++result;
		break;
	}
	default:
		if (GetCharSkill()->AttSkillToChar(this, target, SKID, data, &msg) == -1)
			++result;
		break;
	}

	if (useArrow)
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(1));
	BeginSkillPostDelay((unsigned short)SKID, msg.skLevel);
	if ((short)result > 0)
		m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
}

// Second-class skills that hit a character (backstab, intimidate, acid terror, arrow vulcan and the like), per the cut.
// OFFSET: 0x004B2365
// FUNCTION: fn_04525
void CPC::AttSkillToChar22_2(int SKID, int targetAID, int par)  // 0x4b2365
{
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
	{
		SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}
	int type = target->GetType();
	if (!target->IsTarget(this, 0))
		return;

	int useArrow = 0;
	if (SKID == SKID_CG_ARROWVULCAN)  // the bard's and dancer's arrows go another way (PCThirdJob.cpp)
	{
		if (m_pcitemInventoryMgr.GetEquipedArrow() == NULL)
		{
			SkillUseAck(SKID_CG_ARROWVULCAN, 0, false, USESKILL_FAIL);
			return;
		}
		useArrow = 1;
	}

	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	const int level = data->data5;
	UpdateParameterValue(VAR_SP, -(int) data->data4);
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);

	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)SKID;
	msg.targetAID = targetAID;
	msg.m_HitCount = (short)data->data3;
	msg.m_SKLevel = (unsigned short)data->data5;
	msg.skLevel = (unsigned short)data->data5;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	msg.actionType = ACTION_SKILL;
	int result = 0;

	switch (SKID)
	{
	case SKID_ASC_BREAKER:
	{
		const int percent = (level + 6) * 50;  // 0x4b24d5: not halved by Enchant Deadly Poison
		const int normal = GetNormalAttackPower(target, 2, 1, 0, 0, g_skillTypeInfoMgr.GetProperty(SKID), true) * percent / 100;
		const int magic = GetMagicAttackModifiedPower(target, 100, 100, SKID_ASC_BREAKER, 0) * percent / 100;
		const int def = GetModifiedTargetTotalDEF(target);
		const int mdef = GetModifiedTargetTotalMDEF(target);
		msg.par1 = magic - def + normal - mdef;
		if (msg.par1 < 0)
			msg.par1 = 1;
		msg.msgtype = 1;
		result = static_cast<CActor*>(this)->SkillAttack(&msg, 100, 100, false);
		break;
	}
	case SKID_AM_ACIDTERROR:
		if (ConsumeItem(0x1be0, 1, NULL, 0))
		{
			const int percent = (m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0) + level * 2) * 100;
			msg.m_HitCount = 5;
			msg.m_Flag = 1;
			if (static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, false))
			{
				result = 1;
				if (type == PC_TYPE && data->data2 > GetServerRandom(0, 20000) % 100)
				{
					g_characterMgr.SendMsg((CCharacter*)NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
					g_characterMgr.SendMsg((CCharacter*)NULL, target, CM_EMOTION, 0x17, 0, 0, MSGpar::CVar());
				}
				const int time = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_ACIDTERROR, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
				SetHandicapState(HEALTH_BLOODING, target, time, 0, 0, 0, 0);
			}
		}
		else
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
			return;
		}
		break;
	case SKID_RG_INTIMIDATE:
		if (type == 5)
		{
			int cls;
			target->GetParameterValue(VAR_CLASS, cls);
			if (cls == 2 || cls == 1)
				return;
		}
		if (static_cast<CActor*>(this)->SkillAttack(&msg, data->data1, 100, false))
		{
			result = 1;
			int targetLevel;
			target->GetParameterValue(VAR_CLEVEL, targetLevel);
			if (m_characterInfo.clevel - targetLevel + 90 > GetServerRandom(0, 20000) % 100)
			{
				int x = m_pathInfo.m_moveInfo.xPos;
				int y = m_pathInfo.m_moveInfo.yPos;
				if (m_mapRes->GetRandomPosExceptWarp(x, y))
				{
					const int motionTime = GetAttackMotionTime();
					const unsigned long executionTime = timeGetTime() + 500 + motionTime;
					COMMAND_QUEUE cmd;
					cmd.commandID = TELEPORT_IN;
					cmd.executionTime = executionTime;
					cmd.sender = m_characterInfo.accountID;
					cmd.par1 = (unsigned long)m_mapRes->m_mapName;
					cmd.par2 = x;
					cmd.par3 = y;
					cmd.par4 = 0;
					InsertCommand(&cmd);
					m_mapRes->GetRandomPosByRange(x, y, 2, 2, 0);
					cmd.par2 = x;
					cmd.par3 = y;
					target->InsertCommand(&cmd);
				}
			}
		}
		break;
	case SKID_RG_BACKSTAP:  // CPCFriendClass::RG_BACKSTAP
		break;
	case SKID_SN_FALCONASSAULT:
	{
		const int crow = m_pcSkill.GetSkillLevel(SKID_HT_STEELCROW, 0);
		const int steelCrow = m_pcSkill.GetSkillLevel(SKID_HT_BLITZBEAT, 0);
		msg.par1 = g_skillTypeInfoMgr.SendMsg(NULL, SKID_HT_STEELCROW, SM_GET_PLUSATTPOWER, crow, 0, 0, MSGpar::CVar());
		msg.par1 = ((GetDexValue() / 10 + GetAgiValue() / 2 + steelCrow * 10 + crow * 3) * level * 2 + msg.par1)
			* ((__int64)(m_characterInfo.clevel * 2) + crow * 5 + data->data1) / 100;
		CActorFormula_CommonSupport formula(this);
		msg.par1 = (__int64)(formula.GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_SN_FALCONASSAULT) * msg.par1 / 100.0);
		msg.msgtype = 1;
		result = static_cast<CActor*>(this)->SkillAttack(&msg, 100, 100, false);
		break;
	}
	case SKID_CG_ARROWVULCAN:
		{
			msg.m_Flag = 1;
			const int percent = (int)(max(100, m_characterInfo.clevel) / 100.0 * data->data1);  // 0x4b2a37
			if (static_cast<CActor*>(this)->SkillAttack(&msg, percent, data->data2, false))
		{
			BeginSkillPostDelay(SKID, msg.skLevel);
			m_pcBattle.CheckPushingSkill(SKID, target);
			m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
		}
		if (useArrow)
					m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(1));
				return;
			}
			case SKID_WS_CARTTERMINATION:
	{
		const int cost = ((int)data->data5 + 5) * 100;
		if (GetEffective(EFST_CARTBOOST, 0) && m_characterInfo.money >= cost)
		{
			const int percent = (int)(m_pcitemInventoryMgr.m_cartItem.GetWeight() / data->data1 / 10);
			if (static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, false))
			{
				result = 1;
				UpdateParameterValue(VAR_MONEY, -cost);
				SetHandicapState(BODY_STUN, target, data->data2, 0, 0, 0, 0);
			}
		}
		else
		{
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
			return;
		}
		break;
	}
	case SKID_CR_ACIDDEMONSTRATION:
		result = CR_ACIDDEMONSTRATION(target, data->data5, data->data3, data->data2);
		break;
	default:
		if (GetCharSkill()->AttSkillToChar(this, target, SKID, data, &msg) == -1)
			result = 1;
		break;
	}

	if (useArrow)
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(1));
	BeginSkillPostDelay((unsigned short)SKID, msg.skLevel);
	if (result == 1)
	{
		m_pcBattle.CheckPushingSkill(SKID, target);
		m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
	}
}

// Second-class skill check, per the cut (the 2005 draft differs for Graffiti and Acid Terror).
// 0x132-0x139 and 0x18b use the second-job category and IsRightForm; 0x13c-0x142 and 0x144-0x14a test the weapon class.
// OFFSET: 0x004B32A6
// FUNCTION: fn_04530
int CPC::IsSkillEnable22_2(int SKID, int level, int& failReason, CCharacter* target)
{
	CITP* weapon = GetITPEquipedWeapon();
	unsigned short weaponClass = 0;
	if (weapon != NULL)
		weaponClass = weapon->GetClass();
	failReason = USESKILL_FAIL;
	int result = 0;

	switch (SKID)
	{
	case SKID_RG_RAID:
		if (GetEffectState() & EFFECTSTATE_BURROW)
			result = 1;
		break;
	case SKID_RG_GRAFFITI:
		if (IsExistItem(716, 1, true))
			result = 1;
		else
			failReason = USESKILL_FAIL_REDJAMSTONE;
		break;
	case SKID_AM_ACIDTERROR:
		if (target != NULL && target->IsTarget(this, 0) && GetItemCount(0x1be0) >= 1)
			result = 1;
		break;
	case SKID_DC_THROWARROW: case SKID_DC_UGLYDANCE: case SKID_DC_HUMMING: case SKID_DC_DONTFORGETME: case SKID_DC_FORTUNEKISS: case SKID_DC_SERVICEFORYOU:
		// 0x4b3407, 0x4b33be: effect 0x30d opens this song to both instruments
		if (SKID == SKID_DC_FORTUNEKISS && GetEffective(EFST_CLOWN_N_GYPSY_CARD, 0) != 0)
		{
			if (weaponClass == WEAPONTYPE_INSTRUMENT || weaponClass == WEAPONTYPE_WHIP)
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		else
		{
			if (weaponClass == WEAPONTYPE_WHIP)
				result = 1;
			else if (weaponClass == WEAPONTYPE_INSTRUMENT && GetEffective(EFST_SOULLINK, 0) == 0x13)
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_BA_MUSICALSTRIKE:
	case SKID_BA_WHISTLE: case SKID_BA_ASSASSINCROSS: case SKID_BA_POEMBRAGI: case SKID_BA_APPLEIDUN:
		// 0x4b3407, 0x4b33be: effect 0x30d opens this song to both instruments
		if (SKID == SKID_BA_POEMBRAGI && GetEffective(EFST_CLOWN_N_GYPSY_CARD, 0) != 0)
		{
			if (weaponClass == WEAPONTYPE_INSTRUMENT || weaponClass == WEAPONTYPE_WHIP)
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		else
		{
			if (weaponClass == WEAPONTYPE_INSTRUMENT || (weaponClass == WEAPONTYPE_WHIP && GetEffective(EFST_SOULLINK, 0) == 0x13))
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	case SKID_SN_SHARPSHOOTING:
		if (weaponClass != WEAPONTYPE_BOW)
			failReason = USESKILL_FAIL_THIS_WEAPON;
		else
			result = 1;
		break;
	case SKID_SN_FALCONASSAULT:
		if (GetEffectState() & EFFECTSTATE_BIRD)
			result = 1;
		break;
	case SKID_WS_CARTBOOST:
	{
		int value;
		GetParameterValue(VAR_ISCARTON, value);
		if (value != 0)
			return 1;
		return 0;
	}
	case SKID_CG_ARROWVULCAN:
	case SKID_CG_HERMODE:
	{
		short cat = (short)GetCategorySecondJob(m_characterInfo.job);
		if (cat == 0x13)
		{
			if (weaponClass == WEAPONTYPE_INSTRUMENT)
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		else if (cat == 0x14)
		{
			if (weaponClass == WEAPONTYPE_WHIP)
				result = 1;
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		break;
	}
	case SKID_ASC_CDP:
		if (GetItemCount(0x291) >= 1 && GetItemCount(0x2c9) >= 1 && GetItemCount(0x3a9) >= 1
			&& GetItemCount(0x3ab) >= 1 && GetItemCount(0x3b8) >= 1 && GetItemCount(0x3cc) >= 1
			&& GetItemCount(0x1b79) >= 1)
			result = 1;
		else
			failReason = USESKILL_FAIL_STUFF_INSUFFICIENT;
		break;
	case SKID_CG_MOONLIT:
		if (m_mapRes != NULL)
		{
			if (m_mapRes->IsExsistCells(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 4, 1))
				return 0;
			if (CPCFriendClass::IsWarpNPCAround(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 7, m_mapRes) == true)
				return 0;
		}
		if (GetCategorySecondJob(m_characterInfo.job) == 0x13)
		{
			if (weaponClass == WEAPONTYPE_INSTRUMENT)
			{
				result = 1;
				if (!IsRightForm(SKID_CG_MOONLIT, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 0))
					result = 0;
			}
			else
				failReason = USESKILL_FAIL_THIS_WEAPON;
		}
		else if (GetCategorySecondJob(m_characterInfo.job) == 0x14)
		{
			if (weaponClass != WEAPONTYPE_WHIP)
				failReason = USESKILL_FAIL_THIS_WEAPON;
			else
			{
				result = 1;
				if (!IsRightForm(SKID_CG_MOONLIT, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 0))
					result = 0;
			}
		}
		break;
	default:
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo((unsigned short)SKID);
		if (info != NULL)
			return info->IsSpellConditionGratify(this, target, level, failReason);
		result = 1;
		break;
	}
	}
	return result;
}



// Ground skills with a custom register convention (ECX = this, EDX = the packet, id on the stack).
// a = skill id, b = unused, c = MSG_TYPE5_SIXDWORD*.
void SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(CPC* const in_cpPlayer, int in_SKID, int in_ITID, int in_Count);


// ASB6 0x47415c, SKID_CR_CULTIVATION. Returns whether it worked and, if not, the fail cause (name ours).
// OFFSET: 0x004B7FC3
// FUNCTION: fn_04543
CPC::CULTIVATION_RESULT CPC::OnGroundCultivation(int in_skLevel, int in_useSP, int in_xPos, int in_yPos)
{
	static CSkillTypeInfo* const s_skillInfo = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_CR_CULTIVATION);
	int x = 0, y = 0;
	GetParameterValue(VAR_CURXPOS, x);
	GetParameterValue(VAR_CURYPOS, y);
	if (!GetMapRes()->IsDirectPath2(x, y, in_xPos, in_yPos, 1))
		return CULTIVATION_RESULT(false, 26);
	if (GetCountInArea(in_xPos, in_yPos, 0, 1, 1, 0) > 0)
		return CULTIVATION_RESULT(false, 26);
	// a failed roll costs no item
	if (GetServerRandom(0, 20000) % 100 < 50)
		return CULTIVATION_RESULT(false, 10);
	if (in_skLevel == 1)
	{
		if (!ConsumeItem(0x399, 1, 0, 0))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_CR_CULTIVATION, 0x399, 1);
			return CULTIVATION_RESULT(false, 70);
		}
	}
	else if (in_skLevel == 2)
	{
		if (!ConsumeItem(0x389, 1, 0, 0))
		{
			SendPacket_ZC_ACK_TOUSESKILL_FAIL_NEED_ITEM(this, SKID_CR_CULTIVATION, 0x389, 1);
			return CULTIVATION_RESULT(false, 70);
		}
	}
	else
		return CULTIVATION_RESULT(false, 10);
	const int r = GetServerRandom(0, 20000) % 100;
	int mob = 0;
	if (in_skLevel == 1)
	{
		if (r < 50)
			mob = 0x43c;
		else
			mob = 0x43d;
	}
	else if (in_skLevel == 2)
	{
		if (r < 30)
			mob = 0x438;
		else if (r < 55)
			mob = 0x436;
		else if (r < 80)
			mob = 0x439;
		else if (r < 90)
			mob = 0x43a;
		else if (r < 98)
			mob = 0x437;
		else
			mob = 0x43b;
	}
	CNPC* npc = CallMonster(mob, in_xPos, in_yPos, m_characterInfo.mapName,
		g_monParameter.GetMonsterName(mob), GetAccountID(), GetCharacterID(), g_monParameter.GetMonsterType(mob));
	if (npc != NULL)
		npc->SetMyCreatorPCAID(0, 0x493e0);
	UpdateParameterValue(VAR_SP, -in_useSP);
	CAchievementMgr::GetObj()->Update(m_achievementMgr, 0x2c, 1);
	return CULTIVATION_RESULT(true, 0);
}

// OFFSET: 0x004B3654
// FUNCTION: fn_04531
void CPC::OnGroundSkill22_2(int SKID, int targetAID, int par)
{
	MSG_TYPE5_SIXDWORD* msg = (MSG_TYPE5_SIXDWORD*)par;
	if (m_mapRes == NULL)
		return;
	const int xPos = (int)msg->data1;
	const int yPos = (int)msg->data2;
	const int msgSP = (int)msg->data5;
	const int msgLevel = (int)msg->data6;
	int result = 0;
	unsigned char cause = USESKILL_FAIL;
	switch (SKID)
	{
	case SKID_RG_GRAFFITI:
	{
		if (m_pcSkill.m_graffitiAID != 0 && g_characterMgr.FindCharacter(m_pcSkill.m_graffitiAID, 3) != NULL)
			break;
		if (g_characterMgr.GetSkill(SKID_RG_GRAFFITI, xPos, yPos, m_mapRes) != NULL)
			break;
		if (!IsExistItem(0x2cc, 1, true))
			break;
		g_characterMgr.SendMsg(NULL, m_pcSkill.m_graffitiAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		UpdateParameterValue(VAR_SP, -msgSP);
		CSkill* graffiti = g_characterMgr.CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), xPos, yPos, m_mapRes, 0xb0,
			m_characterInfo.accountID, timeGetTime() + msg->data4, msgLevel, SKID_RG_GRAFFITI, 1, 0, 0, -1);
		if (graffiti != NULL)
		{
			graffiti->SetTalkBoxcontents(m_pcSkill.GetContents(SKID_RG_GRAFFITI));
			m_pcSkill.m_graffitiAID = graffiti->GetAccountID();
			ConsumeItemByUseSkill(0x2cc, 1, true);
		}
		result = 1;
		break;
	}
	case SKID_AM_DEMONSTRATION:
		if (GetCountInArea(xPos, yPos, 1, 1, 1, 0) != 0)
			break;
		if (!ConsumeItem(0x1bdf, 1, 0, 0))
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		g_characterMgr.CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), xPos, yPos, m_mapRes, 0xb1,
			m_characterInfo.accountID, timeGetTime() + msg->data4, msgLevel, SKID_AM_DEMONSTRATION, 1, 0, 0, -1);
		result = 1;
		break;
	case SKID_AM_CANNIBALIZE:
	{
		const int jobs[5] = { 0x635, 0x62b, 0x627, 0x613, 0x636 };
		if (msgLevel < 1 || msgLevel > 5)
			break;
		if (!m_mapRes->IsMovableCell(xPos, yPos))
			break;
		MONSTER_CREATED_BYSKILL* info = m_pcSkill.GetMonsterCreatedBySkill(SKID_AM_CANNIBALIZE);
		if (info != NULL)
		{
			if (info->monsterJob != jobs[msgLevel - 1])
				break;
			if (info->count >= m_pcSkill.GetLimitNumByCannibalize(jobs[msgLevel - 1]))
				break;
		}
		if (!ConsumeItem(0x1be1, 1, 0, 0))
			break;
		if (SummonMobBySkill(jobs[msgLevel - 1], msg->data3 + m_characterInfo.clevel * 10, msg->data4, xPos, yPos) == NULL)
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	}
	case SKID_AM_SPHEREMINE:
	{
		MONSTER_CREATED_BYSKILL* info = m_pcSkill.GetMonsterCreatedBySkill(SKID_AM_SPHEREMINE);
		if (info != NULL && info->count >= 3)
			break;
		if (!ConsumeItem(0x1be2, 1, 0, 0))
			break;
		if (SummonMobBySkill(0x476, msg->data3, msg->data4, xPos, yPos) == NULL)
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	}
	case SKID_CR_SLIMPITCHER:
	{
		int ITID;
		if (msg->data6 == 10)
			ITID = 0x223;
		else if (msg->data6 >= 6)
			ITID = 0x222;
		else
			ITID = 0x221;
		CITPHeal* itp = static_cast<CITPHeal*>(g_itpMgr.GetITP(ITID));
		if (itp == NULL)
			break;
		if (!ConsumeItem(ITID, 1, 0, 0))
			break;
		NEIGHBORHOOD_SECTION sections;
		m_mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, msg->data3, &sections);
		for (int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* characters = sections.section[i];
			if (characters == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = characters->begin(); it != characters->end(); ++it)
			{
				CCharacter* target = *it;
				if (target == NULL || target->GetType() != PC_TYPE)
					continue;
				const unsigned long AID = target->GetAccountID();
				PosInfo targetPos;
				target->GetParameterValue(VAR_CURXPOS, targetPos.x);
				target->GetParameterValue(VAR_CURYPOS, targetPos.y);
				if (abs(xPos - targetPos.x) > msg->data3 || abs(yPos - targetPos.y) > msg->data3)
					continue;
				if (target != this && !IsMyPartyMember(AID) && !IsMyGuildMember(target, 1))
					continue;
				int isSP = 0;
				int amount;
				if (itp->m_maxHp == 0)
					amount = itp->m_minHp;
				else
					amount = itp->m_minHp + GetServerRandom(0, 20000) % max(itp->m_maxHp - itp->m_minHp, 1);
				if (amount == 0)
				{
					isSP = 1;
					if (itp->m_maxSp == 0)
						amount = itp->m_minSp;
					else
						amount = itp->m_minSp + GetServerRandom(0, 20000) % max(itp->m_maxSp - itp->m_minSp, 1);
				}
				__int64 heal = amount * (g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_LEARNINGPOTION, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0), 0, 0, 0)
					+ g_skillTypeInfoMgr.SendMsg(NULL, SKID_CR_SLIMPITCHER, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_CR_SLIMPITCHER, 0), 0, 0, 0)) / 100;
				CPC* pc = static_cast<CPC*>(target);
				short skillLevel;
				if (isSP == 0)
				{
					int VIT;
					target->GetParameterValue(VAR_VIT, VIT);
					heal += heal * VIT / 50;
					skillLevel = pc->m_pcSkill.GetSkillLevel(SKID_SM_RECOVERY, 0);
				}
				else
				{
					int INT;
					target->GetParameterValue(VAR_INT, INT);
					heal += heal * INT / 50;
					skillLevel = pc->m_pcSkill.GetSkillLevel(SKID_MG_SRECOVERY, 0);
				}
				heal += skillLevel * heal / 10;
				ApplyHealSkillPercent(heal);
				if (target->GetEffective(EFST_BERSERK, 0) > 0)
					heal = 0;
				if (isSP == 0)
				{
					target->UpdateParameterValue(VAR_HP, heal);
					NotifyUseSkill(SKID_AL_HEAL, AID, 0, heal, true);
				}
				else
				{
					target->UpdateParameterValue(VAR_SP, heal);
					NotifyUseSkill(SKID_MG_SRECOVERY, AID, 0, heal, true);
				}
			}
		}
		UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	}
	case SKID_CG_HERMODE:
	{
		if (!IsSiegeMode() && !IsBattleFieldMode())
			break;
		// the caster must stand next to a warp NPC; the 7x7 cells go around the caster, not the target cell
		std::vector<CNPC*> warps = g_characterMgr.GetWarpNpcList(m_mapRes);
		const int myX = m_pathInfo.m_moveInfo.xPos;
		const int myY = m_pathInfo.m_moveInfo.yPos;
		bool isNear = false;
		for (std::vector<CNPC*>::iterator it = warps.begin(); it != warps.end(); ++it)
		{
			CNPC* npc = *it;
			if (abs(npc->m_pathInfo.m_moveInfo.xPos - myX) < npc->m_characterInfo.xSize + 3
				&& abs(npc->m_pathInfo.m_moveInfo.yPos - myY) < npc->m_characterInfo.ySize + 3)
			{
				isNear = true;
				break;
			}
		}
		if (!isNear)
			break;
		const unsigned long groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int dx = -3; dx <= 3; ++dx)
		{
			for (int dy = -3; dy <= 3; ++dy)
			{
				CSkill* skill = g_characterMgr.CreateSkill2(groupID, myX + dx, myY + dy, m_mapRes, 0xb9, m_characterInfo.accountID,
					timeGetTime() + msg->data4, msgLevel, SKID_CG_HERMODE, 1, 0, 0, -1);
				if (skill != NULL)
					m_pcSkill.AddPlayingSkill(skill->GetAccountID(), dx, dy);
			}
		}
		SetEffective(EFST_HERMODE, msg->data4, 5, 0, 0, 1);
		UpdateParameterValue(VAR_SP, -msgSP);
		int lesson;
		if (GetCategorySecondJob(m_characterInfo.job) == JT_BARD)
			lesson = m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 1);
		else
			lesson = m_pcSkill.GetSkillLevel(SKID_DC_DANCINGLESSON, 1);
		SetEffective(EFST_BDPLAYING, msg->data4, 5000, lesson * 0x28 - 500, 0x1e8, 0);
		m_pcSkill.m_playStartedTime = timeGetTime();
		m_pcSkill.m_encoreSKID = 0x1e8;
		m_pcSkill.m_encoreSkLevel = msgLevel;
		result = 1;
		break;
	}
	case SKID_CR_CULTIVATION:
	{
		const CULTIVATION_RESULT cultivation = OnGroundCultivation(msgLevel, msgSP, xPos, yPos);
		result = cultivation.isOK;
		cause = cultivation.cause;
		break;
	}
	case SKID_DE_NIGHTMARE:
	{
		const char spirits = GetEffective(EFST_DENERGY, 0);
		UpdateParameterValue(VAR_SP, -msgSP);
		if (spirits < 3)
			break;
		if (m_pcSkill.GetMonsterCreatedBySkill(SKID_DE_NIGHTMARE) != NULL)
			break;
		const int data3 = (int)msg->data3;
		if (GetServerRandom(0, 20000) % 100 == 0)
		{
			if (SummonMobBySkill(0x563, data3 * 10, (int)msg->data4 * 10, xPos, yPos) == NULL)
				break;
			SetEffective(EFST_DACCEL, 0x270f, -0x4b, 0, 0, 1);
			result = 1;
		}
		else
		{
			if (SummonMobBySkill(0x425, data3, (int)msg->data4, xPos, yPos) == NULL)
				break;
			SetEffective(EFST_DACCEL, 0x270f, 0x19, 0, 0, 1);
			result = 1;
		}
		break;
	}
	}
	if (result != 0)
	{
		NotifyGroundSkillUsing(SKID, msgLevel, xPos, yPos, timeGetTime());
		BeginSkillPostDelay(SKID, msgLevel);
		m_pcBattle.CheckSkillSpecialOption(SKID, this, xPos, yPos);
	}
	else
		SkillUseAck(SKID, 0, false, cause);
}

// The bard and dancer songs, Demonstration, Hermode's Rod and the Moonlit Water Mill on whoever stands in them:
// this is the caster, target the touching character, data1 the source AID, data2 the level, data3 the SKID.
// safebuffers: the base has no /GS cookie here, ours gets one for the PosInfo local.
// 0x4b421d: the songs have operations of their own there (PCSongsAsb7.inc)
// OFFSET: 0x004B421D
// FUNCTION: fn_04533
void CPC::OnTouchedSkillObj22_2(CCharacter* target, MSG_TYPE4_FIVEDWORD* data, int par)
{
	const int type = target->GetType();
	SKILLATTACK_MSG msg;
	int x, y;
	target->GetParameterValue(VAR_CURXPOS, x);
	target->GetParameterValue(VAR_CURYPOS, y);
	const int SKID = (int)data->data3;
	const int& level = (int)data->data2;
	msg.skLevel = (short)level;
	switch ((int)data->data3)
	{
	case SKID_AM_DEMONSTRATION:
		{
			msg.SKID = (unsigned short)SKID;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)level;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.srcAID = (unsigned long)data->data1;
			msg.m_Cell1 = (short)x;
			msg.m_Cell2 = (short)y;
			const int percent = (m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0) + level * 6) * 10;
			if (static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, false) != 0 && type == PC_TYPE)
			{
				const int chance = g_skillTypeInfoMgr.SendMsg(NULL, SKID, SM_GETINFO_SKILL, level, 2, 0, MSGpar::CVar());
				if (chance > GetServerRandom(0, 20000) % 100)
					CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
			}
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 500, SKID, 0, MSGpar::CVar());
		}
		break;
	case SKID_CG_MOONLIT:
		{
			if (m_pcSkill.GetPartnerAID() == target->GetAccountID())
				return;
			int dir;
			target->GetParameterValue(VAR_CURDIR, dir);
			PosInfo pos;
			GetPushedPosition2(x, y, dir, 2, pos);
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_KNOCKBACK, pos.x, pos.y, par, MSGpar::CVar());
		}
		break;
	case SKID_CG_HERMODE:
		{
			const int state = target->GetEffective(EFST_HERMODE, 0);
			if (type != PC_TYPE)
				return;
			CPC* const pc = static_cast<CPC*>(target);
			if (!IsMyPartyMember(target->GetAccountID()) && m_characterInfo.GuildID != pc->m_characterInfo.GuildID)
			{
				if (state != 0)
					target->ResetEffective(EFST_HERMODE, 0);
				return;
			}
			if (state != 0)
				return;
			if (GetCategorySecondJob(pc->m_characterInfo.job) != JT_LINKER)
			{
				std::map<int, EFFECTIVE_INFO>::iterator endure = pc->m_effectiveList.find(1);
				if (endure != pc->m_effectiveList.end())
				{
					if (endure->second.time != 9999)
						target->ResetEffective(EFST_ENDURE, 0);
				}
				else
				{
					std::map<int, EFFECTIVE_INFO>::iterator other = pc->m_effectiveList.find(0x13b);
					if (other != pc->m_effectiveList.end() && other->second.time != 9999)
						target->ResetEffective(EFST_ENDURE_MDEF, 0);
				}
				for (int i = 0; i < g_ResetIndexTableCount; ++i)
				{
					const int id = g_ResetIndexTable[i];
					if ((id >= 0x36 && id <= 0x39) || (id >= 0x32 && id <= 0x35) || id == 0x6b)
						continue;
					target->ResetEffective(id, 0);
				}
			}
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_HERMODE, 9999, 1, MSGpar::CVar());
		}
		break;
	}
}


// Second-class skills on another character (repair weapon, steal coin, the strips, potion pitcher, the chemical
// protections, Marionette, the Soul Linker spirits, Full Protection, Tarot Card...), per the cut. LTCG convention:
// ECX = this, EDX = the MSG_TYPE4_FIVEDWORD* (par), SKID, targetAID and the CVar on the stack (ret 0xc).
// 2005's skills set their own delay after use; the later zones do it for all of them (BeginSkillPostDelay)
#define OWN_POSTDELAY(time)
#define POTION_RANGE_MIN 1

// 0x4b2fad: whom the Soul Linker's Kaite, Kaupe, Kaahi and Kaizel reach (name ours): another Soul Linker, the caster's
// spouse, parents and child, and anybody when the caster has the Soul Linker's spirit
// OFFSET: 0x004B2FAD
// FUNCTION: fn_04528
static bool IsSoulLinkerSkillTarget(CPC* const in_cpSrc, CCharacter* const in_cpTarget)
{
	if (in_cpTarget->GetType() != PC_TYPE)
		return false;
	if (in_cpSrc->GetEffective(EFST_SOULLINK, 0) == JT_LINKER)
		return true;
	if (CPC::GetCategorySecondJob(static_cast<CPC*>(in_cpTarget)->m_characterInfo.job) == JT_LINKER)
		return true;
	if (in_cpSrc->m_marriageInfo.partnerGID != 0 && in_cpTarget == g_characterMgr.FindPCByGID(in_cpSrc->m_marriageInfo.partnerGID))
		return true;
	FAMILY_INFO* const family = &in_cpSrc->m_familyInfo;
	if (family == NULL)
		return false;
	if (in_cpSrc->IsBaby())
	{
		if (g_characterMgr.FindPCByGID(family->father) == in_cpTarget)
			return true;
		if (g_characterMgr.FindPCByGID(family->mother) == in_cpTarget)
			return true;
	}
	if (g_characterMgr.FindPCByGID(family->baby) == in_cpTarget)
		return true;
	return false;
}

// OFFSET: 0x004B451C
// FUNCTION: fn_04534
void CPC::OperSkillToChar22_2(int SKID, int targetAID, int par, MSGpar::CVar var)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)par;
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
	{
		if (MSGpar::IsNotifySkillAck(SKID, var))
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
		return;
	}
	int noMagic;
	target->GetParameterValue(VAR_ISMAGICIMMUNE, noMagic);
	if (noMagic != 0 && g_skillTypeInfoMgr.GetSkillPattern(SKID) == 2)
		return;
	int type = target->GetType();
	int job;
	target->GetParameterValue(VAR_JOB, job);
	if (job == JT_EMPELIUM)  // JT_EMPELIUM
		return;
	int cls;
	target->GetParameterValue(VAR_CLASS, cls);
	if (cls == 4)
		return;
	if (type == PC_TYPE && target->GetEffective(EFST_BASILICA, 0) != 0)
		return;

	int ok = 0;
	bool spUsed = false;
	const int msgSP = (int)msg->data4;
	const int msgLevel = (int)msg->data5;
	switch (SKID)
	{
	case SKID_BS_REPAIRWEAPON:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (type == PC_TYPE)
		{
			ok = static_cast<CPC*>(target)->m_pcitemInventoryMgr.OnNotifyRepairItemList(this);
			if (ok == 1)
				SetEffective(EFST_BS_REPAIRWEAPON_OPERATOR, 0x270f, targetAID, 0, 0, 0);  // the state locks the target and keeps its AID
		}
		break;
	case SKID_RG_STEALCOIN:
	{
		m_pcClientUpdater.StopMove();
		if (type != NPC_MOB_TYPE)
			break;
		if (!target->IsTarget(this, 1))
			break;
		if (static_cast<CNPC*>(target)->m_npcStateUpdater.m_isZenyLost != 0)  // the mob's coin was stolen
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		int level;
		target->GetParameterValue(VAR_CLEVEL, level);
		int chance = (int)(GetDexValue() / 2 + GetLukValue() / 2 + (m_characterInfo.clevel - level) * 2 + msg->data1);
		if (chance > GetServerRandom(0, 20000) % 1000)
		{
			static_cast<CNPC*>(target)->m_npcStateUpdater.m_isZenyLost = 1;
			int oldMoney = m_characterInfo.money;
			AddMoney(GetServerRandom(level * 8, level * 10) + msgLevel * level / 10);
			COMMAND_QUEUE cmd;
			cmd.commandID = ATTACKED_IN;
			cmd.executionTime = timeGetTime();
			cmd.par1 = 0;
			cmd.par2 = 1;
			cmd.sender = m_characterInfo.accountID;
			cmd.par5 = SKID_RG_STEALCOIN;
			target->InsertCommand(&cmd);
			NotifyUseSkill(SKID_RG_STEALCOIN, targetAID, m_characterInfo.accountID, m_characterInfo.money - oldMoney, true);
			m_pcBattle.CheckSkillSpecialOption(SKID_RG_STEALCOIN, target, 0, 0);
			BeginSkillPostDelay(SKID_RG_STEALCOIN, msgLevel);
			return;
		}
		spUsed = true;
		break;
	}
	// Full Strip calls the four strips with data3 = ST_FULLSTRIP and reads the result back from data3.
	case SKID_RG_STRIPWEAPON:
	{
		if (type != PC_TYPE && type != NPC_MOB_TYPE)
			break;
		if (!target->IsTarget(this, 0))
			break;
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			break;
		if (target->GetEffective(EFST_NOEQUIPWEAPON, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		spUsed = true;
		if (type == PC_TYPE && target->GetEffective(EFST_PROTECTWEAPON, 0))
			break;
		int targetDex;
		target->GetParameterValue(VAR_DEX, targetDex);
		int chance = (int)msg->data1 + (GetDexValue() - targetDex) * 2;
		if (msg->data3 == SKID_ST_FULLSTRIP)
			chance = (int)msg->data1;
		if (GetServerRandom(0, 20000) % 1000 < chance)
		{
			int time;
			if (type == PC_TYPE)
			{
				if (static_cast<CPC*>(target)->GetEquipItem(LOCATION_RARM) == NULL)
					break;
				time = (GetDexValue() + (((int)msg->data5 + 4) * 30 - targetDex)) * 500;
				static_cast<CPC*>(target)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);
				static_cast<CPC*>(target)->CheckWeaponState();
			}
			else
			{
				time = (GetDexValue() + (((int)msg->data5 + 2) * 30 - targetDex)) * 1000;
				static_cast<CNPC*>(target)->SetATKPercentInfo(SKID_RG_STRIPWEAPON, time, -10);
			}
			g_characterMgr.SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_NOEQUIPWEAPON, time, 1 , MSGpar::CVar());
			ok = 1;
		}
		if (msg->data3 == SKID_ST_FULLSTRIP)
		{
			msg->data3 = ok;
			return;
		}
		if (msg->data3 == 0x8a8)
			return;
		break;
	}
	case SKID_RG_STRIPSHIELD:
	{
		if (type == SKILL_TYPE)
			return;
		if (!target->IsTarget(this, 0))
			break;
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			break;
		if (target->GetEffective(EFST_NOEQUIPSHIELD, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		spUsed = true;
		if (type == PC_TYPE && target->GetEffective(EFST_PROTECTSHIELD, 0))
			break;
		int targetDex;
		target->GetParameterValue(VAR_DEX, targetDex);
		int chance = (int)msg->data1 + (GetDexValue() - targetDex) * 2;
		if (msg->data3 == SKID_ST_FULLSTRIP)
			chance = (int)msg->data1;
		if (GetServerRandom(0, 20000) % 1000 < chance)
		{
			if (type == PC_TYPE)
			{
				IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
				if (item != NULL)
				{
					CITP* itp = g_itpMgr.GetITP(item->m_ID);
					if (itp != NULL && !itp->IsWeapon())
					{
						int time = (GetDexValue() + (((int)msg->data5 + 4) * 30 - targetDex)) * 500;
						static_cast<CPC*>(target)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_LARM);
						target->SetEffective(EFST_NOEQUIPSHIELD, time, 1, 0, 0, 0);
						ok = 1;
						static_cast<CPC*>(target)->CheckWeaponState();
					}
				}
			}
			else
			{
				int time = (GetDexValue() + (((int)msg->data5 + 2) * 30 - targetDex)) * 1000;
				g_characterMgr.SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_NOEQUIPSHIELD, time, 1 , MSGpar::CVar());
				ok = 1;
			}
		}
		if (msg->data3 == SKID_ST_FULLSTRIP)
		{
			msg->data3 = ok;
			return;
		}
		break;
	}
	case SKID_RG_STRIPARMOR:
	{
		if (type == SKILL_TYPE)
			return;
		if (!target->IsTarget(this, 0))
			break;
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			break;
		if (target->GetEffective(EFST_NOEQUIPARMOR, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		spUsed = true;
		if (type == PC_TYPE && target->GetEffective(EFST_PROTECTARMOR, 0))
			break;
		int targetDex;
		target->GetParameterValue(VAR_DEX, targetDex);
		int chance = (int)msg->data1 + (GetDexValue() - targetDex) * 2;
		if (msg->data3 == SKID_ST_FULLSTRIP)
			chance = (int)msg->data1;
		if (GetServerRandom(0, 20000) % 1000 < chance)
		{
			int time;
			if (type == PC_TYPE)
			{
				if (static_cast<CPC*>(target)->GetEquipItem(LOCATION_BODY) == NULL)
					break;
				time = (GetDexValue() + (((int)msg->data5 + 4) * 30 - targetDex)) * 500;
				static_cast<CPC*>(target)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_BODY);
			}
			else
			{
				int stat;
				target->GetParameterValue(VAR_VIT, stat);
				stat = stat * 40 / 100;
				time = (GetDexValue() + (((int)msg->data5 + 2) * 30 - targetDex)) * 1000;
				TestTrace(this, "STRIPARMOR : -Vit = %d", stat);
				g_characterMgr.SendMsg(NULL, target, CM_VIT_CHANGE, -stat, time, SKID_RG_STRIPARMOR , MSGpar::CVar());
			}
			g_characterMgr.SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_NOEQUIPARMOR, time, 1 , MSGpar::CVar());
			ok = 1;
		}
		if (msg->data3 == SKID_ST_FULLSTRIP)
		{
			msg->data3 = ok;
			return;
		}
		break;
	}
	case SKID_RG_STRIPHELM:
	{
		if (type == SKILL_TYPE)
			return;
		if (!target->IsTarget(this, 0))
			break;
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			break;
		if (target->GetEffective(EFST_NOEQUIPHELM, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		spUsed = true;
		if (type == PC_TYPE && target->GetEffective(EFST_PROTECTHELM, 0))
			break;
		int targetDex;
		target->GetParameterValue(VAR_DEX, targetDex);
		int chance = (int)msg->data1 + (GetDexValue() - targetDex) * 2;
		if (msg->data3 == SKID_ST_FULLSTRIP)
			chance = (int)msg->data1;
		if (GetServerRandom(0, 20000) % 1000 < chance)
		{
			int time;
			if (type == PC_TYPE)
			{
				if (static_cast<CPC*>(target)->GetEquipItem(LOCATION_HEAD2) == NULL)
					break;
				time = (GetDexValue() + (((int)msg->data5 + 4) * 30 - targetDex)) * 500;
				static_cast<CPC*>(target)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_HEAD2);
			}
			else
			{
				int stat;
				target->GetParameterValue(VAR_INT, stat);
				stat = stat * 40 / 100;
				time = (GetDexValue() + (((int)msg->data5 + 2) * 30 - targetDex)) * 1000;
				TestTrace(this, "STRIPHELM : -Int = %d", stat);
				g_characterMgr.SendMsg(NULL, target, CM_INT_CHANGE, -stat, time, SKID_RG_STRIPHELM , MSGpar::CVar());
			}
			g_characterMgr.SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_NOEQUIPHELM, time, 1 , MSGpar::CVar());
			ok = 1;
		}
		if (msg->data3 == SKID_ST_FULLSTRIP)
		{
			msg->data3 = ok;
			return;
		}
		break;
	}
	case SKID_RG_FLAGGRAFFITI:
	case SKID_RG_CLEANER:
		if (type != NPC_MOB_TYPE)
		{
			ok = 0;
			break;
		}
		if (job != JT_GUILD_FLAG)
		{
			ok = 0;
			break;
		}
		if (!ConsumeItem((ITEMID)msg->data2, 1, NULL, 0))
		{
			ok = 0;
			break;
		}
		UpdateParameterValue(VAR_SP, -msg->data4);
		static_cast<CNpcEvt*>(target)->m_flagGraffitiNum = (int)msg->data1;
		break;  // these always answer with a failure
	case SKID_AM_POTIONPITCHER:
	{
		if (type != PC_TYPE && type != NPC_HO_TYPE)
			break;
		if (type == PC_TYPE)
		{
			if (target != this && !IsMyPartyMember(targetAID) && !IsMyGuildMember(target, 1))
				break;
		}
		else
		{
			unsigned long owner = static_cast<CNPC*>(target)->m_myParentAID;
			if (owner == 0)
				break;
			if (owner != GetAccountID() && !IsMyPartyMember(owner))
				break;
		}
		ok = 0;
		CITPHeal* itp = (CITPHeal*)g_itpMgr.GetITP((ITEMID)msg->data1);
		if (itp == NULL)
			break;
		if (!ConsumeItem((ITEMID)msg->data1, 1, NULL, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		// the potion heals HP, or SP when it has no HP value
		int healsSP = 0;
		int amount = itp->m_minHp;
		if (itp->m_maxHp != 0)
			amount = GetServerRandom(0, 20000) % max(itp->m_maxHp - itp->m_minHp, 1) + itp->m_minHp;
		if (amount == 0)
		{
			healsSP = 1;
			amount = itp->m_minSp;
			if (itp->m_maxSp != 0)
				amount = GetServerRandom(0, 20000) % max(itp->m_maxSp - itp->m_minSp, 1) + itp->m_minSp;
		}
		int bonus = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_POTIONPITCHER, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AM_POTIONPITCHER, 0), 0, 0 , MSGpar::CVar());
		bonus += g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_LEARNINGPOTION, SM_GETINFO_SKILL, m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0), 0, 0 , MSGpar::CVar());
		__int64 heal = bonus * amount / 100;
		if (healsSP == 0)
		{
			ApplyHealSkillPercent(heal);
			int vit;
			target->GetParameterValue(VAR_VIT, vit);
			heal += vit * heal / 50;
		}
		else
		{
			int intel;
			target->GetParameterValue(VAR_INT, intel);
			heal += intel * heal / 50;
		}
		int recovery;
		if (type == PC_TYPE)
			recovery = static_cast<CPC*>(target)->m_pcSkill.GetSkillLevel(healsSP ? 9 : 4, 0);  // MG_SRECOVERY, SM_RECOVERY
		else
			recovery = 0;
		heal += recovery * heal / 10;
		if (GetEffective(EFST_SOULLINK, 0) == 0x12)  // the alchemist spirit
			heal = (__int64)((m_characterInfo.clevel + 100.0f) / 100.0f * heal);
		if (target->GetEffective(EFST_BERSERK, 0) > 0)
			heal = 0;
		if (healsSP == 0)
		{
			target->GetModifiedHealAmount(heal);
			target->UpdateParameterValue(VAR_HP, heal);
			NotifyUseSkill(SKID_AL_HEAL, targetAID, 0, (int)heal, true);
		}
		else
		{
			target->UpdateParameterValue(VAR_SP, heal);
			NotifyUseSkill(SKID_MG_SRECOVERY, targetAID, 0, (int)heal, true);  // MG_SRECOVERY
		}
		ok = 1;
		break;
	}
	case SKID_AM_CP_WEAPON:
		if (type == PC_TYPE)
		{
			IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && itp->IsWeapon())
				{
					if (ConsumeItem(0x1be3, 1, NULL, 0))  // Glistening Coat
					{
						UpdateParameterValue(VAR_SP, -msg->data4);
						target->SetEffective((int)msg->data1, (int)msg->data2, 1, 0, 0, 0);
						ok = 1;
					}
				}
			}
		}
		break;
	case SKID_AM_CP_SHIELD:
		if (type == PC_TYPE)
		{
			IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && !itp->IsWeapon())
				{
					if (ConsumeItem(0x1be3, 1, NULL, 0))  // Glistening Coat
					{
						UpdateParameterValue(VAR_SP, -msg->data4);
						target->SetEffective((int)msg->data1, (int)msg->data2, 1, 0, 0, 0);
						ok = 1;
					}
				}
			}
		}
		break;
	case SKID_AM_CP_ARMOR:
		if (type == PC_TYPE)
		{
			IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_BODY);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && itp->GetType() == TYPE_ARMOR)
				{
					if (ConsumeItem(0x1be3, 1, NULL, 0))  // Glistening Coat
					{
						UpdateParameterValue(VAR_SP, -msg->data4);
						target->SetEffective((int)msg->data1, (int)msg->data2, 1, 0, 0, 0);
						ok = 1;
					}
				}
			}
		}
		break;
	case SKID_AM_CP_HELM:
		if (type == PC_TYPE)
		{
			IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_HEAD2);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				// the original reads the type through a NULL itp after the first test (as the 2005 build)
				if (itp != NULL && itp->GetType() == TYPE_ARMOR || itp->GetType() == TYPE_ARMORTM || itp->GetType() == TYPE_ARMORTB
					|| itp->GetType() == TYPE_ARMORMB || itp->GetType() == TYPE_ARMORTMB)
				{
					if (ConsumeItem(0x1be3, 1, NULL, 0))  // Glistening Coat
					{
						UpdateParameterValue(VAR_SP, -msg->data4);
						target->SetEffective((int)msg->data1, (int)msg->data2, 1, 0, 0, 0);
						ok = 1;
					}
				}
			}
		}
		break;
	case SKID_CG_MARIONETTE:
	{
		if (GetEffective(EFST_MARIONETTE_MASTER, 0))
		{
			g_characterMgr.SendMsg(NULL, GetEffective(EFST_MARIONETTE_MASTER, 0), CM_RESETEFFECTIVE, EFST_MARIONETTE, 0, 0 , MSGpar::CVar());
			ResetEffective(EFST_MARIONETTE_MASTER, 0);
			return;
		}
		int level;
		target->GetParameterValue(VAR_CLEVEL, level);
		if (type != PC_TYPE)
			break;
		CPC* pc = static_cast<CPC*>(target);
		if (GetCategorySecondJob(m_characterInfo.job) == GetCategorySecondJob(pc->m_characterInfo.job))
			break;
		if (!IsMyPartyMember(targetAID))
			break;
		if (!IsMyArea(target, (int)msg->data1))
			break;
		if (target->GetState() == CHARACTER_STATE_DEAD)
			break;
		if (target->GetEffective(EFST_MARIONETTE, 0))
			break;
		if (target->GetEffective(EFST_MARIONETTE_MASTER, 0))
			break;
		if (target->GetEffective(EFST_QUAGMIRE, 0))
			break;
		if (pc->GetHealthState() & HEALTHSTATE_CURSE)
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		int half[6];
		half[0] = GetDefaultStrValue() / 2;
		half[1] = GetDefaultAgiValue() / 2;
		half[2] = GetDefaultVitValue() / 2;
		half[3] = GetDefaultIntValue() / 2;
		half[4] = GetDefaultDexValue() / 2;
		half[5] = GetDefaultLukValue() / 2;
		int current[6];
		for (int i = 0; i < 6; i++)
		{
			OnChangeStatusAmount(SKID_CG_MARIONETTE, VAR_STR + i, 9999, -half[i]);
			target->GetParameterValue(VAR_STR + i, current[i]);
			if (current[i] < 99)
			{
				half[i] = current[i] + half[i] > 99 ? 99 - current[i] : half[i];
				pc->OnChangeStatusAmount(SKID_CG_MARIONETTE, VAR_STR + i, 9999, half[i]);
			}
		}
		SetEffective(EFST_MARIONETTE_MASTER, 9999, target->GetAccountID(), 0, 0, 0);
		g_characterMgr.SendMsg(NULL, target, CM_SETEFFECTIVE, EFST_MARIONETTE, 9999, m_characterInfo.accountID , MSGpar::CVar());
		ok = 1;
		break;
	}
	case SKID_CR_FULLPROTECTION:
	{
		if (GetItemCount(0x1be3) <= 0)  // Glistening Coat
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		int n = 0;
		if (type == PC_TYPE)
		{
			IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && itp->IsWeapon())
				{
					target->SetEffective(EFST_PROTECTWEAPON, (int)msg->data1, 1, 0, 0, 0);
					n++;
				}
			}
			item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_LARM);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && !itp->IsWeapon())
				{
					target->SetEffective(EFST_PROTECTSHIELD, (int)msg->data1, 1, 0, 0, 0);
					n++;
				}
			}
			item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_BODY);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && itp->GetType() == TYPE_ARMOR)
				{
					target->SetEffective(EFST_PROTECTARMOR, (int)msg->data1, 1, 0, 0, 0);
					n++;
				}
			}
			item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_HEAD2);
			if (item != NULL)
			{
				CITP* itp = g_itpMgr.GetITP(item->m_ID);
				if (itp != NULL && itp->GetType() == TYPE_ARMOR || itp->GetType() == TYPE_ARMORTM || itp->GetType() == TYPE_ARMORTB
					|| itp->GetType() == TYPE_ARMORMB || itp->GetType() == TYPE_ARMORTMB)
				{
					target->SetEffective(EFST_PROTECTHELM, (int)msg->data1, 1, 0, 0, 0);
					n++;
				}
			}
			if (n != 0)
			{
				ConsumeItem(0x1be3, 1, NULL, 0);
				ok = 1;
			}
		}
		spUsed = true;
		break;
	}
	case SKID_CG_TAROTCARD:
		if (!target->IsTarget(this, 0))
			return;
		if (target->GetEffective(EFST_TAROTCARD, 0))
			return;
		if (GetServerRandom(0, 20000) % 100 < msg->data1)
		{
			UpdateParameterValue(VAR_SP, -msgSP);
			int card = m_pcBattle.SetEffectiveByTarotCard(target);
			ok = 1;
			if (card == 6)
				OnShowEffect(card + 0x20a);
			else
				target->OnShowEffect(card + 0x20a);
		}
		spUsed = true;
		break;
	case SKID_RG_CLOSECONFINE:
		ok = m_pcBattle.SK_RG_CloseConfine(msg, target);
		break;
	case SKID_AM_HEALHOMUN:
	{
		if (type != NPC_MOB_TYPE)
		{
			SkillUseAck(SKID_AM_HEALHOMUN, 0, false, USESKILL_FAIL);
			return;
		}
		UpdateParameterValue(VAR_SP, -msg->data4);
		__int64 amount = msg->data5 = (GetIntValue() + m_characterInfo.clevel) / 8 * msg->data1;
		ApplyHealSkillPercent(amount);
		g_characterMgr.SendMsg(this, target, CM_HEAL_HP, (int)amount, 0, 0 , MSGpar::CVar());  // the post delay below keeps the level
		spUsed = true;
		break;
	}
	case SKID_SL_KAITE:
		if (type == PC_TYPE)
			target->ResetEffective(EFST_ASSUMPTIO, 0);
		if (IsSoulLinkerSkillTarget(this, target))
		{
			ok = 1;
			UpdateParameterValue(VAR_SP, -msg->data4);
			target->SetEffective(EFST_KAITE, (int)msg->data1, (int)msg->data2, 0, 0, 1);
		}
		else
		{
			UpdateParameterValue(VAR_SP, -msg->data4);
			SetHandicapState(BODY_STUN, this, 1000, 0, 1000, 0, 0);
		}
		break;
	case SKID_SL_KAUPE:
		if (IsSoulLinkerSkillTarget(this, target))
		{
			ok = 1;
			UpdateParameterValue(VAR_SP, -msg->data4);
			target->SetEffective(EFST_KAUPE, (int)msg->data1, (int)msg->data2, 0, 0, 1);
		}
		else
		{
			UpdateParameterValue(VAR_SP, -msg->data4);
			SetHandicapState(BODY_STUN, this, 1000, 0, 1000, 0, 0);
		}
		break;
	case SKID_SL_KAAHI:
		if (IsSoulLinkerSkillTarget(this, target))
		{
			ok = 1;
			UpdateParameterValue(VAR_SP, -msg->data4);
			target->SetEffective(EFST_KAAHI, (int)msg->data1, (int)msg->data2, 0, 0, 1);
		}
		else
		{
			UpdateParameterValue(VAR_SP, -msg->data4);
			SetHandicapState(BODY_STUN, this, 1000, 0, 1000, 0, 0);
		}
		break;
	case SKID_SL_KAIZEL:
		if (IsSoulLinkerSkillTarget(this, target))
		{
			ok = 1;
			UpdateParameterValue(VAR_SP, -msg->data4);
			target->SetEffective(EFST_KAIZEL, (int)msg->data1, (int)msg->data2, 0, 0, 1);
		}
		else
		{
			UpdateParameterValue(VAR_SP, -msg->data4);
			SetHandicapState(BODY_STUN, this, 1000, 0, 1000, 0, 0);
		}
		break;
	case SKID_AM_BERSERKPITCHER:
	{
		if (type != PC_TYPE)
			break;
		if (GetEffective(EFST_SOULLINK, 0) != 0x12)  // the alchemist's spirit
			break;
		if (!ConsumeItem(0x291, 2, NULL, 0))
			break;
		UpdateParameterValue(VAR_SP, -msg->data4);
		int level;
		target->GetParameterValue(VAR_CLEVEL, level);
		if (level >= 85)
			target->SetEffective(EFST_ATTHASTE_POTION3, 900000, 20, 0, 0, 0);
		ok = 1;
		break;
	}
	case SKID_DA_EARPLUG:
	{
		UpdateParameterValue(VAR_SP, -msg->data4);
		if (type != PC_TYPE)
			break;
		if (GetEffective(EFST_DA_ENERGY, 0) < 2)
			break;
		if (!ConsumeItem(0x1be0, 1, NULL, 0))
			break;
		IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_HEAD2);
		if (item == NULL)
			break;
		if (item->m_ID != 0x8eb)
			break;
		target->SetEffective(EFST_DA_EARPLUG, (int)msg->data1, 1, 0, 0, 1);
		break;  // no ack of success and no post delay
	}
	case SKID_DA_HEADDEF:
	{
		UpdateParameterValue(VAR_SP, -msg->data4);
		if (type != PC_TYPE)
			break;
		if (GetEffective(EFST_DA_ENERGY, 0) < 1)
			break;
		IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_HEAD2);
		if (item == NULL)
			break;
		CITP* itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL)
			break;
		short def;
		itp->GetDefence(def);
		target->SetEffective(EFST_DA_HEADDEF, (int)msg->data1, (int)msg->data2 - def, 0, 0, 1);
		ok = 1;
		break;
	}
	case SKID_DA_FIRSTSLOT:
	{
		UpdateParameterValue(VAR_SP, -msg->data4);
		if (type != PC_TYPE)
			break;
		if (GetEffective(EFST_DA_ENERGY, 0) < 1)
			break;
		IVItEquipItem* item = static_cast<CPC*>(target)->m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
		if (item == NULL)
			break;
		if (item->m_slotInfo.info[0] == 0xff || item->m_slotInfo.info[0] == 0xfe)  // forged or made
			break;
		if (item->m_slotInfo.info[1] != 0 || item->m_slotInfo.info[2] != 0 || item->m_slotInfo.info[3] != 0)
			break;
		if (item->m_slotInfo.info[0] == 0xfdc)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 2, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0xfe4)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 3, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0x100f)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 6, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0x1016)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 9, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0xfdf)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 4, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0x1022)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 1, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0xff0)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 5, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0xfc3)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 7, 0, 0, 1);
		else if (item->m_slotInfo.info[0] == 0xff5)
			target->SetEffective(EFST_DA_FIRSTSLOT, (int)msg->data1, 8, 0, 0, 1);
		else
			break;
		ok = 1;
		break;
	}
	default:
		if (GetCharSkill()->OperSkillToChar(this, target, SKID, msg) == -1)
			ok = 1;
		break;
	}

	if (ok)
	{
		if (MSGpar::IsNotifySkillAck(SKID, var))
			NotifyUseSkill(SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
		m_pcBattle.CheckSkillSpecialOption(SKID, target, 0, 0);
	}
	else
	{
		if (MSGpar::IsNotifySkillAck(SKID, var))
			SkillUseAck(SKID, 0, false, USESKILL_FAIL);
	}
	if (ok || spUsed)
		BeginSkillPostDelay(SKID, msgLevel);
}

// Second-class skills on the caster (Magnum Break, Raid, Pharmacy, the homunculus skills, the songs and dances, EDP,
// True Sight, Wind Walk, Chase Walk, Create Deadly Poison, Twilight Alchemy...), per the cut. LTCG convention:
// ECX = this, EDX = the MSG_TYPE4_FIVEDWORD*, SKID and targetAID on the stack (ret 8).
// the number of items a player has; how many a craft makes
#define HAS_ITEMS(id, n) (GetItemCount(id) >= (n))
#define AM_MANUFACTURE(id, n) m_pcSkill.AM_ManufactureItem(id, 0, n, NULL)

// OFFSET: 0x004B5F5C
// FUNCTION: fn_04535
void CPC::OperSkillToSelf22_2(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* msg = (MSG_TYPE4_FIVEDWORD*)par;
	if (m_mapRes == NULL)
		return;
	const int msgSP = (int)msg->data4;
	const int msgLevel = (int)msg->data5;
	int result = 0;
	m_pcClientUpdater.StopMove();
	switch (SKID)
	{
	case SKID_AM_PHARMACY:
		if (!ConsumeItem(0x1bde, 1, NULL, 0))  // Medicine Bowl
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		OnNotifyMakablePotionItemList();
		result = 1;
		break;
	case SKID_RG_RAID:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		ResetEffectState(EFFECTSTATE_BURROW);
		MSG_TYPE2_THREEDWORD splash;
		splash.data1 = SKID_RG_RAID;
		splash.data2 = (int)msg->data5;
		splash.data3 = 0;
		SplashAttack(msg->data1, (unsigned short)m_pathInfo.m_moveInfo.xPos, (unsigned short)m_pathInfo.m_moveInfo.yPos, 0, 3, 3,
			m_characterInfo.accountID, &splash, msg->data2, 1);
		result = 1;
		break;
	}
	case SKID_SM_MAGNUM:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		MSG_TYPE2_THREEDWORD splash;
		splash.data1 = SKID_SM_MAGNUM;
		splash.data2 = msgLevel;
		splash.data3 = 0;
		SplashAttack(msg->data1, (unsigned short)m_pathInfo.m_moveInfo.xPos, (unsigned short)m_pathInfo.m_moveInfo.yPos, 1, 2, 1,
			m_characterInfo.accountID, &splash, msg->data2, 1);
		SetEffective(EFST_SUB_WEAPONPROPERTY, 10000, 20, 3, 0, 1);
		result = 1;
		break;
	}
	case SKID_AM_CULTIVATION:
		UpdateParameterValue(VAR_SP, -msgSP);
		break;
	case SKID_BD_ENCORE:
		m_pcSkill.m_isEncoreSkill = 1;
		ReduceSPByUseSkill(msgSP);
		m_packetHandler.OnUseSkill(m_pcSkill.m_encoreSKID, m_pcSkill.m_encoreSkLevel, m_characterInfo.accountID);
		m_pcSkill.m_isEncoreSkill = 0;
		result = 1;
		break;
	case SKID_ASC_EDP:
	{
		if (GetEquipItem(LOCATION_RARM) == NULL)
		{
			SkillUseAck(SKID_ASC_EDP, 0, false, USESKILL_FAIL_THIS_WEAPON);
			return;
		}
		if (ConsumeItem(0x2a6, 1, NULL, 0) != 1 && ConsumeItem(0x5815, 1, NULL, 0) != 1)  // either Poison Bottle
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		const unsigned short research = m_pcSkill.GetSkillLevel(SKID_GC_RESEARCHNEWPOISON, 0);
		int time = (int)msg->data2 + (short)research * 3000;
		SetEffective(EFST_EDP, time, (int)msg->data1, (int)msg->data3, 0, 1);  // EFST_EDP
		SetEffective(EFST_SUB_WEAPONPROPERTY, time, 25, 5, 0, 1);
		result = 1;
		break;
	}
	case SKID_SN_SIGHT:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_TRUESIGHT, (int)msg->data3, 1, 0, 0, 1);
		m_pcBattle.SetATKPercentInfo(SKID_SN_SIGHT, (int)msg->data3, (int)msg->data5 * 2);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_BASICHIT, (int)msg->data3, (int)msg->data1);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_CRITICALSUCCESSVALUE, (int)msg->data3, (int)msg->data2);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_STR, (int)msg->data3, 5);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_AGI, (int)msg->data3, 5);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_VIT, (int)msg->data3, 5);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_INT, (int)msg->data3, 5);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_DEX, (int)msg->data3, 5);
		OnChangeStatusAmount(SKID_SN_SIGHT, VAR_LUK, (int)msg->data3, 5);
		result = 1;
		break;
	case SKID_AM_TWILIGHT1:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_SOULLINK, 0) != 0x12)  // the alchemist spirit
			break;
		if (GetItemCount(0x1be8) < 1 || GetItemCount(0x1fd) < 200 || GetItemCount(0x445) < 200)
			break;
		if (!ConsumeItem(0x1bde, 200, NULL, 0))
			break;
		if (m_pcSkill.AM_IsMakableItemBySkill(0x1f8) && m_pcSkill.AM_IsMakableItemByItem(0x1f8))
			m_pcSkill.AM_ManufactureItem(0x1f8, 0, 200, NULL);
		break;
	case SKID_AM_TWILIGHT2:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_SOULLINK, 0) != 0x12)
			break;
		if (GetItemCount(0x1bdd) < 1 || GetItemCount(0x1f8) < 200 || GetItemCount(0x444) < 200 || GetItemCount(0x425) < 200)
			break;
		if (!ConsumeItem(0x1bde, 200, NULL, 0))
			break;
		if (m_pcSkill.AM_IsMakableItemBySkill(0x223) && m_pcSkill.AM_IsMakableItemByItem(0x223))
			m_pcSkill.AM_ManufactureItem(0x223, 0, 200, NULL);
		break;
	case SKID_AM_TWILIGHT3:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_SOULLINK, 0) != 0x12)
			break;
		if (GetItemCount(0x1bd7) < 1 || GetItemCount(0x1bd8) < 1 || GetItemCount(0x1bd9) < 1 || GetItemCount(0x2c9) < 200)
			break;
		if (GetItemCount(0x1b79) >= 500 && GetItemCount(0x389) >= 500 && GetItemCount(0x444) >= 100)
		{
			if (ConsumeItem(0x1bde, 100, NULL, 0))
			{
				if (m_pcSkill.AM_IsMakableItemBySkill(0x3ca) && m_pcSkill.AM_IsMakableItemByItem(0x3ca))
					m_pcSkill.AM_ManufactureItem(0x3ca, 0, 100, NULL);
			}
			if (GetItemCount(0x423) >= 50 && ConsumeItem(0x1bde, 50, NULL, 0))
			{
				if (m_pcSkill.AM_IsMakableItemBySkill(0x1bdf) && m_pcSkill.AM_IsMakableItemByItem(0x1bdf))
					m_pcSkill.AM_ManufactureItem(0x1bdf, 0, 50, NULL);
			}
		}
		if (GetItemCount(0x3a1) < 50 || !ConsumeItem(0x1bde, 50, NULL, 0))
			break;
		if (m_pcSkill.AM_IsMakableItemBySkill(0x1be0) && m_pcSkill.AM_IsMakableItemByItem(0x1be0))
			m_pcSkill.AM_ManufactureItem(0x1be0, 0, 50, NULL);
		break;
	case SKID_AM_TWILIGHT4:
		UpdateParameterValue(VAR_SP, -msgSP);
		if (GetEffective(EFST_SOULLINK, 0) != 0x12)
			break;
		if (GetItemCount(0x1bda) < 1 || GetItemCount(0x408) < 400 || GetItemCount(0x2c9) < 200)
			break;
		if (!ConsumeItem(0x1bde, 200, NULL, 0))
			break;
		if (m_pcSkill.AM_IsMakableItemBySkill(0x1be1) && m_pcSkill.AM_IsMakableItemByItem(0x1be1))
			m_pcSkill.AM_ManufactureItem(0x1be1, 0, 200, NULL);
		break;
	case SKID_ASC_METEORASSAULT:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		const float levelRate = m_characterInfo.clevel / 100.0f;
		int str = 0;
		GetParameterValue(VAR_STR, str);
		MSG_TYPE2_THREEDWORD splash;
		splash.data1 = SKID_ASC_METEORASSAULT;
		splash.data2 = msgLevel;
		splash.data3 = 0;
		SplashAttack((int)((float)(str * 5 + msg->data1) * max(1.0f, levelRate)), (unsigned short)m_pathInfo.m_moveInfo.xPos,
			(unsigned short)m_pathInfo.m_moveInfo.yPos, 0, 2, 2, m_characterInfo.accountID, &splash, msg->data2, 1);
		result = 1;
		break;
	}
	case SKID_WS_CARTBOOST:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_CARTBOOST, (int)msg->data3, (int)msg->data1, 0, 0, 1);
		result = 1;
		break;
	case SKID_CG_MOONLIT:
	{
		CPC* partner = (CPC*)g_characterMgr.FindCharacter(m_pcSkill.m_partnerAID, 0);
		if (partner == NULL)
			break;
		CITP* weapon = partner->GetITPEquipedWeapon();
		if (weapon == NULL)
			break;
		const unsigned short weaponType = weapon->GetClass();
		const int job = CPC::GetCategorySecondJob(partner->m_characterInfo.job);
		if (!((job == JT_BARD || job == JT_DANCER) && (weaponType == 13 || weaponType == 14)))
		{
			partner->SkillUseAck(SKID_CG_MOONLIT, 0, false, USESKILL_FAIL_THIS_WEAPON);
			break;
		}
		g_characterMgr.SendMsg(NULL, partner, CM_SETEFFECTIVE, EFST_BDPLAYING, (int)msg->data1, (int)msg->data3 , MSGpar::CVar());
		partner->SetEffective(EFST_MOON, (int)msg->data1, (int)msg->data5 * 4, 0, 0, 0);
		SetEffective(EFST_MOON, (int)msg->data1, (int)msg->data5 * 4, 0, 0, 1);
		partner->UpdateEffective(EFST_BDPLAYING, SKID_CG_MOONLIT, 2);
		partner->m_pcSkill.m_partnerAID = m_characterInfo.accountID;
		UpdateParameterValue(VAR_SP, -msgSP);
		std::vector<std::pair<short, short> > cells;
		for (int x = -4; x <= 4; ++x)
		{
			for (int y = -4; y <= 4; ++y)
				cells.push_back(std::pair<short, short>((short)x, (short)y));
		}
		CSkill* zone = g_characterMgr.CreateSkillGroup(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes,
			(int)msg->data2, this, timeGetTime() + (int)msg->data1, (unsigned short)msgLevel, SKID_CG_MOONLIT, 1, 0, 1, cells, 4,
			CCharacterMgr::ADD_PC_PLAYING_SKILL);
		if (zone != NULL)
			m_pcSkill.m_playSkillGroupAID = zone->GetAccountID();
		int lesson;
		if (CPC::GetCategorySecondJob(m_characterInfo.job) == JT_BARD)
			lesson = m_pcSkill.GetSkillLevel(SKID_BA_MUSICALLESSON, 1);
		else
			lesson = m_pcSkill.GetSkillLevel(SKID_DC_DANCINGLESSON, 1);
		if (GetEffective(EFST_SOULLINK, 0) == 0x13)  // the bard's and dancer's spirit
			SetEffective(EFST_BDPLAYING, (int)msg->data1, (int)msg->data3, (lesson - 10) * 50, SKID_CG_MOONLIT, 0);
		else
			SetEffective(EFST_BDPLAYING, (int)msg->data1, (int)msg->data3, lesson * 40 - 500, SKID_CG_MOONLIT, 0);
		m_pcSkill.m_playStartedTime = timeGetTime();
		m_pcSkill.m_encoreSKID = SKID_CG_MOONLIT;
		m_pcSkill.m_encoreSkLevel = (unsigned short)msgLevel;
		result = 1;
		break;
	}
	case SKID_ASC_CDP:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		ConsumeItem(0x291, 1, NULL, 0);
		ConsumeItem(0x2c9, 1, NULL, 0);
		ConsumeItem(0x3a9, 1, NULL, 0);
		ConsumeItem(0x3ab, 1, NULL, 0);
		ConsumeItem(0x3b8, 1, NULL, 0);
		ConsumeItem(0x3cc, 1, NULL, 0);
		ConsumeItem(0x1b79, 1, NULL, 0);
#pragma pack(push, 1)
		struct { short PacketType; short result; ITEMID ITID; } packet;  // ZC_ACK_REQMAKINGITEM
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_ACK_REQMAKINGITEM;
		packet.ITID = 0x2a6;
		int chance = (int)(msg->data1 * GetLukValue() / 100) + (int)(msg->data1 * GetDexValue() / 50);
		chance += (int)msg->data1;
		if (chance > GetServerRandom(0, 20000) % 100)
		{
			OnAddItem(0x2a6, 0, 1);
			packet.result = 2;
			Send(sizeof(packet), (const char*)&packet);
			MulticastEffect(5);
		}
		else
		{
			UpdateParameterValue(VAR_HP, GetMaxHP() * -25 / 100);
			if (m_HPAmount <= 0)
				m_pcClientUpdater.OnDead(0);
			packet.result = 3;
			Send(sizeof(packet), (const char*)&packet);
			MulticastEffect(6);
		}
		result = 1;
		break;
	}
	case SKID_ST_PRESERVE:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_PRESERVE, (int)msg->data1, 1, 0, 0, 1);
		result = 1;
		break;
	case SKID_AM_CREATECREATURE:
		break;
	case SKID_AM_CALLHOMUN:
		result = AM_CALLHOMUN(msgSP, msgLevel);
		break;
	case SKID_AM_REST:
		if (!m_pcBattle.RestHomun(0))
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	case SKID_AM_RESURRECTHOMUN:
	{
		CNpcHomun* homun = m_pcBattle.CallHomun(2);
		if (homun == NULL)
			break;
		UpdateParameterValue(VAR_SP, -msgSP);
		const int hp = (int)((__int64)homun->GetMaxHP() * msg->data1 / 100);
		homun->UpdateParameterValue(VAR_HP, hp);
		result = 1;
		break;
	}
	case SKID_BA_FROSTJOKER:
	case SKID_DC_SCREAM:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		COMMAND_QUEUE cmd;
		cmd.commandID = SPLASH_ATTACK_IN;
		cmd.executionTime = timeGetTime() + 3000;
		cmd.par1 = SKID;
		cmd.sender = m_characterInfo.accountID;
		cmd.par2 = (int)msg->data1;
		cmd.par5 = (int)msg->data5;
		InsertCommand(&cmd);
		result = 1;
		break;
	}
	case SKID_SN_WINDWALK:
	{
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_WINDWALK, (int)msg->data3, (int)msg->data2, 0, 0, 1);  // EFST_WINDWALK
		OnChangeStatusAmount(SKID_SN_WINDWALK, VAR_BASICAVOIDANCE, (int)msg->data3, (int)msg->data1);
		__int64 info[3];  // CM_CHANGE_STATUSPARM's block: status id, amount, time
		info[0] = 0xa5;
		info[1] = msg->data1;
		info[2] = msg->data3;
		__int64 ext[4];  // CM_EXT_SETEFFECTIVE's block
		ext[0] = msg->data2;
		ext[1] = 0;
		ext[2] = 0;
		ext[3] = 1;
		for (std::list<unsigned long>::iterator it = m_groupMember.begin(); it != m_groupMember.end(); ++it)
		{
			CCharacter* member = g_characterMgr.FindCharacter(*it, 0);
			if (member == NULL || member == this)
				continue;
			if (member->GetEffective(EFST_BASILICA, 0) != 0)
				return;
			if (IsMyArea(member, 18))
			{
				g_characterMgr.SendMsg(NULL, member, CM_CHANGE_STATUSPARM, SKID_SN_WINDWALK, (int)info, 0 , MSGpar::CVar());
				g_characterMgr.SendMsg(NULL, member, CM_EXT_SETEFFECTIVE, 0x74, (int)msg->data3, (int)ext , MSGpar::CVar());
				NotifyUseSkill(SKID_SN_WINDWALK, *it, *it, msgLevel, true);
			}
		}
		result = 1;
		break;
	}
	case SKID_WS_MELTDOWN:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_MELTDOWN, (int)msg->data3, (int)msg->data1, (int)msg->data2, 0, 0);  // EFST_MELTDOWN
		result = 1;
		break;
	case SKID_ST_CHASEWALK:
	{
		if (m_characterPInfo.effectState & EFFECTSTATE_HIDING)
		{
#pragma pack(push, 1)
			struct PACKET_CHANGE_DIRECTION { short PacketType; unsigned long AID; short headDir; unsigned char dir; };
#pragma pack(pop)
			char buf[sizeof(PACKET_CHANGE_DIRECTION)] = { 0 };
			PACKET_CHANGE_DIRECTION* packet = (PACKET_CHANGE_DIRECTION*)buf;
			packet->PacketType = HEADER_ZC_CHANGE_DIRECTION;
			packet->AID = GetAccountID();
			packet->headDir = m_characterInfo.headDir;
			packet->dir = (unsigned char)m_pathInfo.m_moveInfo.dir;
			Send(sizeof(buf), buf);
			ResetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
			result = 1;
			break;
		}
		int factor = 1;
		if (IsSiegeMode() || IsBattleFieldMode())
			factor = 5;
		UpdateParameterValue(VAR_SP, -(factor * msgSP));
		SetEffectState((EFFECTSTATE_HIDING | EFFECTSTATE_FOOTPRINT));
		if (GetEffective(EFST_SOULLINK, 0) == 0x11)  // the rogue spirit
			SetEffective(EFST_CHASEWALK, 9999, (int)msg->data1 + 40, (int)msg->data2 * factor, (int)msg->data3, 1);
		else
			SetEffective(EFST_CHASEWALK, 9999, (int)msg->data1, (int)msg->data2 * factor, (int)msg->data3, 1);
		m_characterTimeInfo.SPLastHealTime = timeGetTime();
		result = 1;
		break;
	}
	case SKID_ST_REJECTSWORD:
		UpdateParameterValue(VAR_SP, -msgSP);
		SetEffective(EFST_SWORDREJECT, 9999, (int)msg->data1, (int)msg->data2, 0, 1);
		result = 1;
		break;
	case SKID_WS_WEAPONREFINE:
		UpdateParameterValue(VAR_SP, -msgSP);
		result = m_pcitemInventoryMgr.OnNotifyWeaponItemList();
		if (result == 1)
			SetEffective(EFST_WS_WEAPONREFINE_OPERATOR, 0x270f, 1, 0, 0, 0);  // the state shuts the item window
		break;
	case SKID_WS_OVERTHRUSTMAX:
		if (m_characterInfo.money < msg->data3)
			break;
		UpdateParameterValue(VAR_MONEY, -msg->data3);
		SetEffective(EFST_OVERTHRUSTMAX, (int)msg->data2, (int)msg->data1, 0, 0, 1);  // EFST_OVERTHRUSTMAX
		UpdateParameterValue(VAR_SP, -msgSP);
		result = 1;
		break;
	default:
		if (GetCharSkill()->OperSkillToChar(this, this, SKID, msg) == -1)
			result = 1;
		break;
	}
	if (result != 0)
	{
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, msgLevel, true);
		BeginSkillPostDelay((unsigned short)SKID, msgLevel);
		m_pcBattle.CheckSkillSpecialOption(SKID, this, 0, 0);
	}
	else
		SkillUseAck(SKID, 0, false, USESKILL_FAIL);
}

