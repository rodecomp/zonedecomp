// PC3rd1_RuneKnight.obj: the Rune Knight's Enchant Blade, Hundred Spear, Dragon Breath, Millennium Shield, Crush
// Strike, Refresh and Stone Hard Skin (base build PDB). OnThirdJobSkillOperateToCharacter calls them.
// The file name is part of the name of the anonymous-namespace classes (a hash of it).
#include "AegisChanges.h"
#include "GameNames.h"
#include "PC.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "PCItemInventoryMgr.h"
#include "IVItItem.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "SKILLATTACK_MSG.h"
#include "ZoneProcessStuff.h"
#include "EStateTypeInfo.h"
#include "ZoneEnums.h"
#include "Skills/SK_RK_ENCHANTBLADE.h"
#include "Skills/SK_RK_HUNDREDSPEAR.h"
#include "Skills/SK_RK_DRAGONBREATH.h"
#include "Skills/SK_RK_DRAGONTRAINING.h"
#include "Skills/SK_RK_STONEHARDSKIN.h"

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

#include "MapRes.h"
#include "CharacterMgr.h"
#include "Skill.h"
#include "ActorFormula_CommonSupport.h"
#include "PCFormula_PhysicsSupport.h"
namespace SkillStuff
{
struct Operation_BT
{
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
const std::vector<CCharacter*> GetNeighborCharacterList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
}
#include "SkillOperationAsb7.h"

namespace
{
// 0x451f6d: the actors and the ice walls that the player may attack
struct RK_DRAGONBREATHoperation : public SkillStuff::OperationCharacter_BT
{
	CPC* m_cpPC;
	mutable std::vector<CCharacter*> m_List;

	explicit RK_DRAGONBREATHoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	virtual void operator()(CCharacter* in_cpCharacter) const
	{
		if (in_cpCharacter == m_cpPC || in_cpCharacter->IsTarget(m_cpPC, 0) == 0)
			return;
		if (in_cpCharacter->GetType() == SKILL_TYPE)
		{
			if (static_cast<CSkill*>(in_cpCharacter)->GetSKID() != SKID_WZ_ICEWALL)
				return;
		}
		else if (!in_cpCharacter->IsActor())
			return;
		m_List.push_back(in_cpCharacter);
	}

	// 0x4bf884: the target's MDEF counts after its DEF
	// OFFSET: 0x004BF884
	// FUNCTION: fn_04654
	void final(int in_xPos, int in_yPos, int in_SKLevel, int in_Damage, int in_Property) const
	{
		for (std::vector<CCharacter*>::const_iterator it = m_List.begin(); it != m_List.end(); ++it)
		{
			CCharacter* target = *it;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_RK_DRAGONBREATH;
			msg.targetAID = target->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			msg.msgtype = 1;
			CPCFormula_PhysicsSupport formula(m_cpPC);
			msg.par1 = formula.GetPhysicsTargetSTDValue(target, in_Damage, in_Property, 1, PROPERTY_GROUND, SKID_RK_DRAGONBREATH, (short)in_SKLevel) + in_Damage;
			msg.par1 -= m_cpPC->GetModifiedTargetTotalDEF(target);
			const int percent = CActorFormula_CommonSupport(m_cpPC).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_RK_DRAGONBREATH);
			msg.par1 = (__int64)((double)(percent * msg.par1) / 100.0);
			if (static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, 100, 100, false) != 0)
				m_cpPC->SetHandicapState(BODY_BURNNING, target, 150, 0, 0, 0, 0);
		}
	}
};
}

// OFFSET: 0x004BF254
// FUNCTION: fn_04648
CActor::SKILL_RETURN CPC::RK_ENCHANTBLADE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RK_ENCHANTBLADE* cpSK_RK_ENCHANTBLADE = (SK_RK_ENCHANTBLADE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_ENCHANTBLADE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int bonus = (int)((double)this->GetIntValue() + (double)(m_characterInfo.clevel) / 150.0 * (double)((in_Data.skLevel + 5) * 20));
	in_cpTarget->SetEffective(EFST_ENCHANTBLADE, cpSK_RK_ENCHANTBLADE->GetLifeTM(in_Data.skLevel), in_Data.skLevel, bonus, 0, 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BF4D4
// FUNCTION: fn_04650
CActor::SKILL_RETURN CPC::RK_HUNDREDSPEAR(CCharacter* in_cpTarget, MSG_TYPE_SKILLDATA* in_pData, SKILLATTACK_MSG* in_pMsg)
{
	static SK_RK_HUNDREDSPEAR* cpRK_HUNDREDSPEAR = (SK_RK_HUNDREDSPEAR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_HUNDREDSPEAR);
	this->ReduceSPByUseSkill(in_pData->spCost);
	in_pMsg->m_HitCount = 5;
	in_pMsg->m_Flag = 1;
	CITP* weapon = GetITPEquipedWeapon();
	const int weight = weapon != NULL ? weapon->m_weight : 0;
	float f = (float)(m_characterInfo.clevel - 100) / 200.0f + 1.0f;
	const int base = in_pData->skLevel * 80 + 600;
	const int limit = max(0, 10000 - weight);
	const int bonus = m_pcSkill.GetSkillLevel(SKID_LK_SPIRALPIERCE, 0) * 50;
	int percent = (int)(f * (limit / 10 + base)) + bonus;
	if (this->SkillAttack(in_pMsg, percent, 100, false) == 1)
	{
		int knockLevel = (short)m_pcSkill.GetSkillLevel(SKID_KN_SPEARBOOMERANG, 1);
		if (knockLevel > 0)
		{
			STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)cpRK_HUNDREDSPEAR->GetInfo(0x2719);
			int chance = info->value.GetValue(in_pData->skLevel - 1);
			if (chance > GetServerRandom(0, 20000) % 100)
			{
				KnockBack(in_cpTarget, 6);
				COMMAND_QUEUE cq;
				cq.commandID = USE_AUTOSPELL_IN;
				cq.executionTime = this->GetAttackMotionTime() + timeGetTime();
				cq.sender = this->GetAccountID();
				cq.par1 = 59;
				cq.par2 = in_cpTarget->GetAccountID();
				cq.par3 = knockLevel;
				cq.par4 = 0;
				this->InsertCommand(&cq);
			}
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004BEF6F
// FUNCTION: fn_04647
CActor::SKILL_RETURN CPC::RK_DRAGONBREATH(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_RK_DRAGONBREATH* cpRK_DRAGONBREATH = (SK_RK_DRAGONBREATH*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DRAGONBREATH);
	static SK_RK_DRAGONTRAINING* cpRK_DRAGONTRAINING = (SK_RK_DRAGONTRAINING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DRAGONTRAINING);
	this->ReduceSPByUseSkill(in_pData->spCost);
	int percent = cpRK_DRAGONTRAINING->GetATKPercent(m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0));
	const int curHP = (int)m_HPAmount;
	int dmg = (int)((GetMaxSP() / 4 + curHP / 50) * (m_characterInfo.clevel * in_pData->skLevel / 150.0) * percent / 100.0);
	const STRUCT_SK_INTVALUE* const info = (STRUCT_SK_INTVALUE*)cpRK_DRAGONBREATH->GetInfo(0x2719);
	int range = info->value.GetValue(in_pData->skLevel - 1);
	NotifyGroundSkillUsing((unsigned short)in_pData->SKID, (short)in_pData->skLevel, (short)in_pData->xPos, (short)in_pData->yPos, timeGetTime());
	RK_DRAGONBREATHoperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(GetMapRes(), in_pData->xPos, in_pData->yPos, range), operation);
	operation.final(in_pData->xPos, in_pData->yPos, in_pData->skLevel, dmg, cpRK_DRAGONBREATH->GetProperty());
	// 0x4bef6f: the fire burns the catnip powder
	for (int x = -range; x <= range; ++x)
	{
		for (int y = -range; y <= range; ++y)
		{
			std::vector<CSkill*> skills;
			CCharacterMgr::GetObj()->GetSkillList(in_pData->xPos + x, in_pData->yPos + y, skills, NULL, m_mapRes);
			for (std::vector<CSkill*>::const_iterator it = skills.begin(); it != skills.end(); ++it)
			{
				CSkill* skill = *it;
				if (SKID_SU_CN_POWDERING == skill->GetSKID())
					CCharacterMgr::GetObj()->SendMsg(NULL, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			}
		}
	}
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BF6DE
// FUNCTION: fn_04651
CActor::SKILL_RETURN CPC::RK_MILLENNIUMSHIELD(int in_Time)
{
	m_pcSkill.ResetMillenniumShield();
	int r = GetServerRandom(0, 20000) % 100;
	int count;
	if (r < 50)
		count = 2;
	else
		count = r < 80 ? 3 : 4;
	m_pcSkill.AddMillenniumShield(count, in_Time);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BEE91
// FUNCTION: fn_04646
CActor::SKILL_RETURN CPC::RK_CRUSHSTRIKE(const MSG_TYPE_SKILLDATA& in_Data)
{
	IVItEquipItem* item = m_pcitemInventoryMgr.GetEquipedItem(LOCATION_RARM);
	if (item == NULL)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	CITP* itp = g_itpMgr.GetITP(item->GetID());
	if (itp == NULL)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_THIS_WEAPON);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	short attack = 0;
	itp->GetAttackValue(attack);
	int level = itp->GetItemLevel();
	int refine = item->GetRefiningLevel();
	int value = (refine + 6) * level * 100 + itp->m_weight / 10 + attack - 100;
	return (SKILL_RETURN)((this->SetEffective(EFST_CRUSHSTRIKE, 30000, value, 0, 0, 0) != 0) + 2);
}

// OFFSET: 0x004BF72B
// FUNCTION: fn_04652
CActor::SKILL_RETURN CPC::RK_REFRESH(const MSG_TYPE_SKILLDATA& in_Data)
{
	int v = 0;
	this->GetParameterValue(VAR_MAXHP, v);
	this->UpdateParameterValue(VAR_HP, (PARAMVALUE)((double)v * 0.25));
	this->SetEffective(EFST_REFRESH, 60000, 1, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004BF78D
// FUNCTION: fn_04653
CActor::SKILL_RETURN CPC::RK_STONEHARDSKIN(MSG_TYPE_SKILLDATA* in_pData)
{
	static SK_RK_STONEHARDSKIN* pRK_STONEHARDSKIN = (SK_RK_STONEHARDSKIN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_STONEHARDSKIN);
	this->UpdateParameterValue(VAR_HP, (int)m_HPAmount * -20 / 100);
	STRUCT_SK_INTVALUE* info = (STRUCT_SK_INTVALUE*)pRK_STONEHARDSKIN->GetInfo(0x2719);
	const int time = info->value.GetValue(in_pData->skLevel - 1);
	const int runeLevel = (short)m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0);
	this->SetEffective(EFST_STONEHARDSKIN, time, 1, m_characterInfo.joblevel * runeLevel / 4, 0, 1);
	return SKILL_RETURN_SUCCESS;
}
