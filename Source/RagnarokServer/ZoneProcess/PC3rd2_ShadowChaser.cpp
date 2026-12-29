// PC3rd2_ShadowChaser.obj: the Shadow Chaser skills of CPC (base build PDB). OnThirdJobSkillOperateToCharacter calls them.
// The skill-type-info pointers are function-local statics that write a global (defined in the skill type info stand-ins).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include <vector>
#include "PC.h"
#include "CITP.h"
#include "NPC.h"
#include "Skill.h"
#include "SkillID.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "MSG_TYPE.h"
#include "CInstantVar.h"
#include "PCSkill.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "PCStuff.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "EStateTypeInfo3rd2.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "SKILLATTACK_MSG.h"
#include "Skills/SK_SC_BLOODYLUST.h"
#include "Skills/SK_SC_BODYPAINT.h"
#include "Skills/SK_SC_CHAOSPANIC.h"
#include "Skills/SK_SC_DEADLYINFECT.h"
#include "Skills/SK_SC_DIMENSIONDOOR.h"
#include "Skills/SK_SC_ENERVATION.h"
#include "Skills/SK_SC_FATALMENACE.h"
#include "Skills/SK_SC_FEINTBOMB.h"
#include "Skills/SK_SC_GROOMY.h"
#include "Skills/SK_SC_IGNORANCE.h"
#include "Skills/SK_SC_INVISIBILITY.h"
#include "Skills/SK_SC_LAZINESS.h"
#include "Skills/SK_SC_MAELSTROM.h"
#include "Skills/SK_SC_MANHOLE.h"
#include "Skills/SK_SC_REPRODUCE.h"
#include "Skills/SK_SC_SHADOWFORM.h"
#include "Skills/SK_SC_TRIANGLESHOT.h"
#include "Skills/SK_SC_UNLUCKY.h"
#include "Skills/SK_SC_WEAKNESS.h"


namespace SkillStuff
{
class Operation_BT
{
public:
	virtual void operator()(CActor*) const = 0;
};
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

// OFFSET: 0x004CC91C
// FUNCTION: fn_04828
CActor::SKILL_RETURN CPC::SC_SHADOWFORM(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_SHADOWFORM* cpSC_SHADOWFORM = (SK_SC_SHADOWFORM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_SHADOWFORM);
	if (in_cpTarget->GetType() != PC_TYPE)
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_TOTARGET);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	if (in_cpTarget->GetEffective(EFST_ONAIR, 0) != 0)  // 0x4cc91c
		return SKILL_RETURN_FAIL_CONDITION;
	this->ReduceSPByUseSkill(in_Data.spCost);
	const ESTATE_SHADOWFORM::lcVal0 val0(in_Data.skLevel, cpSC_SHADOWFORM->GetReduceSPamount(in_Data.skLevel));
	this->SetEffective(EFST_SHADOWFORM, cpSC_SHADOWFORM->GetLifeTM(in_Data.skLevel), val0,
		in_cpTarget->GetAccountID(), cpSC_SHADOWFORM->GetRelayDMGCnt(in_Data.skLevel), 0);
	m_InstantVar(CInstantVar::USED_SKILL_LEVEL_SC_SHADOWFORM, in_Data.skLevel);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
// The debuff skills' shared success roll (the cut has it inline in each): the caster's chance against the target's resistance.
__forceinline bool ShadowChaserDebuffRoll(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	int a = 0, b = 0, c = 0;
	in_cpPC->GetParameterValue(VAR_DEX, a);
	in_cpPC->GetParameterValue(VAR_CLEVEL, b);
	in_cpPC->GetParameterValue(VAR_JOBLEVEL, c);
	int chance = GetServerRandom(a / 12, a / 4) + (in_Data.skLevel * 10 + c) + b / 10;
	int s14 = 0, sb = 0, s12 = 0, s18 = 0, s19 = 0;
	in_cpTarget->GetParameterValue(VAR_AGI, s14);
	in_cpTarget->GetParameterValue(VAR_LUK, s12);
	in_cpTarget->GetParameterValue(VAR_CLEVEL, sb);
	in_cpTarget->GetParameterValue(VAR_WEIGHT, s18);
	in_cpTarget->GetParameterValue(VAR_MAXWEIGHT, s19);
	int resist = GetServerRandom(s14 / 6, s14 / 3) + (s19 - s18) / 1000 + s12 / 10 + sb / 10;
	chance = max(a / 20 + in_Data.skLevel, chance - resist);
	return GetServerRandom(0, 20000) % 100 < chance;
}
}

// OFFSET: 0x004CBA4A
// FUNCTION: fn_04820
CActor::SKILL_RETURN CPC::SC_GROOMY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_GROOMY* cpSK_SC_GROOMY = (SK_SC_GROOMY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_GROOMY);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	if (ShadowChaserDebuffRoll(this, in_cpTarget, in_Data))
	{
		if (in_cpTarget->GetType() == PC_TYPE)
		{
			CPC* pc = (CPC*)in_cpTarget;
			int mask = pc->GetEffectState();
			if (mask & 0x20)
				pc->ResetEffectState(EFFECTSTATE_CHICKEN);
			else if (mask & 0x10)
				pc->ResetEffectState(EFFECTSTATE_BIRD);
			else if (DragonStuff::IsMount(mask, DragonStuff::KINDMASK_ALL))
				DragonStuff::Dismount(pc);
			else if (mask & 0x100000)
				pc->ResetEffectState(EFFECTSTATE_WUG);
			else if (mask & 0x200000)
			{
				pc->ResetEffectState(EFFECTSTATE_WUGRIDER);
				pc->ResetEffectState(EFFECTSTATE_WUG);
			}
			pc->m_pcBattle.RestHomun(1);
			pc->ConvertPetToPetEgg();
			pc->ResetEffective(EFST_ALL_RIDING, 0);
		}
		in_cpTarget->SetEffective(EFST_GROOMY, cpSK_SC_GROOMY->GetLifeTM(in_Data.skLevel), in_Data.skLevel, cpSK_SC_GROOMY->GetASPDDecPercent(in_Data.skLevel), cpSK_SC_GROOMY->GetHITDecPercent(in_Data.skLevel), 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CB18E
// FUNCTION: fn_04814
CActor::SKILL_RETURN CPC::SC_DEADLYINFECT(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_DEADLYINFECT* cpSK_SC_DEADLYINFECT = (SK_SC_DEADLYINFECT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_DEADLYINFECT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int level = in_Data.skLevel;
	this->SetEffective(EFST_DEADLYINFECT, cpSK_SC_DEADLYINFECT->GetLifeTM(level), level, 0, 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CC842
// FUNCTION: fn_04827
CActor::SKILL_RETURN CPC::SC_REPRODUCE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_REPRODUCE* cpSK_SC_REPRODUCE = (SK_SC_REPRODUCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_REPRODUCE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	if (this->GetEffective(EFST_REPRODUCE, 0) > 0)
		this->ResetEffective(EFST_REPRODUCE, 0);
	else
		this->SetEffective(EFST_REPRODUCE, 0x270f, in_Data.skLevel, cpSK_SC_REPRODUCE->GetLifeSupportSpCost(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CBFEA
// FUNCTION: fn_04822
CActor::SKILL_RETURN CPC::SC_INVISIBILITY(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_INVISIBILITY* cpSK_SC_INVISIBILITY = (SK_SC_INVISIBILITY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_INVISIBILITY);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->SetEffective(EFST_INVISIBILITY, 0x270f, in_Data.skLevel, cpSK_SC_INVISIBILITY->GetASPDdecApplyPercent(in_Data.skLevel), 0, 0);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CB236
// FUNCTION: fn_04815
CActor::SKILL_RETURN CPC::SC_DIMENSIONDOOR(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_DIMENSIONDOOR* cpSK_SC_DIMENSIONDOOR = (SK_SC_DIMENSIONDOOR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_DIMENSIONDOOR);
	if (!m_mapRes->IsEmptyPos(0, in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 1, false);
	this->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	if (!CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xcd, GetAccountID(), cpSK_SC_DIMENSIONDOOR->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_SC_DIMENSIONDOOR, 1, 0, 0, -1))
		return SKILL_RETURN_FAIL;
	m_InstantVar(CInstantVar::SC_DIMENSIONDOOR_CNT, (int)m_InstantVar(CInstantVar::SC_DIMENSIONDOOR_CNT) + 1);
	return SKILL_RETURN_SUCCESS;
}

// 0x4cb3d2: called on the skill's owner
// OFFSET: 0x004CB3D2
// FUNCTION: fn_04816
void CPC::SC_DIMENSIONDOOR_OnTouched(CCharacter* in_cpTarget)
{
	if (in_cpTarget->GetType() != PC_TYPE)
		return;
	CMapRes* mapRes = in_cpTarget->GetMapRes();
	if (mapRes == NULL)
		return;
	if (this != in_cpTarget && !IsMyPartyMember(in_cpTarget->GetAccountID()) && !IsMyGuildMember(in_cpTarget, 0))
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0xbb8, 0x8fc, 0, MSGpar::CVar());
		return;
	}
	int x = 0, y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	if (GetMapRes()->GetRandomPosExceptWarp(x, y))
	{
		COMMAND_QUEUE cq;
		cq.commandID = TELEPORT_IN;
		cq.executionTime = static_cast<CPC*>(in_cpTarget)->GetAttackMotionTime() + timeGetTime() + 0x1f4;
		cq.sender = in_cpTarget->GetAccountID();
		cq.par1 = (unsigned long)mapRes->m_mapName;
		cq.par2 = x;
		cq.par3 = y;
		cq.par4 = 0;
		in_cpTarget->InsertCommand(&cq);
	}
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 0xbb8, 0x8fc, 0, MSGpar::CVar());
}

// OFFSET: 0x004CC58C
// FUNCTION: fn_04825
CActor::SKILL_RETURN CPC::SC_MANHOLE(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_MANHOLE* cpSK_SC_MANHOLE = (SK_SC_MANHOLE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_MANHOLE);
	if (CCharacterMgr::GetObj()->IsSkillInRadius(GetMapRes(), 0x8fb, in_Data.xPos, in_Data.yPos,
			cpSK_SC_MANHOLE->GetGNDRange(in_Data.skLevel)))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_DUPLICATE_RANGEIN);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	if (!m_mapRes->IsEmptyPos(0, in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck((unsigned short)in_Data.SKID, 0, false, USESKILL_FAIL_POS);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 1, false);
	if (!CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes, 0xcc, GetAccountID(),
		cpSK_SC_MANHOLE->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_SC_MANHOLE, 1, 0, 0, -1))
		return SKILL_RETURN_FAIL;
	m_InstantVar(CInstantVar::SC_MANHOLE_CNT, (int)m_InstantVar(CInstantVar::SC_MANHOLE_CNT) + 1);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CC752
// FUNCTION: fn_04826
void CPC::SC_MANHOLE_OnTouched(CCharacter* in_cpOther, int in_Level, unsigned long in_AID, int in_P1, int in_P2)
{
	if (IsAgitTrigerNPC(in_cpOther))
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x7530, 0x8fb, 0, MSGpar::CVar());
		return;
	}
	int v = 0;
	in_cpOther->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x7530, 0x8fb, 0, MSGpar::CVar());
		return;
	}
	if (in_cpOther->GetType() == PC_TYPE && static_cast<CPC*>(in_cpOther)->IsInvincibleTime() == true)
		return;
	if (in_cpOther->SetEffective(EFST_MANHOLE, SK_SC_MANHOLE::GetEFSTLifeTime(in_Level), in_Level, 0, 0, 0))
	{
		CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_MOVE_STOP, in_P1, in_P2, 3, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, in_AID, CM_INSTANTVAR_SET, 0xa, 1, 0, MSGpar::CVar());
		// 0x4cc822: the hole frees in_cpOther player when it goes (CSkill)
		CSkill* hole = static_cast<CSkill*>(CCharacterMgr::GetObj()->FindCharacter(in_AID, SKILL_TYPE));
		if (hole != NULL)
			hole->m_targetAID = in_cpOther->GetAccountID();
	}
}

// OFFSET: 0x004CC320
// FUNCTION: fn_04824
CActor::SKILL_RETURN CPC::SC_MAELSTROM(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_MAELSTROM* cpSK_SC_MAELSTROM = (SK_SC_MAELSTROM*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_MAELSTROM);
	std::vector<CNPC*> warps = CCharacterMgr::GetObj()->GetWarpNpcList(m_mapRes);
	for (std::vector<CNPC*>::iterator it = warps.begin(); it != warps.end(); ++it)
	{
		CNPC* npc = *it;
		if (abs(in_Data.xPos - npc->m_pathInfo.m_moveInfo.xPos) <= cpSK_SC_MAELSTROM->GetGNDRange(1)
			&& abs(in_Data.yPos - npc->m_pathInfo.m_moveInfo.yPos) <= cpSK_SC_MAELSTROM->GetGNDRange(1))
		{
			this->SkillUseAck(in_Data.SKID, 0, false, USESKILL_FAIL_POS);
			return SKILL_RETURN_FAIL_CONDITION;
		}
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 2, false);
	NotifyGroundSkillUsing(in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes,
		0xcf, this->GetAccountID(), cpSK_SC_MAELSTROM->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_SC_MAELSTROM, 1, 0, 0, -1);
	if (!skill)
		return SKILL_RETURN_FAIL;
	const unsigned long oldAID = m_InstantVar(CInstantVar::SC_MAELSTROM_SKILL_AID);
	if (oldAID != 0)
	{
		CSkill* oldSkill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(oldAID, 3);
		if (oldSkill != NULL && this->GetAccountID() == oldSkill->GetCreatorAID() && oldSkill->GetSKID() == 0x8fe)
			oldSkill->SetExpireTime(0);
	}
	m_InstantVar(CInstantVar::SC_MAELSTROM_SKILL_AID, (int)skill->GetAccountID());
	return SKILL_RETURN_SUCCESS;
}

namespace
{
class SC_BODYPAINToperation : public SkillStuff::Operation_BT
{
public:
	// OFFSET: 0x004BC08D
	// FUNCTION: fn_04605
	virtual void operator()(CActor* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		if (in_cpActor == m_cpPC)
			return;
		const_cast<std::vector<CActor*>&>(m_list).push_back(in_cpActor);
	}
	SC_BODYPAINToperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	__forceinline void final(int in_BlindPercent, int in_AspdTime, int in_AspdPercent, int in_AspdValue) const
	{
		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* target = *it;
			m_cpPC->SetHandicapState(HEALTH_BLIND, target, in_BlindPercent * 10, 0, 0, 1, 0);
			if (GetServerRandom(0, 20000) % 100 < in_AspdPercent)
				target->SetEffective(EFST_BODYPAINT, in_AspdTime, in_AspdValue, 0, 0, 0);
		}
	}
	CPC* m_cpPC;
	std::vector<CActor*> m_list;
};
}

// OFFSET: 0x004CAC59
// FUNCTION: fn_04811
CActor::SKILL_RETURN CPC::SC_BODYPAINT(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_BODYPAINT* cpSK_SC_BODYPAINT = (SK_SC_BODYPAINT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_BODYPAINT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	int radius = cpSK_SC_BODYPAINT->GetDetectRadiusRange(in_Data.skLevel);
	this->DetectHidingCharacter(radius, 0, 0, 0, 0);
	SC_BODYPAINToperation operation(this);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, radius), operation);
	operation.final(cpSK_SC_BODYPAINT->GetBLINDApplyPercent(in_Data.skLevel), cpSK_SC_BODYPAINT->GetASPDdecLifeTM(in_Data.skLevel), cpSK_SC_BODYPAINT->GetASPDdecApplyPercent(in_Data.skLevel), in_Data.skLevel * 5);
	return SKILL_RETURN_SUCCESS;
}

namespace
{
class SC_FATALMENACEoperation : public SkillStuff::Operation_BT
{
public:
	virtual void operator()(CActor* in_cpActor) const
	{
		if (!in_cpActor->IsTarget(m_cpPC, 0))
			return;
		if (in_cpActor == m_cpPC)
			return;
		const_cast<std::vector<CActor*>&>(m_list).push_back(in_cpActor);
	}
	SC_FATALMENACEoperation(CPC* in_cpPC) : m_cpPC(in_cpPC) {}
	void final(int in_SKLevel, int in_Percent, int in_Percent2) const  // 0x4cd1d7: two hits with a dagger, nobody is moved
	{
		if (m_list.empty())
			return;
		int hitCount = 1;
		CITP* const weapon = m_cpPC->GetITPEquipedWeapon();
		if (weapon != NULL && hitCount == weapon->GetClass())
			hitCount = 2;

		for (std::vector<CActor*>::const_iterator it = m_list.begin(); it != m_list.end(); ++it)
		{
			CActor* const cpActor = *it;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_SC_FATALMENACE;
			msg.targetAID = cpActor->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = (short)hitCount;
			msg.m_Cell1 = (short)m_cpPC->GetParameterValue64(VAR_CURXPOS);
			msg.m_Cell2 = (short)m_cpPC->GetParameterValue64(VAR_CURYPOS);
			msg.m_Flag = 0;

			static_cast<CActor*>(m_cpPC)->SkillAttack(&msg, in_Percent, in_Percent2, false);
		}
	}
	CPC* m_cpPC;
	std::vector<CActor*> m_list;
};
}

// OFFSET: 0x004CB74D
// FUNCTION: fn_04818
CActor::SKILL_RETURN CPC::SC_FATALMENACE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_Msg)
{
	static SK_SC_FATALMENACE* cpSK_SC_FATALMENACE = (SK_SC_FATALMENACE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_FATALMENACE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	SC_FATALMENACEoperation operation(this);
	int x = 0;
	int y = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, y);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(m_mapRes, x, y, cpSK_SC_FATALMENACE->GetSplashRange2(in_Data.skLevel)), operation);
	const int clevel = m_characterInfo.clevel;
	int percent = (int)((m_characterInfo.clevel * (in_Data.skLevel + 1) * 100) / 100.0);
	operation.final(in_Data.skLevel, percent,
		100 - cpSK_SC_FATALMENACE->GetHitPercent2(in_Data.skLevel) + cpSK_SC_FATALMENACE->GetPlusHitPercent(in_Data.skLevel));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CB4F3
// FUNCTION: fn_04817
CActor::SKILL_RETURN CPC::SC_ENERVATION(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_ENERVATION* cpSK_SC_ENERVATION = (SK_SC_ENERVATION*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_ENERVATION);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	if (ShadowChaserDebuffRoll(this, in_cpTarget, in_Data))
	{
	if (in_cpTarget->GetType() == PC_TYPE && static_cast<CPC*>(in_cpTarget)->m_pcSkill.GetNumOfSpirits() > 0)
			((CPC*)in_cpTarget)->m_pcSkill.ResetSpirits();
		in_cpTarget->SetEffective(EFST_ENERVATION, cpSK_SC_ENERVATION->GetLifeTM(in_Data.skLevel), in_Data.skLevel, cpSK_SC_ENERVATION->GetAtkDecPercent(in_Data.skLevel), 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CBD2B
// FUNCTION: fn_04821
CActor::SKILL_RETURN CPC::SC_IGNORANCE(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_IGNORANCE* cpSK_SC_IGNORANCE = (SK_SC_IGNORANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_IGNORANCE);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_IGNORANCE, 0) != 0)
		return SKILL_RETURN_FAIL;
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	if (ShadowChaserDebuffRoll(this, in_cpTarget, in_Data))
	{
		if (in_cpTarget->GetType() == NPC_MOB_TYPE)
		{
			int sp = 0;
			in_cpTarget->GetParameterValue(VAR_CLEVEL, sp);
			this->UpdateParameterValue(VAR_SP, sp);
		}
		else if (in_cpTarget->GetType() == PC_TYPE)
		{
			in_cpTarget->UpdateParameterValue(VAR_SP, -cpSK_SC_IGNORANCE->GetTargetReduceSPValue(in_Data.skLevel));
			this->UpdateParameterValue(VAR_SP, cpSK_SC_IGNORANCE->GetSpellerRecoverySPValue(in_Data.skLevel));
		}
		int level = in_Data.skLevel;
		in_cpTarget->SetEffective(EFST_IGNORANCE, cpSK_SC_IGNORANCE->GetLifeTM(level), level, 0, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CC099
// FUNCTION: fn_04823
CActor::SKILL_RETURN CPC::SC_LAZINESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_LAZINESS* cpSK_SC_LAZINESS = (SK_SC_LAZINESS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_LAZINESS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_LAZINESS, 0) != 0)
		return SKILL_RETURN_FAIL;
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	int myDEX = 0, myLevel = 0, myJobLevel = 0;
	this->GetParameterValue(VAR_DEX, myDEX);
	this->GetParameterValue(VAR_CLEVEL, myLevel);
	this->GetParameterValue(VAR_JOBLEVEL, myJobLevel);
	int chance = GetServerRandom(myDEX / 12, myDEX / 4) + (in_Data.skLevel * 10 + myJobLevel) + myLevel / 10;
	int targetAGI = 0, targetLevel = 0, targetLUK = 0, targetWeight = 0, targetMaxWeight = 0;
	in_cpTarget->GetParameterValue(VAR_AGI, targetAGI);
	in_cpTarget->GetParameterValue(VAR_LUK, targetLUK);
	in_cpTarget->GetParameterValue(VAR_CLEVEL, targetLevel);
	in_cpTarget->GetParameterValue(VAR_WEIGHT, targetWeight);
	in_cpTarget->GetParameterValue(VAR_MAXWEIGHT, targetMaxWeight);
	int resist = GetServerRandom(targetAGI / 6, targetAGI / 3) + (targetMaxWeight - targetWeight) / 1000 + targetLUK / 10 + targetLevel / 10;
	chance = max(myDEX / 20 + in_Data.skLevel, chance - resist);
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		int rs = cpSK_SC_LAZINESS->GetPlusReduceSPAmout(in_Data.skLevel);
		int av = cpSK_SC_LAZINESS->GetAvoidanceDecPercent(in_Data.skLevel);
		int pd = cpSK_SC_LAZINESS->GetIncPredelayPercent(in_Data.skLevel);
		union
		{
			struct
			{
				char incPredelayPercent;
				char avoidDecPercent;
				char plusReduceSP;
			};
			int value;  // 0x4cc29c: the highest byte is never set there either; nobody reads it
		} packed;
		packed.incPredelayPercent = (char)pd;
		packed.avoidDecPercent = (char)av;
		packed.plusReduceSP = (char)rs;
		in_cpTarget->SetEffective(EFST_LAZINESS, cpSK_SC_LAZINESS->GetLifeTM(in_Data.skLevel), in_Data.skLevel, packed.value, 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CCC6C
// FUNCTION: fn_04830
CActor::SKILL_RETURN CPC::SC_UNLUCKY(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_UNLUCKY* cpSK_SC_UNLUCKY = (SK_SC_UNLUCKY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_UNLUCKY);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_UNLUCKY, 0) != 0)
		return SKILL_RETURN_FAIL;
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	int a = 0, b = 0, c = 0;
	GetParameterValue(VAR_DEX, a);
	GetParameterValue(VAR_CLEVEL, b);
	GetParameterValue(VAR_JOBLEVEL, c);
	int chance = GetServerRandom(a / 12, a / 4) + (in_Data.skLevel * 10 + c) + b / 10;
	int s14 = 0, sb = 0, s12 = 0, s18 = 0, s19 = 0;
	in_cpTarget->GetParameterValue(VAR_AGI, s14);
	in_cpTarget->GetParameterValue(VAR_LUK, s12);
	in_cpTarget->GetParameterValue(VAR_CLEVEL, sb);
	in_cpTarget->GetParameterValue(VAR_WEIGHT, s18);
	in_cpTarget->GetParameterValue(VAR_MAXWEIGHT, s19);
	int resist = GetServerRandom(s14 / 6, s14 / 3) + (s19 - s18) / 1000 + s12 / 10 + sb / 10;
	chance = max(a / 20 + in_Data.skLevel, chance - resist);
	if (GetServerRandom(0, 20000) % 100 < chance)
	{
		int zeny = cpSK_SC_UNLUCKY->GetDecZenyAmount(in_Data.skLevel);
		int avoid = cpSK_SC_UNLUCKY->GetPlusAvoidSucessValueDecPercent(in_Data.skLevel);
		int crit = cpSK_SC_UNLUCKY->GetCriticalDecPercent(in_Data.skLevel);
		union
		{
			struct
			{
				char critDecPercent;
				char avoidDecPercent;
				short decZeny;
			};
			int value;
		} packed;
		packed.critDecPercent = (char)crit;
		packed.avoidDecPercent = (char)avoid;
		packed.decZeny = (short)zeny;
		in_cpTarget->SetEffective(EFST_UNLUCKY, cpSK_SC_UNLUCKY->GetLifeTM(in_Data.skLevel), in_Data.skLevel, packed.value, 0, 0);
		if (in_Data.skLevel == 1)
			SetHandicapState(HEALTH_POISON, in_cpTarget, 0x3e8, 0, 0, 0, 0);
		else if (in_Data.skLevel == 2)
		{
			if (GetServerRandom(0, 20000) % 2 != 0)
				SetHandicapState(HEALTH_POISON, in_cpTarget, 0x3e8, 0, 0, 0, 0);
			else
				SetHandicapState(HEALTH_BLIND, in_cpTarget, 0x3e8, 0, 0, 0, 0);
		}
		else if (in_Data.skLevel == 3)
		{
			int r = GetServerRandom(0, 20000) % 3;
			if (r == 0)
				SetHandicapState(HEALTH_POISON, in_cpTarget, 0x3e8, 0, 0, 0, 0);
			else if (r == 1)
				SetHandicapState(HEALTH_BLIND, in_cpTarget, 0x3e8, 0, 0, 0, 0);
			else
				SetHandicapState(HEALTH_SILENCE, in_cpTarget, 0x3e8, 0, 0, 0, 0);
		}
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CCF85
// FUNCTION: fn_04831
CActor::SKILL_RETURN CPC::SC_WEAKNESS(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_WEAKNESS* cpSK_SC_WEAKNESS = (SK_SC_WEAKNESS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_WEAKNESS);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17e8, 1, false);
	if (in_cpTarget->GetEffective(EFST_WEAKNESS, 0) != 0)
		return SKILL_RETURN_FAIL;
	if (in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return SKILL_RETURN_FAIL;
	int v = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, v);
	if (v == 1)
		return SKILL_RETURN_FAIL;
	if (ShadowChaserDebuffRoll(this, in_cpTarget, in_Data))
	{
		in_cpTarget->SetEffective(EFST_WEAKNESS, cpSK_SC_WEAKNESS->GetLifeTM(in_Data.skLevel), in_Data.skLevel, cpSK_SC_WEAKNESS->GetMAXHPdecPercent(in_Data.skLevel), 0, 0);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// OFFSET: 0x004CAE15
// FUNCTION: fn_04812
CActor::SKILL_RETURN CPC::SC_CHAOSPANIC(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_CHAOSPANIC* cpSK_SC_CHAOSPANIC = (SK_SC_CHAOSPANIC*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_CHAOSPANIC);
	if (!m_mapRes->IsEmptyPos(0, in_Data.xPos, in_Data.yPos))
	{
		this->SkillUseAck(in_Data.SKID, 0, false, USESKILL_FAIL_POS);
		return SKILL_RETURN_FAIL_CONDITION;
	}
	std::vector<CNPC*> warps = CCharacterMgr::GetObj()->GetWarpNpcList(m_mapRes);
	for (std::vector<CNPC*>::iterator it = warps.begin(); it != warps.end(); ++it)
	{
		CNPC* npc = *it;
		if (abs(in_Data.xPos - npc->m_pathInfo.m_moveInfo.xPos) <= cpSK_SC_CHAOSPANIC->GetGNDRange(1)
			&& abs(in_Data.yPos - npc->m_pathInfo.m_moveInfo.yPos) <= cpSK_SC_CHAOSPANIC->GetGNDRange(1))
		{
			this->SkillUseAck(in_Data.SKID, 0, false, USESKILL_FAIL_POS);
			return SKILL_RETURN_FAIL_CONDITION;
		}
	}
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 2, false);
	const int successPercent = cpSK_SC_CHAOSPANIC->GetSuccessPercent(in_Data.skLevel);
	if (GetServerRandom(0, 20000) % 100 < successPercent)
	{
		NotifyGroundSkillUsing(in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
		CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos, m_mapRes,
			0xce, this->GetAccountID(), cpSK_SC_CHAOSPANIC->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_SC_CHAOSPANIC, 1, 0, 0, -1);
		if (!skill)
			return SKILL_RETURN_FAIL;
		if ((int)m_InstantVar(CInstantVar::SC_CHAOSPANIC_CNT) > 0)
		{
			const unsigned long oldSkillAID = m_InstantVar((CInstantVar::enumVAR)0x51);
			CCharacterMgr::GetObj()->SendMsg(this, oldSkillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		}
		m_InstantVar((CInstantVar::enumVAR)0x51, (int)skill->GetAccountID());
		// the base counts from the new skill's id (var 0x51), not from the old count
		m_InstantVar(CInstantVar::SC_CHAOSPANIC_CNT, (int)m_InstantVar((CInstantVar::enumVAR)0x51) + 1);
		return SKILL_RETURN_SUCCESS;
	}
	return SKILL_RETURN_FAIL;
}

// ASB6 0x4855cc (name ours)
// OFFSET: 0x004CB0CA
// FUNCTION: fn_04813
void CPC::SC_CHAOSPANIC_OnTouched(CCharacter* in_cpTarget, int in_SKLevel)
{
	static CSkillTypeInfo* cpSK_SC_CHAOSPANIC = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_CHAOSPANIC);
	// the state can be resisted now
	if (in_cpTarget->IsActor() && !(static_cast<CActor*>(in_cpTarget)->GetHealthState() & HEALTHSTATE_CONFUSION))
		SetHandicapState(HEALTH_CONFUSION, in_cpTarget, 1000, 0, in_SKLevel * 4000, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETINVINCIBLE, 3000, SKID_SC_CHAOSPANIC, 0, MSGpar::CVar());
}

// OFFSET: 0x004CCA5B
// FUNCTION: fn_04829
CActor::SKILL_RETURN CPC::SC_TRIANGLESHOT(CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data, SKILLATTACK_MSG& in_msg)
{
	static SK_SC_TRIANGLESHOT* cpSK_SC_TRIANGLESHOT = (SK_SC_TRIANGLESHOT*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_TRIANGLESHOT);
	this->ReduceSPByUseSkill(in_Data.spCost);
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SC_TRIANGLESHOT;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_HitCount = 3;
	msg.m_Cell1 = (short)x;
	msg.actionType = ACTION_SKILL;
	msg.m_Flag = 1;
	msg.m_Cell2 = (short)y;
	const int cLevel = m_characterInfo.clevel;
	int percent = (int)((GetAgiValue() * 0.5 * (in_Data.skLevel - 1) + 300.0) * (cLevel / 120.0));
	// the arrows are used up last, after the push
	if (!static_cast<CActor*>(this)->SkillAttack(&msg, percent, 100, 0))
	{
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(3));
		return SKILL_RETURN_SUCCESS;
	}
	int knockBackPercent = cpSK_SC_TRIANGLESHOT->GetKnockBackPercent(in_Data.skLevel);
	if (GetServerRandom(0, 20000) % 100 >= knockBackPercent)
	{
		m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(3));
		return SKILL_RETURN_SUCCESS;
	}
	PosInfo from;
	from.x = x;
	from.y = y;
	from.isCheckPos = 0;
	PosInfo to;
	PosInfo out;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, to.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, to.y);
	this->GetPushedPosition(from, to, cpSK_SC_TRIANGLESHOT->GetKnockBackDistance(in_Data.skLevel), out);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_KNOCKBACK, out.x, out.y, 1, MSGpar::CVar());
	m_pcBattle.CheckConsumedArrow(ConsumeEquipedArrow(3));
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CB8BF
// FUNCTION: fn_04819
CActor::SKILL_RETURN CPC::SC_FEINTBOMB(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_FEINTBOMB* cpSK_SC_FEINTBOMB = (SK_SC_FEINTBOMB*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_FEINTBOMB);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 1, false);
	int x = 0, y = 0;
	this->GetParameterValue(VAR_CURXPOS, x);
	this->GetParameterValue(VAR_CURYPOS, y);
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), x, y, m_mapRes,
		0xd1, this->GetAccountID(), timeGetTime() + 0xbb8, (unsigned short)in_Data.skLevel, 0x900, 1, 0, 0, -1);
	if (!skill)
		return SKILL_RETURN_FAIL;
	PosInfo out;
	this->GetPushedPosition2(x, y, (signed char)m_pathInfo.m_moveInfo.dir, in_Data.skLevel, out);  // 0x4cb9b1: as many cells as the level
	this->OnMoveStop(out.x, out.y, 3, false);
	if (!(this->GetEffectState() & (EFFECTSTATE_BURROW | EFFECTSTATE_HIDING | EFFECTSTATE_SPECIALHIDING)))
		this->SetEffectStateTimeInfo(0x5dc, 0x40);
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CAA47
// FUNCTION: fn_04809
CActor::SKILL_RETURN CPC::SC_BLOODYLUST(const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_SC_BLOODYLUST* cpSK_SC_BLOODYLUST = (SK_SC_BLOODYLUST*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_BLOODYLUST);
	this->ReduceSPByUseSkill(in_Data.spCost);
	this->ConsumeItemByUseSkill(0x17eb, 2, false);
	NotifyGroundSkillUsing(in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), in_Data.xPos, in_Data.yPos,
		m_mapRes, 0xd0, this->GetAccountID(), cpSK_SC_BLOODYLUST->GetLifeTime(in_Data.skLevel) + timeGetTime(), (short)in_Data.skLevel, SKID_SC_BLOODYLUST, 1, 0, 0, -1);
	if (!skill)
		return SKILL_RETURN_FAIL;
	unsigned long oldAID = m_InstantVar(CInstantVar::SC_BLOODYLUST_SKILL_AID);
	if (oldAID)
	{
		CCharacter* old = CCharacterMgr::GetObj()->FindCharacter(oldAID, 3);
		if (old)
		{
			CSkill* oldSkill = (CSkill*)old;
			if (this->GetAccountID() == oldSkill->GetCreatorAID() && oldSkill->GetSKID() == 0x8ff)
				oldSkill->SetExpireTime(0);
		}
	}
	m_InstantVar(CInstantVar::SC_BLOODYLUST_SKILL_AID, (int)skill->GetAccountID());
	return SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004CABFF
// FUNCTION: fn_04810
void CPC::SC_BLOODYLUST_OnTouched(CCharacter* in_cpOther, int in_Level)
{
	if (in_cpOther->IsActor())
		in_cpOther->SetEffective(EFST_BLOODYLUST, 0x270f, in_Level, 0, 0, 0);
	CCharacterMgr::GetObj()->SendMsg(this, in_cpOther, CM_SETINVINCIBLE, 0x3e8, 0x8ff, 0, MSGpar::CVar());
}
