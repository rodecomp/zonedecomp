// The operations of the skills the ASB6 build has and the base build has not: the second skill round of the third jobs
// (SKID 5001-5014) and Eclage's four state cures (3031-3034). Read from the ASB6 exe, 0x422fa2-0x424c99 and
// 0x43a5ed-0x43a835; the function names are ours. Included at the end of PCThirdJob.cpp.
#include <algorithm>
#include <memory>
#include <new>
#include "ActorScheduler.h"
#include "CInstantVar.h"
#include "MAPMOVE_MSG.h"
#include "MapRes.h"
#include "NPC.h"
#include "NPCElemental.h"
#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "PCFormula_PhysicsSupport.h"
#include "PCSkill.h"
#include "ZoneEnums.h"
#include "Skill.h"
#include "SkillOperationAsb7.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "Skills/SK_HT_ANKLESNARE.h"
#include "Skills/SK_RK_DRAGONTRAINING.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "ActorFormula_CommonSupport.h"
#include "CharacterMgr.h"


namespace SkillStuff
{
void PartyOperation(CPC* in_cpPC, int in_Range, Operation_BT& in_Op, bool in_IncludeSelf);
}  // namespace SkillStuff

// ASB6 0x422fa2
// OFFSET: 0x00453A40
// FUNCTION: fn_02614
CActor::SKILL_RETURN CPCFriendClass::WL_TELEKINESIS_INTENSE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_WL_TELEKINESIS_INTENSE* cpSK_WL_TELEKINESIS_INTENSE = static_cast<const SK_WL_TELEKINESIS_INTENSE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WL_TELEKINESIS_INTENSE));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_WL_TELEKINESIS_INTENSE, in_cpPC->m_characterInfo.accountID, in_cpPC->m_characterInfo.accountID,
		in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_TELEKINESIS_INTENSE, cpSK_WL_TELEKINESIS_INTENSE->GetLifeTM(in_Data.skLevel),
		cpSK_WL_TELEKINESIS_INTENSE->GetPlusMATKPercent(in_Data.skLevel),
		cpSK_WL_TELEKINESIS_INTENSE->GetReduceCastingPercent(in_Data.skLevel),
		cpSK_WL_TELEKINESIS_INTENSE->GetReduceSPCostPercent(in_Data.skLevel), 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x42303e
// OFFSET: 0x00452190
// FUNCTION: fn_02597
CActor::SKILL_RETURN CPCFriendClass::ALL_FULL_THROTTLE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_ALL_FULL_THROTTLE* cpSK_ALL_FULL_THROTTLE = static_cast<const SK_ALL_FULL_THROTTLE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_ALL_FULL_THROTTLE));
	in_cpPC->NotifyUseSkill(SKID_ALL_FULL_THROTTLE, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_FULL_THROTTLE, cpSK_ALL_FULL_THROTTLE->GetLifeTM(in_Data.skLevel),
		cpSK_ALL_FULL_THROTTLE->GetRecoverySPPercent(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}  // namespace

// ASB6 0x423107
// OFFSET: 0x00453B33
// FUNCTION: fn_02615
CActor::SKILL_RETURN CPCFriendClass::WM_FRIGG_SONG(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_WM_FRIGG_SONG* cpSK_WM_FRIGG_SONG = static_cast<const SK_WM_FRIGG_SONG*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WM_FRIGG_SONG));
	if (in_cpPC->GetMapRes() == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (!in_cpPC->ConsumeItemByUseSkill(6144, 1, false))
		return CActor::SKILL_RETURN_FAIL;
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	if (in_cpPC->IsItPossible(0) != 0)
	{
		WM_FRIGG_SONGoperation op(in_cpPC, cpSK_WM_FRIGG_SONG->GetPlusMaxHPPercent(in_Data.skLevel),
			cpSK_WM_FRIGG_SONG->GetRecoveryHPValue(in_Data.skLevel));
		SkillStuff::PartyOperation(in_cpPC, cpSK_WM_FRIGG_SONG->GetApplyRange(in_Data.skLevel), op, true);
	}
	else
	{
		WM_FRIGG_SONGoperation op(in_cpPC, cpSK_WM_FRIGG_SONG->GetPlusMaxHPPercent(in_Data.skLevel),
			cpSK_WM_FRIGG_SONG->GetRecoveryHPValue(in_Data.skLevel));
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
			in_cpPC->m_pathInfo.m_moveInfo.yPos, cpSK_WM_FRIGG_SONG->GetApplyRange(in_Data.skLevel)),
			op);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
// ASB6 0x4232a5, 0x423353: the combo's four blows, one after the other, then the player is free again
class CTask_FLASHCOMBO : public ActorScheduler::CTask
{
public:
	unsigned long m_TargetAID;
	int m_Step;

	explicit CTask_FLASHCOMBO(unsigned long in_TargetAID) : CTask(102, timeGetTime()), m_TargetAID(in_TargetAID), m_Step(1)
	{
		m_Time = timeGetTime();
	}
	virtual ~CTask_FLASHCOMBO() {}

	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() != PC_TYPE)
			return true;
		CPC* pc = (CPC*)in_cpActor;
		int delay = CPCFriendClass::FlashComboStep(pc, m_TargetAID, m_Step++);
		if (delay == 0)
		{
			pc->m_fvarb_MoveBlock.Reset(SKID_SR_FLASHCOMBO);
			pc->m_fvarb_SkillUseBlock.Reset(SKID_SR_FLASHCOMBO);
			pc->m_fvarb_ItemUseBlock.Reset(SKID_SR_FLASHCOMBO);
			pc->m_fvarb_MeleeAtkBlock.Reset(SKID_SR_FLASHCOMBO);
			return true;
		}
		m_Time += delay;
		return false;
	}
};
}  // namespace

#include "CBigMonster.h"
#include "SectionMgr.h"
// ASB7 0x452516: the target is gone, somebody else beside the player; name ours
// OFFSET: 0x00452516
// FUNCTION: fn_02601
static CCharacter* FindFlashComboTarget(CPC* in_cpPC)
{
	if (in_cpPC->GetMapRes() == NULL)
		return NULL;
	const int pcXPos = in_cpPC->m_pathInfo.m_moveInfo.xPos;
	const int pcYPos = in_cpPC->m_pathInfo.m_moveInfo.yPos;
	NEIGHBORHOOD_SECTION result = { NULL, NULL, NULL, NULL };
	in_cpPC->GetMapRes()->m_sectionMgr.GetNeighborhoodSections(pcXPos, pcYPos, 1, &result);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = result.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* target = *it;
			if (target == NULL)
				continue;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			if (abs(pcXPos - xPos) > InstanceCBigMonster()->GetRadius(target) + 1)
				continue;
			if (abs(pcYPos - yPos) > InstanceCBigMonster()->GetRadius(target) + 1)
				continue;
			if (target->IsTarget(in_cpPC, 0) != 0)
				return target;
		}
	}
	return NULL;
}

// ASB6 0x423353: the milliseconds until the next step, 0 ends the combo
// OFFSET: 0x004537A9
// FUNCTION: fn_02613
int CPCFriendClass::FlashComboStep(CPC* in_cpPC, unsigned long& in_TargetAID, int in_Step)
{
	switch (in_Step)
	{
	case 1:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target == NULL)
		{
			target = FindFlashComboTarget(in_cpPC);
			if (target == NULL)
			{
				in_TargetAID = 0;
				return 100;
			}
			in_TargetAID = target->GetAccountID();
		}
		SKILLATTACK_MSG msg;
		msg.srcAID = in_cpPC->GetAccountID();
		msg.targetAID = in_TargetAID;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.SKID = SKID_SR_DRAGONCOMBO;
		msg.m_SKLevel = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SR_DRAGONCOMBO, 0);
		msg.skLevel = msg.m_SKLevel;
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_SR_DRAGONCOMBO;
		data.skLevel = msg.skLevel;
		data.spCost = 0;
		in_cpPC->SR_DRAGONCOMBO(target, &data, &msg, true);
		return 400;
	}
	case 2:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target == NULL)
		{
			target = FindFlashComboTarget(in_cpPC);
			if (target == NULL)
			{
				in_TargetAID = 0;
				return 100;
			}
			in_TargetAID = target->GetAccountID();
		}
		SKILLATTACK_MSG msg;
		msg.srcAID = in_cpPC->GetAccountID();
		msg.targetAID = in_TargetAID;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.SKID = SKID_SR_FALLENEMPIRE;
		msg.m_SKLevel = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SR_FALLENEMPIRE, 0);
		msg.skLevel = msg.m_SKLevel;
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_SR_FALLENEMPIRE;
		data.skLevel = msg.skLevel;
		data.spCost = 0;
		in_cpPC->SR_FALLENEMPIRE(target, &data, &msg, true);
		return 400;
	}
	case 3:
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(in_TargetAID, 4);
		if (target == NULL)
		{
			target = FindFlashComboTarget(in_cpPC);
			if (target == NULL)
			{
				in_TargetAID = 0;
				return 100;
			}
			in_TargetAID = target->GetAccountID();
		}
		SKILLATTACK_MSG msg;
		msg.srcAID = in_cpPC->GetAccountID();
		msg.targetAID = in_TargetAID;
		msg.actionType = ACTION_SKILL;
		msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
		msg.SKID = SKID_SR_TIGERCANNON;
		msg.m_SKLevel = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SR_TIGERCANNON, 0);
		msg.skLevel = msg.m_SKLevel;
		MSG_TYPE_SKILLDATA data;
		data.SKID = SKID_SR_TIGERCANNON;
		data.skLevel = msg.skLevel;
		data.spCost = 0;
		in_cpPC->SR_TIGERCANNON(target, &data, &msg, true);
		return 1500;
	}
	case 4:
	{
		MSG_TYPE_SKILLDATA data;
		data.skLevel = in_cpPC->m_pcSkill.GetSkillLevel(SKID_SR_SKYNETBLOW, 0);
		data.SKID = SKID_SR_SKYNETBLOW;
		data.spCost = 0;
		in_cpPC->SR_SKYNETBLOW(&data);
		return 0;
	}
	}
	return 0;
}

// ASB6 0x4235b1
// OFFSET: 0x004535B5
// FUNCTION: fn_02612
CActor::SKILL_RETURN CPCFriendClass::SR_FLASHCOMBO(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_SR_FLASHCOMBO* cpSK_SR_FLASHCOMBO = static_cast<const SK_SR_FLASHCOMBO*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SR_FLASHCOMBO));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	const int needSpiritCount = cpSK_SR_FLASHCOMBO->GetNeedSpiritCount(in_Data.skLevel);
	in_cpPC->m_pcSkill.MinusSpirits((short)needSpiritCount);
	in_cpPC->ResetEffective(EFST_COMBOATTACK, 0);
	in_cpPC->ResetEffective(EFST_FLASHCOMBO, 0);
	in_cpPC->m_asb6Fvar400.Reset(SKID_SR_FLASHCOMBO);
	in_cpPC->DeleteSchedule(102);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_FLASHCOMBO, cpSK_SR_FLASHCOMBO->GetLifeTM(in_Data.skLevel), cpSK_SR_FLASHCOMBO->GetPlusATK(in_Data.skLevel), 0, 0, 0);
	in_cpPC->m_fvarb_MoveBlock.Set(SKID_SR_FLASHCOMBO);
	in_cpPC->m_fvarb_SkillUseBlock.Set(SKID_SR_FLASHCOMBO);
	in_cpPC->m_fvarb_ItemUseBlock.Set(SKID_SR_FLASHCOMBO);
	in_cpPC->m_fvarb_MeleeAtkBlock.Set(SKID_SR_FLASHCOMBO);
	in_cpPC->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_FLASHCOMBO(in_cpTarget->GetAccountID())));
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}  // namespace

// ASB6 0x423887
// OFFSET: 0x004523AB
// FUNCTION: fn_02600
CActor::SKILL_RETURN CPCFriendClass::GN_ILLUSIONDOPING(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GN_ILLUSIONDOPING* cpSK_GN_ILLUSIONDOPING = static_cast<const SK_GN_ILLUSIONDOPING*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_ILLUSIONDOPING));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeItemByUseSkill(970, 1, false);
	in_cpPC->NotifyUseSkill(SKID_GN_ILLUSIONDOPING, in_cpTarget->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	GN_ILLUSIONDOPINGoperation op(in_cpPC);
	int xPos = 0;
	int yPos = 0;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), xPos, yPos,
		cpSK_GN_ILLUSIONDOPING->GetSplashRange(in_Data.skLevel)), op);
	op.final(in_Data.skLevel, cpSK_GN_ILLUSIONDOPING->GetSuccessPercent(in_Data.skLevel));
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x423a07
// OFFSET: 0x00452C0A
// FUNCTION: fn_02606
CActor::SKILL_RETURN CPCFriendClass::RA_UNLIMIT(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_RA_UNLIMIT* cpSK_RA_UNLIMIT = static_cast<const SK_RA_UNLIMIT*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RA_UNLIMIT));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_RA_UNLIMIT, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_UNLIMIT, 60000, cpSK_RA_UNLIMIT->GetApplyPercent(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

inline int CPCFriendClass::IsPartyMember(CPC* in_cpPC, unsigned long in_AID)
{
	return in_cpPC->IsMyPartyMember(in_AID);
}

namespace
{
}  // namespace

// ASB6 0x423ba6
// OFFSET: 0x00452631
// FUNCTION: fn_02602
CActor::SKILL_RETURN CPCFriendClass::LG_KINGS_GRACE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_LG_KINGS_GRACE* cpSK_LG_KINGS_GRACE = static_cast<const SK_LG_KINGS_GRACE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_LG_KINGS_GRACE));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_LG_KINGS_GRACE, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	if (CCharacterMgr::GetObj()->CreateSkill3(0x102, in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos, in_cpPC->m_pathInfo.m_moveInfo.yPos,
		group, 0, in_cpPC->GetAccountID(), timeGetTime() + 5000, (short)in_Data.skLevel, SKID_LG_KINGS_GRACE, 1, 0, 0) == NULL)
		return CActor::SKILL_RETURN_FAIL;
	if (in_cpPC->IsSiegeMode() || in_cpPC->IsItPossible(11) || in_cpPC->IsItPossible(0) || in_cpPC->IsBattleFieldMode())
	{
		LG_KINGS_GRACEoperationInPVPMap op(in_cpPC, 5000, cpSK_LG_KINGS_GRACE->GetRecoveryHPPercent(in_Data.skLevel));
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
			in_cpPC->m_pathInfo.m_moveInfo.yPos, 3), op);
	}
	else
	{
		LG_KINGS_GRACEoperation op(5000, cpSK_LG_KINGS_GRACE->GetRecoveryHPPercent(in_Data.skLevel));
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_cpPC->m_pathInfo.m_moveInfo.xPos,
			in_cpPC->m_pathInfo.m_moveInfo.yPos, 3), op);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

#include "Skill.h"
// ASB7 0x452e66, 0x4bf110: the dragon's breath, of fire or water, blows the catnip powder away; name ours

namespace
{
}  // namespace

// ASB6 0x423eaf
// OFFSET: 0x00452CD7
// FUNCTION: fn_02607
CActor::SKILL_RETURN CPCFriendClass::RK_DRAGONBREATH_WATER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static SK_RK_DRAGONBREATH_WATER* cpSK_RK_DRAGONBREATH_WATER = static_cast<SK_RK_DRAGONBREATH_WATER*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DRAGONBREATH_WATER));
	static const SK_RK_DRAGONTRAINING* cpSK_RK_DRAGONTRAINING = static_cast<const SK_RK_DRAGONTRAINING*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_RK_DRAGONTRAINING));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	int percent = cpSK_RK_DRAGONTRAINING->GetATKPercent(in_cpPC->m_pcSkill.GetSkillLevel(SKID_RK_DRAGONTRAINING, 0));
	int damage = (int)(in_cpPC->m_characterInfo.clevel * in_Data.skLevel / 150.0 * (in_cpPC->m_HPAmount / 50 + (short)in_cpPC->GetMaxSP() / 4) * percent / 100.0);
	int range = cpSK_RK_DRAGONBREATH_WATER->GetSplashRange(in_Data.skLevel);
	in_cpPC->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos,
		timeGetTime());
	RK_DRAGONBREATH_WATERoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, range), op);
	op.final(in_Data.xPos, in_Data.yPos, in_Data.skLevel, damage, cpSK_RK_DRAGONBREATH_WATER->GetProperty());
	for (int x = -range; x <= range; ++x)
	{
		for (int y = -range; y <= range; ++y)
		{
			std::vector<CSkill*> skills;
			CCharacterMgr::GetObj()->GetSkillList(in_Data.xPos + x, in_Data.yPos + y, skills, NULL, in_cpPC->GetMapRes());
			for (std::vector<CSkill*>::const_iterator it = skills.begin(); it != skills.end(); ++it)
			{
				CSkill* const skill = *it;
				if (5027 == skill->GetSKID())  // SU_CN_POWDERING
					CCharacterMgr::GetObj()->SendMsg(NULL, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
			}
		}
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}  // namespace

// ASB6 0x4240ed
// OFFSET: 0x0045283F
// FUNCTION: fn_02603
CActor::SKILL_RETURN CPCFriendClass::NC_MAGMA_ERUPTION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_NC_MAGMA_ERUPTION* cpSK_NC_MAGMA_ERUPTION = static_cast<const SK_NC_MAGMA_ERUPTION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAGMA_ERUPTION));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyGroundSkillUsing((unsigned short)in_Data.SKID, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos,
		timeGetTime());
	const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	CSkill* cpInstall = CCharacterMgr::GetObj()->CreateSkill3(0x101, in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, group, 3,
		in_cpPC->GetAccountID(), timeGetTime() + 6000, (short)in_Data.skLevel, SKID_NC_MAGMA_ERUPTION, 1, 0, 0);
	if (NULL != cpInstall)
	{
		NC_MAGMA_ERUPTIONoperation op(in_cpPC);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborCharacterList(in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, 3), op);
		op.final(in_Data.skLevel, in_Data.xPos, in_Data.yPos, cpSK_NC_MAGMA_ERUPTION->GetInstallATKPercent(in_Data.skLevel), 900);
		in_cpPC->SetInstantVar(CInstantVar::MAGMA_INSTALL_CNT, in_cpPC->GetInstantVar(CInstantVar::MAGMA_INSTALL_CNT) + 1);
	}
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x00452A0E
// FUNCTION: fn_02604
void CPCFriendClass::NC_MAGMA_ERUPTION_OnTouched(CPC* in_cpPC, unsigned long in_SkillAID, int in_xPos, int in_yPos,
	CCharacter* in_cpTarget, int in_Level)
{
	static const SK_NC_MAGMA_ERUPTION* cpSK_NC_MAGMA_ERUPTION = static_cast<const SK_NC_MAGMA_ERUPTION*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NC_MAGMA_ERUPTION));
	if (in_cpTarget->GetType() != SKILL_TYPE)
	{
		if (!in_cpTarget->IsActor())
			return;
		if (8 == static_cast<CActor*>(in_cpTarget)->GetBodyState() || static_cast<CActor*>(in_cpTarget)->GetEffective(EFST_MANHOLE, 0) != 0)
			return;
	}
	else if (SKID_WZ_ICEWALL != static_cast<CSkill*>(in_cpTarget)->GetSKID())
		return;
	if (in_cpTarget->IsTarget(in_cpPC, 0) == 0)
		return;
	SKILLATTACK_MSG msg;
	msg.SKID = SKID_SR_FLASHCOMBO_ATK_STEP1;
	msg.srcAID = in_SkillAID;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.m_HitCount = 1;
	msg.m_SKLevel = -1;
	msg.skLevel = 1;
	msg.m_Cell1 = (short)in_xPos;
	msg.m_Cell2 = (short)in_yPos;
	msg.actionType = ACTION_SPLASH;
	msg.msgtype = 1;
	msg.par1 = cpSK_NC_MAGMA_ERUPTION->GetDamageValue(in_Level);
	if (in_cpPC->SkillAttack(&msg, 100, 100, false) != 0)
		in_cpPC->SetHandicapState(BODY_BURNNING, static_cast<CActor*>(in_cpTarget), cpSK_NC_MAGMA_ERUPTION->GetSuccessPercent(in_Level), 100, 0, 0, 0);
}

namespace
{
}  // namespace

// ASB6 0x424512
// OFFSET: 0x004534F4
// FUNCTION: fn_02611
CActor::SKILL_RETURN CPCFriendClass::SO_ELEMENTAL_SHIELD(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	CCharacterMgr::GetObj()->SendMsg(in_cpPC, in_cpPC->GetNpcElemental(), CM_ELEMENTAL_DELETE, 0, 0, 0, MSGpar::CVar());
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->ConsumeJamstone(717, 1, in_Data.spCost);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpPC->GetAccountID(), in_cpPC->GetAccountID(), in_Data.skLevel, true);
	SO_ELEMENTAL_SHIELDoperation op(in_cpPC);
	SkillStuff::PartyOperation(in_cpPC, 11, op, true);
	op.final(in_Data.skLevel);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x42461b: leaves an ankle snare (or a trap) behind and jumps back
// OFFSET: 0x004532D9
// FUNCTION: fn_02610
CActor::SKILL_RETURN CPCFriendClass::SC_ESCAPE(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_SC_ESCAPE* cpSK_SC_ESCAPE = static_cast<const SK_SC_ESCAPE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_SC_ESCAPE));
	static const SK_HT_ANKLESNARE* cpSK_HT_ANKLESNARE = static_cast<const SK_HT_ANKLESNARE*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_HT_ANKLESNARE));
	if (!in_cpPC->ConsumeItemByUseSkill(1065, 1, false))
		in_cpPC->ConsumeItemByUseSkill(7940, 1, false);
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_SC_ESCAPE, in_cpPC->m_characterInfo.accountID, in_cpPC->m_characterInfo.accountID,
		in_Data.skLevel, true);
	int xPos = in_cpPC->m_pathInfo.m_moveInfo.xPos;
	int yPos = in_cpPC->m_pathInfo.m_moveInfo.yPos;
	int lifeTM = cpSK_HT_ANKLESNARE->GetLifeTM(5);
	int percent = in_cpPC->GetMapRes()->GetPropertyTrapDurationPercent(SKID_HT_ANKLESNARE);
	if (percent != 100)
		lifeTM = percent * lifeTM / 100;
	CCharacterMgr::GetObj()->CreateSkill2(CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc(), xPos, yPos, in_cpPC->GetMapRes(), 0x91,
		in_cpPC->GetAccountID(), timeGetTime() + lifeTM, 5, SKID_HT_ANKLESNARE, 3500, 0, 0, -1);
	PosInfo pos = { 0 };
	in_cpPC->GetBackwardPosition(xPos, yPos, in_cpPC->m_pathInfo.m_moveInfo.dir, cpSK_SC_ESCAPE->GetMoveDistance(in_Data.skLevel), pos);
	in_cpPC->OnMoveStop(pos.x, pos.y, 3, false);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x424797
// OFFSET: 0x004520AF
// FUNCTION: fn_02596
CActor::SKILL_RETURN CPCFriendClass::AB_OFFERTORIUM(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_AB_OFFERTORIUM* cpSK_AB_OFFERTORIUM = static_cast<const SK_AB_OFFERTORIUM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_AB_OFFERTORIUM));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill(SKID_AB_OFFERTORIUM, in_cpPC->m_characterInfo.accountID, in_cpPC->m_characterInfo.accountID,
		in_Data.skLevel, true);
	in_cpPC->SetEffective(EFST_OFFERTORIUM, cpSK_AB_OFFERTORIUM->GetLifeTM(in_Data.skLevel), cpSK_AB_OFFERTORIUM->GetPlusHealPercent(in_Data.skLevel),
		cpSK_AB_OFFERTORIUM->GetPlusSPCostPercent(in_Data.skLevel), 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}  // namespace

// ASB6 0x424a57: the rune in_Rune of the caster on a party member
// OFFSET: 0x00453177
// FUNCTION: fn_02609
void CPCFriendClass::LuxAnimaApply(CPC* in_cpPC, CActor* in_cpActor, int in_Rune, int in_Time)  // 0x453177
{
	switch (in_Rune)
	{
	case 1:
		((CPC*)in_cpActor)->RK_MILLENNIUMSHIELD(in_Time );
		break;
	case 318:
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->UpdateParameterValue(VAR_HP, (__int64)(maxHP * 0.25));
		in_cpActor->SetEffective(EFST_REFRESH, in_Time, 1, 0, 0, 0);
		break;
	}
	case 319:
		in_cpActor->SetEffective(EFST_GIANTGROWTH, in_Time, 1, 0, 0, 0);
		break;
	case 320:
	{
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		in_cpActor->UpdateParameterValue(VAR_HP, hp * -20 / 100);
		const int level = in_cpPC->m_pcSkill.GetSkillLevel(SKID_RK_RUNEMASTERY, 0);
		in_cpActor->SetEffective(EFST_STONEHARDSKIN, in_Time, 1, level * in_cpPC->m_characterInfo.joblevel / 4, 0, 1);
		break;
	}
	case 321:
		in_cpActor->SetEffective(EFST_VITALITYACTIVATION, in_Time, 1, 0, 0, 1);
		break;
	case 323:
		in_cpActor->SetEffective(EFST_ABUNDANCE, in_Time, 60, 0, 0, 1);
		break;
	}
}

// ASB6 0x424b89
// OFFSET: 0x0045225E
// FUNCTION: fn_02599
CActor::SKILL_RETURN CPCFriendClass::GC_DARKCROW(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GC_DARKCROW* cpSK_GC_DARKCROW = static_cast<const SK_GC_DARKCROW*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GC_DARKCROW));
	in_cpPC->ReduceSPByUseSkill(in_Data.spCost);
	in_cpPC->NotifyUseSkill((unsigned short)in_Data.SKID, in_cpTarget->GetAccountID(), in_cpPC->m_characterInfo.accountID,
		in_Data.skLevel, true);
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)in_Data.SKID;
	msg.m_SKLevel = (short)in_Data.skLevel;
	msg.skLevel = (short)in_Data.skLevel;
	msg.m_Cell1 = (short)in_cpPC->m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)in_cpPC->m_pathInfo.m_moveInfo.yPos;
	msg.m_HitCount = 3;
	msg.actionType = ACTION_SKILL;
	msg.m_Flag = 1;
	msg.srcAID = in_cpPC->GetAccountID();
	msg.targetAID = in_cpTarget->GetAccountID();
	int percent = cpSK_GC_DARKCROW->GetATKPercent(in_Data.skLevel);
	in_cpPC->SkillAttack(&msg, percent, 100, false);
	in_cpTarget->SetEffective(EFST_DARKCROW, 5000, cpSK_GC_DARKCROW->GetApplyPercent(in_Data.skLevel), 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x43a5ed: snow flip, sent by who uses it
// OFFSET: 0x0047B785
// FUNCTION: fn_03634
CActor::SKILL_RETURN CPCFriendClass::ECL_SNOWFLIP(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	CActor* target = static_cast<CActor*>(in_cpTarget);
	in_cpPC->SendDirect_ZC_NOTIFY_SKILL2(target->GetAccountID(), in_Data.SKID, in_Data.skLevel);
	if (7 == target->GetBodyState() || 4 == target->GetBodyState())
		target->ResetHandicapState(target, BODY_BURNNING);
	if (target->GetHealthState() & HEALTHSTATE_BLOODING)
		target->ResetHandicapState(target, HEALTH_BLOODING);
	if (target->GetEffective(EFST_HANDICAPSTATE_DEEP_SLEEP, 0) != 0)
		target->ResetHandicapState(target, HANDICAPSTATE_DEEPSLEEP);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x43a667: peony mamy, sent by who uses it
// OFFSET: 0x0047B594
// FUNCTION: fn_03631
CActor::SKILL_RETURN CPCFriendClass::ECL_PEONYMAMY(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	CActor* target = static_cast<CActor*>(in_cpTarget);
	in_cpPC->Broadcast_ZC_NOTIFY_SKILL2(target->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (2 == target->GetBodyState())
		target->ResetHandicapState(target, BODY_FREEZING);
	if (target->GetEffective(EFST_COLD, 0) != 0)
		target->ResetHandicapState(target, HANDICAPSTATE_COLD);
	if (target->GetEffective(EFST_FROSTMISTY, 0) != 0)
		target->ResetHandicapState(target, HANDICAPSTATE_FROSTMISTY);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x43a6d7: sadagui, sent by who uses it
// OFFSET: 0x0047B614
// FUNCTION: fn_03632
CActor::SKILL_RETURN CPCFriendClass::ECL_SADAGUI(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	CActor* target = static_cast<CActor*>(in_cpTarget);
	in_cpPC->Broadcast_ZC_NOTIFY_SKILL2(target->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (3 == target->GetBodyState())
		target->ResetHandicapState(target, BODY_STUN);
	if (target->GetHealthState() & HEALTHSTATE_FEAR)
	{
		target->ResetEffective(EFST_ANKLESNARE, 0);
		target->ResetHandicapState(target, HEALTH_FEAR);
	}
	if (target->GetHealthState() & HEALTHSTATE_CONFUSION)
		target->ResetHandicapState(target, HEALTH_CONFUSION);
	if (target->GetEffective(EFST_ILLUSION, 0) != 0)
		target->ResetEffective(EFST_ILLUSION, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x43a775: sequoia dust, sent by who uses it
// OFFSET: 0x0047B6BB
// FUNCTION: fn_03633
CActor::SKILL_RETURN CPCFriendClass::ECL_SEQUOIADUST(CPC* in_cpPC, CCharacter* in_cpTarget, const MSG_TYPE_SKILLDATA& in_Data)
{
	CActor* target = static_cast<CActor*>(in_cpTarget);
	in_cpPC->Broadcast_ZC_NOTIFY_SKILL2(target->GetAccountID(), (unsigned short)in_Data.SKID, in_Data.skLevel);
	if (1 == target->GetBodyState())
		target->ResetHandicapState(target, BODY_STONECURSE);
	if (target->GetHealthState() & HEALTHSTATE_BLIND)
		target->ResetHandicapState(target, HEALTH_BLIND);
	if (target->GetHealthState() & HEALTHSTATE_CURSE)
		target->ResetHandicapState(target, HEALTH_CURSE);
	if (target->GetHealthState() & HEALTHSTATE_POISON)
		target->ResetHandicapState(target, HEALTH_POISON);
	if (target->GetEffective(EFST_DEC_AGI, 0) != 0)
		target->ResetEffective(EFST_DEC_AGI, 0);
	if (target->GetEffective(EFST_MASK, 0) != 0)
		target->ResetEffective(EFST_MASK, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// ASB6 0x4288c3 to 0x428a55: the game masters' switches between the highest and the lowest weapon (724, 725) and magic
// weapon (726, 727) attack; the same skill again ends it
// OFFSET: 0x00463171
// FUNCTION: fn_02840
CActor::SKILL_RETURN CPC::GM_ITEM_ATKMAX(const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GM_ITEM_ATKMAX* cpSK_GM_ITEM_ATKMAX = static_cast<const SK_GM_ITEM_ATKMAX*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GM_ITEM_ATKMAX));
	if (GetEffective(EFST_ITEM_ATKMAX, 0) != 0)
	{
		ResetEffective(EFST_ITEM_ATKMAX, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	ResetEffective(EFST_ITEM_ATKMIN, 0);
	SetEffective(EFST_ITEM_ATKMAX, 9999, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0046322A
// FUNCTION: fn_02841
CActor::SKILL_RETURN CPC::GM_ITEM_ATKMIN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GM_ITEM_ATKMIN* cpSK_GM_ITEM_ATKMIN = static_cast<const SK_GM_ITEM_ATKMIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GM_ITEM_ATKMIN));
	if (GetEffective(EFST_ITEM_ATKMIN, 0) != 0)
	{
		ResetEffective(EFST_ITEM_ATKMIN, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	ResetEffective(EFST_ITEM_ATKMAX, 0);
	SetEffective(EFST_ITEM_ATKMIN, 9999, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x004632E3
// FUNCTION: fn_02842
CActor::SKILL_RETURN CPC::GM_ITEM_MATKMAX(const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GM_ITEM_MATKMAX* cpSK_GM_ITEM_MATKMAX = static_cast<const SK_GM_ITEM_MATKMAX*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GM_ITEM_MATKMAX));
	if (GetEffective(EFST_ITEM_MATKMAX, 0) != 0)
	{
		ResetEffective(EFST_ITEM_MATKMAX, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	ResetEffective(EFST_ITEM_MATKMIN, 0);
	SetEffective(EFST_ITEM_MATKMAX, 9999, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

// OFFSET: 0x0046339C
// FUNCTION: fn_02843
CActor::SKILL_RETURN CPC::GM_ITEM_MATKMIN(const MSG_TYPE_SKILLDATA& in_Data)
{
	static const SK_GM_ITEM_MATKMIN* cpSK_GM_ITEM_MATKMIN = static_cast<const SK_GM_ITEM_MATKMIN*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GM_ITEM_MATKMIN));
	if (GetEffective(EFST_ITEM_MATKMIN, 0) != 0)
	{
		ResetEffective(EFST_ITEM_MATKMIN, 0);
		return CActor::SKILL_RETURN_SUCCESS;
	}
	ResetEffective(EFST_ITEM_MATKMAX, 0);
	SetEffective(EFST_ITEM_MATKMIN, 9999, 1, 0, 0, 0);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}  // namespace

// ASB6 0x428b4f
// OFFSET: 0x004630F9
// FUNCTION: fn_02839
CActor::SKILL_RETURN CPCFriendClass::GM_FORCE_TRANSFER(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPC->NotifyGroundSkillUsing(SKID_PR_MAGNUS, (short)in_Data.skLevel, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	GM_FORCE_TRANSFERoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, 3), op);
	return CActor::SKILL_RETURN_SUCCESS;
}

namespace
{
}

// ASB6 0x428c20
// OFFSET: 0x00463455
// FUNCTION: fn_02844
CActor::SKILL_RETURN CPCFriendClass::GM_WIDE_RESURRECTION(CPC* in_cpPC, const MSG_TYPE_SKILLDATA& in_Data)
{
	in_cpPC->NotifyGroundSkillUsing(SKID_PR_MAGNUS, -1, (short)in_Data.xPos, (short)in_Data.yPos, timeGetTime());
	GM_WIDE_RESURRECTIONoperation op(in_cpPC);
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpPC->GetMapRes(), in_Data.xPos, in_Data.yPos, 5), op);
	op.final();
	return CActor::SKILL_RETURN_SUCCESS;
}
