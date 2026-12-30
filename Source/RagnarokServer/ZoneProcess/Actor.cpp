// Actor.obj: CActor, what players and NPCs share beyond CCharacter (base build PDB; no 2005 draft: the older zone had
// these in CCharacter). Partial (actor63, #284): the functions written here were each checked against the cut; the
#include "PC.h"
#include "Actor.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "EStateTypeInfo.h"
#include "EStateTypeInfoMgr.h"
#include "Skills/SK_WL_WHITEIMPRISON.h"
#include <math.h>
#include <new>
#include <stddef.h>
#include <windows.h>
#include "CInstantVar.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "SKILLATTACK_MSG.h"
#include "MSG_TYPE.h"
#include "NPC.h"
#include "NpcHomun.h"
#include "NPCMercenaryV2.h"
#include "AegisChanges.h"
#include "GameNames.h"
#include "ESTATE_FROSTMISTY.h"
#include <tuple>
#include "EStateTypeInfoAsb6.h"
#include <algorithm>
#include "ZoneScript.h"
#include "Skill.h"

extern int g_backpedalTable[][2];
int GetIndexFromBitFlag(int);
bool IsAgitTrigerNPC(int in_Job);  // EStateTypeInfo3rd2_blreo.cpp
void SendPacket_ZC_NOTIFY_ACT(CCharacter*, unsigned long, unsigned long, unsigned long, int, int, int, short, unsigned char, int);


// the base build constructs only the class members (maps, CCharBuff, the scheduler): no stores to the arrays
// OFFSET: 0x0056AE8A
// FUNCTION: fn_07540
CActor::CActor()
{
}

// OFFSET: 0x0056B0B2
// FUNCTION: fn_07546
CActor::~CActor()
{
}

// OFFSET: 0x0056CF42
// FUNCTION: fn_07592
void CActor::Init()
{
	CCharacter::Init();
	m_Scheduler.Init();
	m_MspdSlowPercentEfstList.clear();
	m_MspdHastePercentEfstList.clear();
	m_AspdSlowPercentEfstList.clear();
	m_AspdHastePercentEfstList.clear();
	m_effectTargets.clear();
}

// OFFSET: 0x0056CF8D
// FUNCTION: fn_07593
void CActor::InsertAddEffectTarget(unsigned long in_EfstID, unsigned long in_AID)
{
	COMMAND_QUEUE command;
	command.commandID = EFFECT_TARGET_ADD_IN;
	command.executionTime = timeGetTime();
	command.sender = GetAccountID();
	command.par1 = in_EfstID;
	command.par2 = in_AID;
	InsertCommand(&command);
}

// OFFSET: 0x0056D75C
// FUNCTION: fn_07609
void CActor::InsertRemoveEffectTarget(unsigned long in_EfstID, unsigned long in_AID)
{
	COMMAND_QUEUE command;
	command.commandID = EFFECT_TARGET_REMOVE_IN;
	command.executionTime = timeGetTime();
	command.sender = GetAccountID();
	command.par1 = in_EfstID;
	command.par2 = in_AID;
	InsertCommand(&command);
}

// OFFSET: 0x0056CFEB
// FUNCTION: fn_07594
void CActor::AddEffectTarget(unsigned long in_EfstID, unsigned long in_AID)
{
	m_effectTargets[in_EfstID].insert(in_AID);
}

// OFFSET: 0x0056D7BA
// FUNCTION: fn_07610
void CActor::RemoveEffectTarget(unsigned long in_EfstID, unsigned long in_AID)
{
	std::map<unsigned long, std::set<unsigned long> >::iterator iter = m_effectTargets.find(in_EfstID);
	if (m_effectTargets.end() != iter)
	{
		for (std::set<unsigned long>::iterator it = iter->second.begin(); it != iter->second.end(); ++it)
		{
			if (in_AID == *it)
			{
				iter->second.erase(it);
				return;
			}
		}
	}
}

// OFFSET: 0x0056B615
// FUNCTION: fn_07562
int CActor::GetEffectTargetCount(unsigned long in_EfstID) const
{
	std::map<unsigned long, std::set<unsigned long> >::const_iterator iter = m_effectTargets.find(in_EfstID);
	if (iter != m_effectTargets.end())
		return (int)iter->second.size();
	return 0;
}

// 0x56d37a and 0x56d389, names ours
// OFFSET: 0x0056D37A
// FUNCTION: fn_07599
static bool IsEffectFreedByLeaving(const unsigned long in_EfstID)
{
	return in_EfstID == 1041;  // the flash kick's
}

// OFFSET: 0x0056D389
// FUNCTION: fn_07600
static bool IsEffectFreedByMapMove(const unsigned long in_EfstID)
{
	return in_EfstID == 417;
}

// OFFSET: 0x0056D81D
// FUNCTION: fn_07611
void CActor::ResetEffectOfTargets(unsigned long in_EfstID)
{
	std::map<unsigned long, std::set<unsigned long> >::const_iterator iter = m_effectTargets.find(in_EfstID);
	if (m_effectTargets.end() == iter)
		return;
	for (std::set<unsigned long>::const_iterator aid = iter->second.begin(); aid != iter->second.end(); ++aid)
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(*aid, 4);
		if (target == NULL)
			continue;
		COMMAND_QUEUE command;
		command.commandID = EFFECT_RESET_IN;
		command.executionTime = timeGetTime();
		command.sender = GetAccountID();
		command.par1 = in_EfstID;
		target->InsertCommand(&command);
	}
}

// OFFSET: 0x0056D99A
// FUNCTION: fn_07613
void CActor::ResetEffectOfTargets()
{
	for (std::map<unsigned long, std::set<unsigned long> >::iterator iter = m_effectTargets.begin(); iter != m_effectTargets.end();
		++iter)
	{
		const unsigned long efstID = iter->first;
		if (!IsEffectFreedByLeaving(efstID))
			continue;
		std::set<unsigned long>& targets = iter->second;
		for (std::set<unsigned long>::iterator aid = targets.begin(); aid != targets.end(); ++aid)
		{
			CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(*aid, 4);
			if (target == NULL)
				continue;
			COMMAND_QUEUE command;
			command.commandID = EFFECT_RESET_LEAVE_IN;
			command.executionTime = timeGetTime();
			command.sender = GetAccountID();
			command.par1 = efstID;
			target->InsertCommand(&command);
		}
	}
}

// OFFSET: 0x0056DA63
// FUNCTION: fn_07614
void CActor::ResetEffectOfTargetsByMapMove()
{
	for (std::map<unsigned long, std::set<unsigned long> >::iterator iter = m_effectTargets.begin(); iter != m_effectTargets.end();
		++iter)
	{
		const unsigned long efstID = iter->first;
		if (!IsEffectFreedByMapMove(efstID))
			continue;
		std::set<unsigned long>& targets = iter->second;
		for (std::set<unsigned long>::iterator aid = targets.begin(); aid != targets.end(); ++aid)
		{
			CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(*aid, 4);
			if (target == NULL)
				continue;
			COMMAND_QUEUE command;
			command.commandID = EFFECT_RESET_MAPMOVE_IN;
			command.executionTime = timeGetTime();
			command.sender = GetAccountID();
			command.par1 = efstID;
			target->InsertCommand(&command);
		}
	}
}

// OFFSET: 0x0056D8D1
// FUNCTION: fn_07612
void CActor::ResetAllEffectTargets()
{
	for (std::map<unsigned long, std::set<unsigned long> >::iterator iter = m_effectTargets.begin(); iter != m_effectTargets.end();
		++iter)
	{
		const unsigned long efstID = iter->first;
		std::set<unsigned long>& targets = iter->second;
		for (std::set<unsigned long>::iterator aid = targets.begin(); aid != targets.end(); ++aid)
		{
			CCharacter* target = CCharacterMgr::GetObj()->FindCharacter(*aid, 4);
			if (target != NULL)
			{
				COMMAND_QUEUE command;
				command.commandID = EFFECT_RESET_ALL_IN;
				command.executionTime = timeGetTime();
				command.sender = GetAccountID();
				command.par1 = efstID;
				target->InsertCommand(&command);
			}
		}
	}
	m_effectTargets.clear();
}

// OFFSET: 0x0056DEC1
// FUNCTION: fn_07621
void CActor::InsertSetEffective(int in_EfstID, int in_Delay, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	COMMAND_QUEUE command;
	command.commandID = USE_EFST_IN;
	command.executionTime = timeGetTime() + in_Delay;
	command.par1 = in_EfstID;
	command.par2 = in_Time;
	command.par3 = in_Val1;
	command.par4 = in_Val2;
	command.par5 = in_Val3;
	InsertCommand(&command);
}

// OFFSET: 0x0056D3F8
// FUNCTION: fn_07603
void CActor::Process()
{
	if (m_mapRes == NULL)
		return;
	m_Scheduler.Process(this);
}

// OFFSET: 0x0056D020
// FUNCTION: fn_07595
void CActor::InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask> in_Task)
{
	m_Scheduler.Insert(in_Task);
}

// OFFSET: 0x0056B5C2
// FUNCTION: fn_07560
void CActor::DeleteSchedule(unsigned long in_Identity)
{
	m_Scheduler.Delete(in_Identity);
}

// FOLDED: fn_07629
int CActor::SkillAttack(SKILLATTACK_MSG* in_msg, int in_plusATTPowerPercent, int in_plusATTSuccessPercent, const bool in_bSilenceSkill)
{
	return 0;
}

// OFFSET: 0x0056EC5D
// FUNCTION: fn_07631
short CActor::SplashAttack(__int64 val1, short xPos, short yPos, int type, int range, int rangeIn, unsigned long exceptAID, void* msgDataPtr, __int64 val2, int count)
{
	return 0;
}

// OFFSET: 0x0056EC58
// FUNCTION: fn_07630
int CActor::SplashAttack2(int in_plusATTPower, PosInfo in_dest, int in_type, int in_halfWidth, int in_height, MSG_TYPE1_TWODWORD* in_msgData, int in_count, int in_plusHitPercent, PosInfo* in_specialSrc)
{
	return 0;
}

// OFFSET: 0x0056DF2A
// FUNCTION: fn_07622
bool CActor::SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter, int in_TotalMS)
{
	return 1;
}

// FOLDED: fn_00632
void CActor::ProcessGroundEffective(int in_Index, int in_Val, bool in_bForceReset)
{
}

// OFFSET: 0x0056C802
// FUNCTION: fn_07579
int CActor::GetModifiedTargetItemDEF2(CCharacter* in_cpTarget)
{
	int value = 0;
	value = (int)in_cpTarget->GetParameterValue64(VAR_ITEMDEFPOWER);
	return value;
}

// the base build doesn't set the value first (the 2 variant does)
// FOLDED: fn_07579
int CActor::GetModifiedTargetItemDEF(CCharacter* in_cpTarget)
{
	int value;
	value = (int)in_cpTarget->GetParameterValue64(VAR_ITEMDEFPOWER);
	return value;
}

// OFFSET: 0x0056C824
// FUNCTION: fn_07581
int CActor::GetModifiedTargetStatusDEF2(CCharacter* in_cpTarget)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
		return 0;
	int value = 0;
	value = (int)in_cpTarget->GetParameterValue64(VAR_STATUSDEFPOWER);
	return value;
}

// OFFSET: 0x0056C84F
// FUNCTION: fn_07582
int CActor::GetModifiedTargetStatusDEF(CCharacter* in_cpTarget)
{
	int value;
	value = (int)in_cpTarget->GetParameterValue64(VAR_STATUSDEFPOWER);
	return value;
}

// OFFSET: 0x0056C813
// FUNCTION: fn_07580
int CActor::GetModifiedTargetItemMDEF(CCharacter* in_cpTarget)
{
	int value;
	value = (int)in_cpTarget->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
	return value;
}

// OFFSET: 0x0056C860
// FUNCTION: fn_07583
int CActor::GetModifiedTargetStatusMDEF2(CCharacter* in_cpTarget)
{
	int value = 0;
	value = (int)in_cpTarget->GetParameterValue64(VAR_MAGICSTATUSDEFPOWER);
	return value;
}

// OFFSET: 0x0056B849
// FUNCTION: fn_07565
int CActor::GetEffective(int in_EfstID, int in_ValIndex)
{
	if (in_ValIndex <= 2)
	{
		std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(in_EfstID);
		if (iter != m_effectiveList.end())
			return iter->second.val[in_ValIndex];
	}
	return 0;
}

// ASB6 0x517fb0
// OFFSET: 0x0056B887
// FUNCTION: fn_07566
EFFECTIVE_INFO_COPY CActor::GetEffectiveAll(int in_EfstID) const
{
	std::map<int, EFFECTIVE_INFO>::const_iterator iter = m_effectiveList.find(in_EfstID);
	if (iter != m_effectiveList.end())
		return EFFECTIVE_INFO_COPY(iter->second.time, iter->second.val[0], iter->second.val[1], iter->second.val[2]);
	return EFFECTIVE_INFO_COPY(0, 0, 0, 0);
}

// OFFSET: 0x0056EC62
// FUNCTION: fn_07632
int CActor::UpdateEffective(int in_EfstID, int in_Amount, int in_ValIndex)
{
	if (in_ValIndex > 2)
		return 0;
	int result = 0;
	std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(in_EfstID);
	if (iter != m_effectiveList.end())
	{
		iter->second.val[in_ValIndex] += in_Amount;
		result = iter->second.val[in_ValIndex];
	}
	return result;
}

// OFFSET: 0x0056ECAD
// FUNCTION: fn_07633
void CActor::UpdateEffectiveTime(int in_EfstID, int in_Time)
{
	std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(in_EfstID);
	if (iter != m_effectiveList.end())
		iter->second.time = timeGetTime() + in_Time;
}

// OFFSET: 0x0056B8DB
// FUNCTION: fn_07567
EFFECTIVE_INFO* CActor::GetEffectiveInfo(int in_Index)
{
	std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(in_Index);
	if (iter != m_effectiveList.end())
		return &iter->second;
	return NULL;
}

// 0x57721e: one more, and what it is then
// OFFSET: 0x0057721E
// FUNCTION: fn_07858
__int64 CActor::IncInstantVar(const CInstantVar::enumVAR in_Var)
{
	m_InstantVar(in_Var, m_InstantVar(in_Var) + 1);
	return m_InstantVar(in_Var);
}

// 0x56d398 (name ours): changes those of a state's fields that in_Fields names (8 the end, 1, 2 and 4 the values)
// OFFSET: 0x0056D398
// FUNCTION: fn_07601
void CActor::EndEffective(int in_Fields, int in_EfstID, unsigned long in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	std::map<int, EFFECTIVE_INFO>::iterator iter = m_effectiveList.find(in_EfstID);
	if (iter != m_effectiveList.end())
	{
		if (in_Fields & 8)
			iter->second.time = in_Time;
		if (in_Fields & 1)
			iter->second.val[0] = in_Val1;
		if (in_Fields & 2)
			iter->second.val[1] = in_Val2;
		if (in_Fields & 4)
			iter->second.val[2] = in_Val3;
	}
}

// ASB6 0x51a675 (name ours): the states that a dispel ends
std::vector<int> CActor::GetDispellableEffectiveList() const
{
	std::vector<int> effectiveList;
	for (std::map<int, EFFECTIVE_INFO>::const_iterator iter = m_effectiveList.begin(); iter != m_effectiveList.end(); ++iter)
	{
		int efstID = iter->first;
		ESTATE* state = EStateTypeInfoMgr::GetObj()->GetPtr(efstID);
		if (state != NULL && state->m_isResetDispel)
			effectiveList.push_back(efstID);
	}
	return effectiveList;
}

// OFFSET: 0x0056C76A
// FUNCTION: fn_07577
void CActor::GetModifiedHealAmount(__int64& io_Amount, int)
{
	if (m_charBuff2.m_heal.hp_modifyPercent != 0)
		io_Amount += io_Amount * m_charBuff2.m_heal.hp_modifyPercent / 100;
	if (GetEffective(EFST_STAR2, 0) != 0)
		io_Amount /= 4;
}

// OFFSET: 0x0056C7CC
// FUNCTION: fn_07578
void CActor::GetModifiedSPHealAmount(__int64& io_Amount)
{
	if (m_charBuff2.m_heal.sp_modifyPercent != 0)
		io_Amount += io_Amount * m_charBuff2.m_heal.sp_modifyPercent / 100;
}

// The base build calls BeginSkillSinglePostDelay and BeginSkillGlobalPostDelay from here (both out of line, only
// from this function). Each of them tests GetType() != NPC_MOB_TYPE again.
// OFFSET: 0x0056B557
// FUNCTION: fn_07558
void CActor::BeginSkillPostDelay(unsigned short in_SKID, int in_Level)
{
	if (GetType() == NPC_MOB_TYPE || in_Level < 1 || in_Level > 10)
		return;
	BeginSkillSinglePostDelay(in_SKID, in_Level);
	BeginSkillGlobalPostDelay(in_SKID, in_Level);
}

// OFFSET: 0x0056B58F
// FUNCTION: fn_07559
void CActor::BeginSkillSinglePostDelay(unsigned short in_SKID, int in_Level)
{
	if (GetType() == NPC_MOB_TYPE)
		return;
	const int delay = g_skillTypeInfoMgr.GetSkillSinglePostDelay(in_SKID, in_Level);
	SetSkillSinglePostDelay(in_SKID, delay);
}

// OFFSET: 0x0056B456
// FUNCTION: fn_07557
void CActor::BeginSkillGlobalPostDelay(unsigned short in_SKID, int in_Level)
{
	if (GetType() == NPC_MOB_TYPE)
		return;
	const int delay = g_skillTypeInfoMgr.GetSkillGlobalPostDelay(in_SKID, in_Level);
	if (delay == 0)
		return;
	const int percent = m_fvarindsumhistory_GlobalPostDelay_Percent(in_SKID) + 100 < 0
		? 0 : m_fvarindsumhistory_GlobalPostDelay_Percent(in_SKID) + 100;
	SetEffective(EFST_POSTDELAY, (int)(percent / 100.0 * delay), 1, 0, 0, 0);
	if (GetType() == NPC_HO_TYPE)
	{
		CCharacter* owner = static_cast<CNpcHomun*>(this)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_FOLLOWER_NPC_SKILL_POSTDELAY, (int)(percent / 100.0 * delay), 1, 0, 0, 0);
	}
	else if (GetType() == NPC_MERSOL_TYPE)
	{
		CCharacter* owner = static_cast<CNpcMercenary*>(this)->GetOwner();
		if (owner != NULL && owner->GetType() == PC_TYPE)
			owner->SetEffective(EFST_FOLLOWER_NPC_SKILL_POSTDELAY, (int)(percent / 100.0 * delay), 1, 0, 0, 0);
	}
}

// OFFSET: 0x0056ECE9
// FUNCTION: fn_07634
int CActor::UpdateResistByProperty(const int in_Property, const int in_Amount)
{
	m_resistByProperty.Set(in_Property, in_Amount);
	return m_resistByProperty(in_Property);
}

// OFFSET: 0x0056ED0F
// FUNCTION: fn_07635
void CActor::ValidTest_ChatBlock()
{
	int count = 0;
	if (IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		++count;
	m_InstantVar(CInstantVar::CHATBLOCK, count);
}

// OFFSET: 0x0056ED49
// FUNCTION: fn_07636
void CActor::ValidTest_ItemUseBlock()
{
	int count = 0;
	if (GetEffective(EFST_SHADOWFORM, 0) != 0)
		++count;
	if (GetEffective(EFST_INVISIBILITY, 0) != 0)
		++count;
	if (GetEffective(EFST_SATURDAY_NIGHT_FEVER, 0) != 0)
		++count;
	if (GetEffective(EFST_MANHOLE, 0) != 0)
		++count;
	m_InstantVar(CInstantVar::ITEMUSEBLOCK, count);
}

// OFFSET: 0x0056EE4E
// FUNCTION: fn_07638
void CActor::ValidTest_MoveBlock()
{
	int count = 0;
	if (GetEffective(EFST_MANHOLE, 0) != 0)
		++count;
	if (GetEffective(EFST_FALLENEMPIRE, 0) != 0)
		++count;
	if (GetEffective(EFST_MAGNETICFIELD, 0) != 0 && GetEffective(EFST_HOVERING, 0) == 0)
		++count;
	if (GetEffective(EFST_COLD, 0) != 0)
		++count;
	if (GetEffective(EFST_NETHERWORLD, 0) != 0)
		++count;
	if (IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		++count;
	if (GetEffective(EFST_THORNS_TRAP, 0) != 0)
		++count;
	if (GetEffective(EFST_VACUUM_EXTREME, 0) != 0)
		++count;
	if (GetEffective(EFST_NEEDLE_OF_PARALYZE, 0) != 0)
		++count;
	if (GetEffective(EFST_TINDER_BREAKER, 0) != 0)
		++count;
	if (GetEffective(EFST_PC_STOP, 0) != 0)
		++count;
	m_InstantVar(CInstantVar::MOVEBLOCK, count);
}

// OFFSET: 0x0056EF5F
// FUNCTION: fn_07639
void CActor::ValidTest_SkillUseBlock()
{
	int count = 0;
	if (GetEffective(EFST_SHADOWFORM, 0) != 0)
		++count;
	if (GetEffective(EFST_INVISIBILITY, 0) != 0)
		++count;
	if (GetEffective(EFST_IGNORANCE, 0) != 0)
		++count;
	if (GetEffective(EFST_MANHOLE, 0) != 0)
		++count;
	if (GetEffective(EFST_OBLIVIONCURSE, 0) != 0)
		++count;
	if (GetEffective(EFST_COLD, 0) != 0)
		++count;
	if (IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		++count;
	if (GetEffective(EFST_SILENT_BREEZE, 0) != 0)
		++count;
	if (GetEffective(EFST_ALL_RIDING, 0) != 0)
		++count;
	m_InstantVar(CInstantVar::SKILLUSEBLOCK, count);
}

// OFFSET: 0x0056EDBA
// FUNCTION: fn_07637
void CActor::ValidTest_MeleeAtkBlock()
{
	int count = 0;
	if (GetEffective(EFST_SHADOWFORM, 0) != 0)
		++count;
	if (GetEffective(EFST_MANHOLE, 0) != 0)
		++count;
	if (GetEffective(EFST_FALLENEMPIRE, 0) != 0)
		++count;
	if (GetEffective(EFST_COLD, 0) != 0)
		++count;
	if (IsHandicapState(HANDICAPSTATE_DEEPSLEEP))
		++count;
	if (GetEffective(EFST_ALL_RIDING, 0) != 0)
		++count;
	m_InstantVar(CInstantVar::MELEEATKBLOCK, count);
}

// OFFSET: 0x0056C4CD
// FUNCTION: fn_07574
unsigned long CActor::GetHealthStateRemainMS(int in_State) const
{
	for (int i = 0; i < 9; ++i)
	{
		if (in_State == m_HealthStateValue[i] && m_HealthStateTime[i][0] == 0)
		{
			if (m_HealthStateTime[i][1] == 9999)
				return 9999;
			const unsigned long now = timeGetTime();
			return m_HealthStateTime[i][1] > now ? m_HealthStateTime[i][1] - now : 0;
		}
	}
	return 0;
}

// OFFSET: 0x0056B5D1
// FUNCTION: fn_07561
unsigned long CActor::GetBodyStateRemainMS(int in_State) const
{
	if (in_State != m_BodyStateValue || m_BodyStateTime[0] != 0)
		return 0;
	if (m_BodyStateTime[1] == 9999)
		return 9999;
	unsigned long now = timeGetTime();
	return (m_BodyStateTime[1] > now) ? m_BodyStateTime[1] - now : 0;
}

// the base build rolls only while EFST_VOLCANIC_ASH is on: a 50% chance that the skill fails to start
// OFFSET: 0x0056D057
// FUNCTION: fn_07596
bool CActor::IsFailStartUseSkill()
{
	if (GetEffective(EFST_VOLCANIC_ASH, 0) != 0 && GetServerRandom(0, 20000) % 100 < 50)
		return true;
	return false;
}

// Gravity's bug, kept: the search's result is never used, so a NULL in_SkillTypeInfo for a known SKID is dereferenced
// OFFSET: 0x0056CD2D
// FUNCTION: fn_07589
int CActor::GetSPcostForSkill(const int in_SKID, const int in_Level, const int in_Unused, CSkillTypeInfo* in_SkillTypeInfo)
{
	if (in_SkillTypeInfo == NULL)
	{
		if (g_skillTypeInfoMgr.SearchSkillTypeInfo(static_cast<unsigned short>(in_SKID)) != NULL)
			return in_SkillTypeInfo->GetSPCost(static_cast<short>(in_Level));
		return 0;
	}
	return in_SkillTypeInfo->GetSPCost(static_cast<short>(in_Level));
}


// the states (base build PDB: an enum without a name, the EFFECT_ members and the end mark are left out here)

namespace
{
// a handicap state's tolerance: the target's parameter that resists it, the time used when the caller gives none, and
// the time always added to the reduced time
struct HandicapStateToleranceData
{
	int ParamID;
	int DefaultTime;
	int AddTime;

	HandicapStateToleranceData() : ParamID(0), DefaultTime(0), AddTime(0) {}
	HandicapStateToleranceData(int in_ParamID, int in_DefaultTime, int in_AddTime)
		: ParamID(in_ParamID), DefaultTime(in_DefaultTime), AddTime(in_AddTime)
	{
	}
};

// the table, in the base build's order (built once, into GetHandicapStateData's static)
// OFFSET: 0x0056BB32
// FUNCTION: fn_07571
std::map<int, HandicapStateToleranceData> GetHandicapStateDataTbl()
{
	std::map<int, HandicapStateToleranceData> rTbl;
	rTbl.insert(std::make_pair(BODY_IMPRISON, HandicapStateToleranceData(VAR_STR, 18000, 2000)));
	rTbl.insert(std::make_pair(BODY_STONECURSE, HandicapStateToleranceData(VAR_MAGICITEMDEFPOWER, 17000, 3000)));
	rTbl.insert(std::make_pair(BODY_FREEZING, HandicapStateToleranceData(VAR_MAGICITEMDEFPOWER, 27000, 3000)));
	rTbl.insert(std::make_pair(BODY_STUN, HandicapStateToleranceData(VAR_VIT, 4500, 500)));
	rTbl.insert(std::make_pair(BODY_SLEEP, HandicapStateToleranceData(VAR_AGI, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_POISON, HandicapStateToleranceData(VAR_VIT, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_CURSE, HandicapStateToleranceData(VAR_LUK, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_SILENCE, HandicapStateToleranceData(VAR_INT, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_CONFUSION, HandicapStateToleranceData(VAR_LUK, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_BLIND, HandicapStateToleranceData(VAR_INT, 18000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_HEAVYPOISON, HandicapStateToleranceData(VAR_VIT, 28000, 2000)));
	rTbl.insert(std::make_pair(HEALTH_BLOODING, HandicapStateToleranceData(VAR_AGI, 108000, 12000)));
	rTbl.insert(std::make_pair(HEALTH_FEAR, HandicapStateToleranceData(VAR_INT, 18000, 2000)));
	rTbl.insert(std::make_pair(BODY_BURNNING, HandicapStateToleranceData(VAR_AGI, 18000, 2000)));
	rTbl.insert(std::make_pair(HANDICAPSTATE_DEEPSLEEP, HandicapStateToleranceData(VAR_LUK, 0, 0)));
	rTbl.insert(std::make_pair(HANDICAPSTATE_FROSTMISTY, HandicapStateToleranceData(VAR_LUK, 0, 0)));
	rTbl.insert(std::make_pair(HANDICAPSTATE_COLD, HandicapStateToleranceData(VAR_LUK, 0, 0)));
	rTbl.insert(std::make_pair(HANDICAPSTATE_NORECOVER, HandicapStateToleranceData(VAR_LUK, 3000, 0)));
	rTbl.insert(std::make_pair(HANDICAPSTATE_ICEEXPLO, HandicapStateToleranceData(VAR_LUK, 0, 0)));
	return rTbl;
}

// a state's row; a state without one gives zeros
// OFFSET: 0x0056BA6D
// FUNCTION: fn_07570
HandicapStateToleranceData GetHandicapStateData(int in_State)
{
	static std::map<int, HandicapStateToleranceData> Tbl = GetHandicapStateDataTbl();
	std::map<int, HandicapStateToleranceData>::iterator iter = Tbl.find(in_State);
	return iter == Tbl.end() ? HandicapStateToleranceData() : iter->second;
}

// whether the state can take hold, and the chance (per mil) and time left after the target's tolerance
// OFFSET: 0x0056C0C5
// FUNCTION: fn_07573
std::tr1::tuple<bool, int, int> GetHandicapStateToleranceFactor(int in_State, int in_Percent, int in_Time,
	CCharacter* in_cpSource, CCharacter* in_cpTarget)
{
	const HandicapStateToleranceData data = GetHandicapStateData(in_State);
	if (data.ParamID == 0)
		return std::tr1::tuple<bool, int, int>(false, 0, 0);
	if (in_Time == 0)
		in_Time = data.DefaultTime;

	switch (in_State)
	{
	case BODY_STONECURSE:
	case BODY_FREEZING:
	case BODY_STUN:
	case BODY_SLEEP:
	case HEALTH_POISON:
	case HEALTH_CURSE:
	case HEALTH_SILENCE:
	case HEALTH_CONFUSION:
	case HEALTH_BLIND:
	case HEALTH_HEAVYPOISON:
	case HEALTH_BLOODING:
	{
		int resist = 0;
		in_cpTarget->GetParameterValue(static_cast<unsigned short>(data.ParamID), resist);
		int level = 0;
		in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
		int sourceLevel = 0;
		in_cpSource->GetParameterValue(VAR_CLEVEL, sourceLevel);
		int tolerance = in_cpTarget->m_fvars_ResistHandicapState(in_State);  // 0x56c237
		tolerance = min(100, max(0, tolerance));
		const int levelDiff = max(0, sourceLevel - level);
		double rate = resist - static_cast<int>(pow(static_cast<double>(levelDiff), 2)) / 5.0;
		rate = min(100.0, max(0.0, rate));
		const double factor = (100.0 - rate) / 100.0;
		const double toleranceFactor = (100 - tolerance) / 100.0;
		return std::tr1::tuple<bool, int, int>(true, static_cast<int>(in_Percent * factor * toleranceFactor),
			static_cast<int>(in_Time * factor * toleranceFactor + data.AddTime));
	}
	case HANDICAPSTATE_DEEPSLEEP:  // deep sleep: the time less the target's standard INT and base level
	{
		int level = 1;
		int jobLevel = 1;
		in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
		in_cpTarget->GetParameterValue(VAR_JOBLEVEL, jobLevel);
		int standardInt = 1;
		in_cpTarget->GetParameterValue(VAR_STANDARD_INT, standardInt);
		int time = static_cast<int>(in_Time - (standardInt / 40.0 + level / 20.0) * 1000.0);
		int tolerance = in_cpTarget->m_fvars_ResistHandicapState(32);  // 0x56c1a7
		tolerance = min(100, max(0, tolerance));
		return std::tr1::tuple<bool, int, int>(true, static_cast<int>((100 - tolerance) / 100.0 * in_Percent), max(0, time));
	}
	case HANDICAPSTATE_FROSTMISTY:  // frost misty: its own life time
	{
		const int time = ESTATE_FROSTMISTY::GetDefaultLifeTM(in_cpTarget);
		const int tolerance = in_cpTarget->m_fvars_ResistHandicapState(33);  // 0x56c2c5, without the limits; from 100, not 1, as in the original (bug 258)
		return std::tr1::tuple<bool, int, int>(true, static_cast<int>((100.0 - tolerance / 100.0) * in_Percent), time);
	}
	case HANDICAPSTATE_COLD:  // cold: the time less a tenth of a second per standard VIT point
	{
		int standardVit = 0;
		in_cpTarget->GetParameterValue(VAR_STANDARD_VIT, standardVit);
		const int reduce = standardVit * 1000 / 10;
		int tolerance = in_cpTarget->m_fvars_ResistHandicapState(34);  // 0x56c471; bug 258 here too
		tolerance = min(100, max(0, tolerance));
		return std::tr1::tuple<bool, int, int>(true, static_cast<int>((100.0 - tolerance / 100.0) * in_Percent),
			in_Time <= reduce ? 0 : in_Time - reduce);
	}
	case HANDICAPSTATE_NORECOVER:  // no recovery: 0.1 s per LUK point under 70, on top of the default time
	{
		int resist = 0;
		in_cpTarget->GetParameterValue(static_cast<unsigned short>(data.ParamID), resist);
		int time = (70 - resist) * 100;
		return std::tr1::tuple<bool, int, int>(true, in_Percent, max(0, time) + data.DefaultTime);
	}
	case HANDICAPSTATE_ICEEXPLO:  // 0x51920e never sets the chance here, it stays 0: the state can't take hold in the original
		return std::tr1::tuple<bool, int, int>(true, 0, in_Time);
	default:
	{
		int resist = 0;
		in_cpTarget->GetParameterValue(static_cast<unsigned short>(data.ParamID), resist);
		int level = 0;
		in_cpTarget->GetParameterValue(VAR_CLEVEL, level);
		int luk = 0;
		in_cpTarget->GetParameterValue(VAR_LUK, luk);
		int tolerance = in_cpTarget->m_fvars_ResistHandicapState(in_State);
		tolerance = min(100, max(0, tolerance));
		float rate = static_cast<float>(level + resist + luk * 0.5);
		rate = min(500.0f, max(0.0f, rate));
		const double factor = (500.0f - rate) / 500.0;
		const double toleranceFactor = (100 - tolerance) / 100.0;
		return std::tr1::tuple<bool, int, int>(true, static_cast<int>(in_Percent * factor * toleranceFactor),
			static_cast<int>(in_Time * factor * toleranceFactor + data.AddTime));
	}
	}
}
}  // namespace

// the handicap states by number: 1-4 and 30 are body states, 6-10, 12 and 29 health state bits, 32-35 effect states
// OFFSET: 0x0056D1D2
// FUNCTION: fn_07598
bool CActor::IsHandicapState(int in_State)
{
	switch (in_State)
	{
	case BODY_IMPRISON:
		return 8 == GetBodyState();
	case BODY_STUN:
		return 3 == GetBodyState();
	case BODY_SLEEP:
		return 4 == GetBodyState();
	case BODY_STONECURSE:
		return 6 == GetBodyState() || 1 == GetBodyState();
	case BODY_FREEZING:
		return 2 == GetBodyState();
	case HEALTH_CURSE:
		return (GetHealthState() & HEALTHSTATE_CURSE) != 0;
	case HEALTH_POISON:
		return (GetHealthState() & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON)) != 0;
	case HEALTH_BLIND:
		return (GetHealthState() & HEALTHSTATE_BLIND) != 0;
	case HEALTH_SILENCE:
		return (GetHealthState() & HEALTHSTATE_SILENCE) != 0;
	case HEALTH_CONFUSION:
		return (GetHealthState() & HEALTHSTATE_CONFUSION) != 0;
	case HEALTH_BLOODING:
		return (GetHealthState() & HEALTHSTATE_BLOODING) != 0;
	case BODY_BURNNING:
		return 7 == GetBodyState();
	case HEALTH_FEAR:
		return (GetHealthState() & HEALTHSTATE_FEAR) != 0;
	case HANDICAPSTATE_DEEPSLEEP:
		return GetEffective(EFST_HANDICAPSTATE_DEEP_SLEEP, 0) != 0;
	case HANDICAPSTATE_FROSTMISTY:
		return GetEffective(EFST_FROSTMISTY, 0) != 0;
	case HANDICAPSTATE_COLD:
		return GetEffective(EFST_COLD, 0) != 0;
	case HANDICAPSTATE_NORECOVER:
		return GetEffective(EFST_HANDICAPSTATE_NORECOVER, 0) != 0;
	case HANDICAPSTATE_ICEEXPLO:
		return GetEffective(EFST_NPC_ICEEXPLO, 0) != 0;
	}
	return false;
}


namespace
{
// the handicap states 32-35 and the effect states that carry them
// OFFSET: 0x0056CE71
// FUNCTION: fn_07591
std::map<int, int> HandicapStateMatchEfstList()
{
	std::map<int, int> rList;
	rList[32] = EFST_HANDICAPSTATE_DEEP_SLEEP;
	rList[33] = EFST_FROSTMISTY;
	rList[34] = EFST_COLD;
	rList[35] = EFST_HANDICAPSTATE_NORECOVER;
	rList[37] = 710;
	return rList;
}

// OFFSET: 0x0056C030
// FUNCTION: fn_07572
int GetHandicapStateMathEfst(int in_State)
{
	static std::map<int, int> rList = HandicapStateMatchEfstList();
	std::map<int, int>::iterator iter;
	iter = rList.find(in_State);
	int result = 0;
	if (iter != rList.end())
		result = iter->second;
	return result;
}
}  // namespace

// puts a handicap state on in_cpTarget, from this actor: in_Time is the chance in per mil, in_Val1 the time (9999 or in_Val3 keep it as
// given), in_Val2 lets magic immunity block it, in_Val3 also forces sleep (4)
// OFFSET: 0x0056E1A8
// FUNCTION: fn_07625
int CActor::SetHandicapState(int in_State, CCharacter* in_cpTarget, int in_Time, int in_Delay, unsigned long in_Val1,
	int in_Val2, int in_Val3)
{
	if (in_cpTarget->GetState() == CHARACTER_STATE_DEAD)
		return 0;
	if (in_cpTarget->GetEffective(EFST_REFRESH, 0) != 0 || in_cpTarget->GetEffective(EFST_INSPIRATION, 0) != 0)
		return 0;
	if (in_cpTarget->GetEffective(EFST_KINGS_GRACE, 0) != 0 && IsHandicapStateBlockedByKingsGrace(in_State))
		return 0;
	int effectState = 0;
	in_cpTarget->GetParameterValue(VAR_EFFECTSTATE, effectState);
	if (effectState & EFFECTSTATE_SPECIALHIDING)
		return 0;
	int classType = 0;
	int job = 0;
	in_cpTarget->GetParameterValue(VAR_CLASS, classType);
	in_cpTarget->GetParameterValue(VAR_JOB, job);
	if (classType == 1 || classType == 2 || IsAgitTrigerNPC(job) || classType == 4)
		return 0;

	const std::tr1::tuple<bool, int, int> factor =
		GetHandicapStateToleranceFactor(in_State, in_Time, in_Val1, this, in_cpTarget);
	if (!std::tr1::get<0>(factor))
		return 0;
	int percent = std::tr1::get<1>(factor);
	int time = in_Val1 != 9999 && in_Val3 == 0 ? std::tr1::get<2>(factor) : in_Val1;

	switch (in_State)
	{
	case BODY_IMPRISON:  // imprison: always on oneself
	{
		int immune = 0;
		if (in_Val2 != 0)
			in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
		if (this == in_cpTarget)
			percent = 1000;
		if (immune == 0 && GetServerRandom(0, 20000) % 1000 < percent)
		{
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 8, MSGpar::CVar());
			return 1;
		}
		break;
	}
	case BODY_STONECURSE:  // stone curse
	{
		if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD))
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_BODYSTATE_STONECURSE_Cancel())
			return 0;
		int bodyState = BODYSTATE_NORMAL;
		in_cpTarget->GetParameterValue(VAR_BODYSTATE, bodyState);
		switch (bodyState)
		{
		case 0:
			break;
		case 1:
		case 6:
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
			return 1;
		default:
			return 0;
		}
		int immune = 0;
		if (in_Val2 != 0)
		{
			in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
			if (immune != 0)
				return 0;
		}
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		in_cpTarget->UpdateParameterValue(VAR_BODYSTATE, 6);
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 1, MSGpar::CVar());
		return 1;
	}
	case BODY_FREEZING:  // freezing
	{
		int bodyState = BODYSTATE_NORMAL;
		in_cpTarget->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_FREEZING || bodyState != BODYSTATE_NORMAL)
			return 0;
		if (in_cpTarget->IsRightProperty(PROPERTY_UNDEAD))
			return 0;
		if (in_cpTarget->GetEffective(EFST_WARMER, 0) != 0)
			return 0;
		int immune = 0;
		if (in_Val2 != 0)
		{
			in_cpTarget->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
			if (immune != 0)
				return 0;
		}
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_BODYSTATE_FREEZING_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 2, MSGpar::CVar());
		return 1;
	}
	case BODY_STUN:  // stun
	{
		int bodyState = BODYSTATE_NORMAL;
		in_cpTarget->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_STUN)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_BODYSTATE_STUN_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 3, MSGpar::CVar());
		return 1;
	}
	case BODY_SLEEP:  // sleep: in_Val3 == 1 forces it
	{
		int bodyState = BODYSTATE_NORMAL;
		in_cpTarget->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_SLEEP)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent && in_Val3 != 1)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_BODYSTATE_SLEEP_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 4, MSGpar::CVar());
		return 1;
	}
	case HEALTH_POISON:  // poison
	{
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if (healthState & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON))
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_POISON_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 1, MSGpar::CVar());
		return 1;
	}
	case HEALTH_CURSE:  // curse: a monster also loses a quarter of its attack
	{
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		int luk = 0;
		in_cpTarget->GetParameterValue(VAR_LUK, luk);
		if ((healthState & HEALTHSTATE_CURSE) || luk == 0)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_CURSE_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 2, MSGpar::CVar());
		if (in_cpTarget->GetType() == NPC_MOB_TYPE && time > 0)
			static_cast<CNPC*>(in_cpTarget)->SetATKPercentInfo(-2, time, -25);
		return 1;
	}
	case HEALTH_SILENCE:  // silence
	{
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if (healthState & HEALTHSTATE_SILENCE)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_SILENCE_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 4, MSGpar::CVar());
		return 1;
	}
	case HEALTH_CONFUSION:  // confusion: an existing one is cleared, but not in ASB7 (0x56e610)
	{
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if ( false)
		{
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, 0, 0, 8, MSGpar::CVar());
			return 1;
		}
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_CONFUSION_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 8, MSGpar::CVar());
		return 1;
	}
	case HEALTH_BLIND:  // blind
	{
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if (healthState & HEALTHSTATE_BLIND)
			return 0;
		if (healthState & HEALTHSTATE_FEAR)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_BLIND_Cancel())
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 0x10, MSGpar::CVar());
		return 1;
	}
	case HEALTH_HEAVYPOISON:  // heavy poison
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time, 0x80, MSGpar::CVar());
		return 1;
	case HEALTH_BLOODING:  // bleeding, with its effect state
		if (static_cast<CActor*>(in_cpTarget)->m_fvarb_HEALTH_BLOODING_Cancel())
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, 0, time, 0x40, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_SETEFFECTIVE, EFST_BLOODING, time, 1, MSGpar::CVar());
		return 1;
	case HEALTH_FEAR:  // fear: clears blindness, holds the target 2 s, then 2 s longer than the time
	{
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		int healthState = 0;
		in_cpTarget->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if (healthState & HEALTHSTATE_BLIND)
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, 0, 0, 0x10, MSGpar::CVar());
		in_cpTarget->SetEffective(EFST_ANKLESNARE, 2000, 1, 0, 0, 0);
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_HEALTHSTATE, in_Delay, time + 2000, 0x100, MSGpar::CVar());
		return 1;
	}
	case BODY_BURNNING:  // burning, 10 s at least; the base build returns 0 even when it is sent
	{
		int bodyState = BODYSTATE_NORMAL;
		in_cpTarget->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == BODYSTATE_IMPRISON || bodyState == BODYSTATE_BURNNING)
			return 0;
		int currentState = 0;
		in_cpTarget->GetParameterValue(VAR_CURRENTSTATE, currentState);
		if (currentState == 43)
			return 0;
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (time < 10000)
			time = 10000;
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_TIME_BODYSTATE, in_Delay, time, 7, MSGpar::CVar());
		return 0;
	}
	case HANDICAPSTATE_DEEPSLEEP:  // the effect-state handicaps
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (in_cpTarget->SetEffective(EFST_HANDICAPSTATE_DEEP_SLEEP, time, 1, 0, 0, 0) != 0)
			return 1;
		break;
	case HANDICAPSTATE_FROSTMISTY:
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (in_cpTarget->SetEffective(EFST_FROSTMISTY, time, 1, 0, 0, 0) != 0)
			return 1;
		break;
	case HANDICAPSTATE_COLD:
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (in_cpTarget->SetEffective(EFST_COLD, time, 1, 0, 0, 0) != 0)
			return 1;
		break;
	case HANDICAPSTATE_NORECOVER:
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (in_cpTarget->SetEffective(EFST_HANDICAPSTATE_NORECOVER, time, 1, 0, 0, 0) != 0)
			return 1;
		break;
	case HANDICAPSTATE_ICEEXPLO:  // new in ASB6
		if (GetServerRandom(0, 20000) % 1000 >= percent)
			return 0;
		if (in_cpTarget->SetEffective(710, time, 1, 0, 0, 0) != 0)
			return 1;
		break;
	}
	return 0;
}

// OFFSET: 0x0056B99C
// FUNCTION: fn_07569
const unsigned long CActor::GetHandcapStateRemainTime(int in_State)
{
	switch (in_State)
	{
	case BODY_STUN:
		return GetBodyStateRemainMS(3);
	case BODY_STONECURSE:
		return GetBodyStateRemainMS(1);
	case BODY_FREEZING:
		return GetBodyStateRemainMS(2);
	case BODY_SLEEP:
		return GetBodyStateRemainMS(4);
	case HEALTH_CURSE:
		return GetHealthStateRemainMS(2);
	case HEALTH_POISON:
		return GetHealthStateRemainMS(1);
	case HEALTH_SILENCE:
		return GetHealthStateRemainMS(4);
	case HEALTH_CONFUSION:
		return GetHealthStateRemainMS(8);
	case HEALTH_BLIND:
		return GetHealthStateRemainMS(0x10);
	case HEALTH_BLOODING:
		return GetHealthStateRemainMS(0x40);
	case BODY_BURNNING:
		return GetBodyStateRemainMS(7);
	case HANDICAPSTATE_DEEPSLEEP:
	case HANDICAPSTATE_FROSTMISTY:
	case HANDICAPSTATE_COLD:
	case HANDICAPSTATE_NORECOVER:
	case HANDICAPSTATE_ICEEXPLO:
	{
		unsigned long now = timeGetTime();
		EFFECTIVE_INFO* info = GetEffectiveInfo(GetHandicapStateMathEfst(in_State));
		if (info == NULL)
			return 0;
		unsigned long remain = info->time > now ? info->time - now : 0;
		if (info->time == 9999)
			remain = 9999;
		return remain;
	}
	}
	return 0;
}

// moves from (in_xPos, in_yPos) toward in_Dir while the cells are movable, at most in_Distance cells

int GetDirectionX(const int in_Dir);  // PC.cpp
int GetDirectionY(const int in_Dir);

// OFFSET: 0x0056B90E
// FUNCTION: fn_07568
void CActor::GetForwardPosition(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos) const
{
	out_Pos.x = in_xPos;
	out_Pos.y = in_yPos;
	if (m_mapRes == NULL)
		return;
	int i;
	for (i = 1; i <= in_Distance; ++i)
	{
		if (!m_mapRes->IsMovableCell(in_xPos + GetDirectionX(in_Dir) * i, in_yPos + GetDirectionY(in_Dir) * i))
			break;
	}
	out_Pos.x = in_xPos + GetDirectionX(in_Dir) * (i - 1);
	out_Pos.y = in_yPos + GetDirectionY(in_Dir) * (i - 1);
}

// pushes from in_To away from in_From while the cells are movable, at most in_Distance cells; a slope within 1/3
// pushes along x only, one of 3 or more along y only (no map: stays at in_To)
// ASB7 0x56cb81, ASB6 0x517d4c: tells whether nothing stopped the push
// OFFSET: 0x0056CB81
// FUNCTION: fn_07588
bool CActor::GetPushedPosition(PosInfo in_From, PosInfo in_To, int in_Distance, PosInfo& out_Pos)
{
	if (m_mapRes == NULL)
	{
		out_Pos.x = in_To.x;
		out_Pos.y = in_To.y;
		return false;
	}
	int dx = in_To.x - in_From.x;
	int xDir = dx > 0 ? 1 : -1;
	int dy = in_To.y - in_From.y;
	int yDir = dy > 0 ? 1 : -1;
	float slope = static_cast<float>(static_cast<float>(dy) / (static_cast<float>(dx) + 0.001));
	bool isPushed = true;
	int i;
	if (fabs(slope) <= 1.0 / 3.0)
	{
		yDir = 0;
		for (i = 1; i <= in_Distance; ++i)
		{
			if (!this->GetMapRes()->IsMovableCell(in_To.x + xDir * i, in_To.y + yDir * i))
			{
				isPushed = false;
				break;
			}
		}
	}
	else if (fabs(slope) >= 3.0f)
	{
		xDir = 0;
		for (i = 1; i <= in_Distance; ++i)
		{
			if (!this->GetMapRes()->IsMovableCell(in_To.x + xDir * i, in_To.y + yDir * i))
			{
				isPushed = false;
				break;
			}
		}
	}
	else
	{
		for (i = 1; i <= in_Distance; ++i)
		{
			if (!this->GetMapRes()->IsMovableCell(in_To.x + xDir * i, in_To.y + yDir * i))
			{
				isPushed = false;
				break;
			}
		}
	}
	out_Pos.x = in_To.x + xDir * (i - 1);
	out_Pos.y = in_To.y + yDir * (i - 1);
	return isPushed;
}


// the direction (0-7) from in_Target to in_Pos; a slope within 1/3 counts as level, one of 3 or more as straight
// OFFSET: 0x0056B77E
// FUNCTION: fn_07564
int CActor::GetDirection(const PosInfo& in_Target, const PosInfo& in_Pos) const
{
	int dx = in_Pos.x - in_Target.x;
	int dy = in_Pos.y - in_Target.y;
	float slope;
	if (dx != 0)
		slope = static_cast<float>(in_Pos.y - in_Target.y) / (in_Pos.x - in_Target.x);
	else
		slope = static_cast<float>(in_Pos.y - in_Target.y);
	if (fabs(slope) <= 1.0 / 3.0)
		dy = 0;
	else if (fabs(slope) >= 3.0)
		dx = 0;

	if (dx == 0)
	{
		if (dy == 0)
			return 0;
		if (dy > 0)
			return 0;
		return 4;
	}
	if (dx > 0)
	{
		if (dy == 0)
			return 6;
		return dy > 0 ? 7 : 5;
	}
	if (dy == 0)
		return 2;
	return dy > 0 ? 1 : 3;
}

// OFFSET: 0x0056EA20
// FUNCTION: fn_07626
void CActor::SetHandicapStateEFST(CCharacter* in_cpTarget, int in_EfstID, int in_Time, int in_Percent, int in_KeepTime)
{
	if (GetServerRandom(0, 20000) % 1000 >= in_Percent)
		return;
	COMMAND_QUEUE command;
	command.commandID = USE_EFST_IN;
	command.executionTime = timeGetTime() + in_Time;
	// PC.cpp and NPC.cpp read SetEffective(par1, par2, par3, par4)
	command.par1 = in_EfstID;
	command.par2 = in_KeepTime;
	command.par3 = 1;
	if (in_EfstID == EFST_SIREN)
		command.par4 = GetAccountID();
	in_cpTarget->InsertCommand(&command);
}

namespace
{
// the burning body state: every 3 seconds, 3% of the maximum HP plus 1000 as damage
class CTask_BODYSTATE_BURNNING : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		unsigned long now = timeGetTime();
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		int damage = static_cast<int>(maxHP * 3 / 100.0 + 1000.0);
		SendPacket_ZC_NOTIFY_ACT(in_cpActor, in_cpActor->GetAccountID(), in_cpActor->GetAccountID(), now, 10, 10,
			damage, 1, 0, 0);
		COMMAND_QUEUE command;
		command.commandID = ATTACKED_IN;  // the damage
		command.executionTime = now;
		command.sender = in_cpActor->GetAccountID();
		command.par1 = damage;
		command.par2 = 1;
		command.par6 = 3;
		in_cpActor->InsertCommand(&command);
		m_Time += 3000;
		return false;
	}
	CTask_BODYSTATE_BURNNING() : CTask(35, timeGetTime())
	{
		m_Time = timeGetTime() + 3000;
	}
	virtual ~CTask_BODYSTATE_BURNNING() {}
};
}  // namespace

// OFFSET: 0x0056DE27
// FUNCTION: fn_07620
void CActor::SetBodyStateImpl(const int in_State)
{
	if (in_State != 7)
		return;
	InsertSchedule(std::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_BODYSTATE_BURNNING()));
}

// OFFSET: 0x0056D736
// FUNCTION: fn_07608
void CActor::ResetBodyStateImpl(const int in_State)
{
	switch (in_State)
	{
	case HEALTH_CURSE:
		DeleteSchedule(35);  // CTask_BODYSTATE_BURNNING
		break;
	case HEALTH_SILENCE:
		// LTCG dropped the source argument (TimeOutProc_BODYSTATE_IMPRISON doesn't read it)
		SK_WL_WHITEIMPRISON::TimeOutProc_BODYSTATE_IMPRISON(this, NULL);
		break;
	}
}

// a health state's start (now + in_Delay) and end (now + in_Duration; 9999 never ends); a running state only gets a
// later end, a 0 duration ends the state
// OFFSET: 0x0056EAA4
// FUNCTION: fn_07627
void CActor::SetHealthStateTimeInfo(const int in_Delay, const int in_Duration, const int in_State)
{
	int index = GetIndexFromBitFlag(in_State);

	if (m_HealthStateTime[index][1] == 9999 && in_Duration != 0)
		return;
	if (in_Duration == 0)
	{
		m_HealthStateTime[index][0] = 0;
		m_HealthStateTime[index][1] = 0;
		// Gravity's: a state of 0 goes to SetHealthState, every other one to ResetHealthState
		if (in_State == 0)
			SetHealthState(static_cast<short>(in_State));
		else
			ResetHealthState(static_cast<short>(in_State));
		return;
	}
	if (in_Duration <= 0 || in_Delay >= in_Duration)
		return;
	if (m_HealthStateTime[index][1] != 0)
	{
		unsigned long newEnd;
		if (in_Duration == 9999)
			newEnd = 9999;
		else
			newEnd = in_Duration - in_Delay + timeGetTime();
			if (newEnd != 9999 && m_HealthStateTime[index][1] >= newEnd)
				return;
		m_HealthStateTime[index][1] = newEnd;
		return;
	}
	m_HealthStateTime[index][0] = timeGetTime() + in_Delay;
	m_HealthStateTime[index][1] = in_Duration == 9999 ? 9999 : timeGetTime() + in_Duration;
	m_HealthStateValue[index] = in_State;
}

// ends a handicap state on this actor (the numbers of IsHandicapState); LTCG dropped the unused in_cpSource
// OFFSET: 0x0056DC6D
// FUNCTION: fn_07618
bool CActor::ResetHandicapState(CActor* in_cpTarget, int in_State)
{
	switch (in_State)
	{
	case HEALTH_FEAR:
		ResetHealthState(0x100);
		break;
	case HEALTH_POISON:
		ResetHealthState(0x1);
		break;
	case HEALTH_CURSE:
		ResetHealthState(0x2);
		break;
	case HEALTH_SILENCE:
		ResetHealthState(0x4);
		break;
	case HEALTH_CONFUSION:
		ResetHealthState(0x8);
		break;
	case HEALTH_BLIND:
		ResetHealthState(0x10);
		break;
	case HEALTH_BLOODING:
		ResetHealthState(0x40);
		break;
	case HANDICAPSTATE_DEEPSLEEP:
		in_cpTarget->ResetEffective(EFST_HANDICAPSTATE_DEEP_SLEEP, 0);
		break;
	case HANDICAPSTATE_FROSTMISTY:
		in_cpTarget->ResetEffective(EFST_FROSTMISTY, 0);
		break;
	case HANDICAPSTATE_COLD:
		in_cpTarget->ResetEffective(EFST_COLD, 0);
		break;
	case HANDICAPSTATE_NORECOVER:
		in_cpTarget->ResetEffective(EFST_HANDICAPSTATE_NORECOVER, 0);
		break;
	case HANDICAPSTATE_ICEEXPLO:
		in_cpTarget->ResetEffective(EFST_NPC_ICEEXPLO, 0);
		break;
	case BODY_STONECURSE:
	case BODY_FREEZING:
	case BODY_STUN:
	case BODY_SLEEP:
	case BODY_BURNNING:  // the body states: their timer ends now
		CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		break;
	}
	return true;
}

// a player's EFST_SET_NUM_DEF/MDEF and EFST_SET_PER_DEF/MDEF (others have none)
static __forceinline int GetPlayerEffective(CCharacter* in_cpTarget, int in_EfstID)
{
	return in_cpTarget->GetType() == PC_TYPE ? in_cpTarget->GetEffective(in_EfstID, 0) : 0;
}

// OFFSET: 0x0056C527
// FUNCTION: fn_07575
int CActor::GetModifiedDamageByTargetDEF(CCharacter* in_cpTarget, const int in_Damage, const int in_MinDamage)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0))
		return in_Damage;
	const bool isItemSet = in_cpTarget->m_fvarmin_SetNumItemDEF.IsSet();
	const int statusDEF = in_cpTarget->m_fvarmin_SetNumDEF.IsSet() ? in_cpTarget->m_fvarmin_SetNumDEF()
		: GetModifiedTargetStatusDEF2(in_cpTarget);
	int itemDEF;
	if (isItemSet)
		itemDEF = in_cpTarget->m_fvarmin_SetNumItemDEF();
	else
	{
		itemDEF = GetModifiedTargetItemDEF2(in_cpTarget);
		if (in_cpTarget->IsActor())
			static_cast<CActor*>(in_cpTarget)->ApplyExtraDEF(itemDEF, this);
		const int percent = in_cpTarget->GetEffective(EFST_SET_PER_DEF, 0);
		if (percent != 0)
			itemDEF = static_cast<int>(static_cast<float>(percent * itemDEF / 100.0) + itemDEF);
	}
	const float reduce = static_cast<float>(100.0 - itemDEF / (itemDEF + 400.0) * 90.0);
	const int damage = static_cast<int>(reduce / 100.0 * in_Damage - statusDEF);
	return damage < in_MinDamage ? in_MinDamage : damage;
}

// OFFSET: 0x0056C871
// FUNCTION: fn_07584
int CActor::GetModifiedTargetTotalDEF(CCharacter* in_cpTarget)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
		return 0;
	const bool isStatusSet = in_cpTarget->m_fvarmin_SetNumDEF.GetCount() > 0;
	const bool isItemSet = in_cpTarget->m_fvarmin_SetNumItemDEF.GetCount() > 0;
	const int statusDEF = isStatusSet ? in_cpTarget->m_fvarmin_SetNumDEF() : GetModifiedTargetStatusDEF(in_cpTarget);
	int itemDEF;
	if (isItemSet)
		itemDEF = in_cpTarget->m_fvarmin_SetNumItemDEF();
	else
	{
		itemDEF = GetModifiedTargetItemDEF(in_cpTarget);
		const int percent = in_cpTarget->GetEffective(EFST_SET_PER_DEF, 0);
	if (percent != 0)
			itemDEF = static_cast<int>(percent * itemDEF / 100.0 + itemDEF);
	}
	int total = statusDEF + itemDEF;
	if ((!isStatusSet || !isItemSet) && in_cpTarget->IsActor())
		static_cast<CActor*>(in_cpTarget)->ApplyExtraDEF(total, this);
	return total;
}

// OFFSET: 0x0056C64B
// FUNCTION: fn_07576
int CActor::GetModifiedDamageByTargetMDEF(CCharacter* in_cpTarget, const int in_Damage, const int in_MinDamage)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
		return in_Damage;
	const bool isItemSet = in_cpTarget->m_fvarmin_SetNumItemMDEF.IsSet();
	const int statusMDEF = in_cpTarget->m_fvarmin_SetNumMDEF.IsSet() ? in_cpTarget->m_fvarmin_SetNumMDEF()
		: GetModifiedTargetStatusMDEF2(in_cpTarget);
	int itemMDEF;
	if (isItemSet)
		itemMDEF = in_cpTarget->m_fvarmin_SetNumItemMDEF();
	else
	{
		itemMDEF = GetModifiedTargetItemMDEF2(in_cpTarget);
		if (in_cpTarget->IsActor())
			static_cast<CActor*>(in_cpTarget)->ApplyExtraMDEF(itemMDEF);
		const int percent = in_cpTarget->GetEffective(EFST_SET_PER_MDEF, 0);
		if (percent != 0)
			itemMDEF = static_cast<int>(percent * itemMDEF / 100.0 + itemMDEF);
	}
	const float reduce = static_cast<float>(100.0 - itemMDEF / (itemMDEF + 100.0) * 90.0);
	const int damage = static_cast<int>(reduce / 100.0 * in_Damage - statusMDEF);
	return damage < in_MinDamage ? in_MinDamage : damage;
}

// OFFSET: 0x0056C951
// FUNCTION: fn_07585
int CActor::GetModifiedTargetTotalMDEF(CCharacter* in_cpTarget)
{
	if (in_cpTarget->GetEffective(EFST_BERSERK, 0) > 0)
		return 0;
	const bool isStatusSet = in_cpTarget->m_fvarmin_SetNumMDEF.IsSet();
	const bool isItemSet = in_cpTarget->m_fvarmin_SetNumItemMDEF.IsSet();
	const int statusMDEF = isStatusSet ? in_cpTarget->m_fvarmin_SetNumMDEF() : GetModifiedTargetStatusMDEF2(in_cpTarget);
	int itemMDEF;
	if (isItemSet)
		itemMDEF = in_cpTarget->m_fvarmin_SetNumItemMDEF();
	else
	{
		itemMDEF = GetModifiedTargetItemMDEF(in_cpTarget);
		const int percent = in_cpTarget->GetEffective(EFST_SET_PER_MDEF, 0);
	if (percent != 0)
			itemMDEF = static_cast<int>(percent * itemMDEF / 100.0 + itemMDEF);
	}
	int total = statusMDEF + itemMDEF;
	if ((!isStatusSet || !isItemSet) && in_cpTarget->IsActor())
		static_cast<CActor*>(in_cpTarget)->ApplyExtraMDEF(total);
	return total;
}

// Counts the characters within range of (xPos, yPos). A character that is not
// a target counts only when it is a PC and in_bIncludePC is set; this actor
// counts only when in_bIncludePC is set.
// OFFSET: 0x0056B64A
// FUNCTION: fn_07563
int CActor::GetCountInArea(int xPos, int yPos, int range, int in_bIncludePC, int in_bIncludeSkill, int in_bExcludeDead)
{
	if (m_mapRes == NULL)
		return 0;

	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, range == 0 ? 1 : range, &result);

	int count = 0;
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = result.section[i];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL)
				continue;
			if (ch == this && !in_bIncludePC)
				continue;

			if (ch->IsTarget(this, 10) == 0)
			{
				if (ch->GetType() != PC_TYPE)
					continue;
				if (!in_bIncludePC)
					continue;
			}
			else
			{
				if (in_bExcludeDead && ch->GetState() == CHARACTER_STATE_DEAD)
					continue;
				if (ch->GetType() == SKILL_TYPE && !in_bIncludeSkill)
					continue;
			}

			int chX;
			int chY;
			ch->GetParameterValue(VAR_CURXPOS, chX);
			ch->GetParameterValue(VAR_CURYPOS, chY);
			if (abs(xPos - chX) > range)
				continue;
			if (abs(yPos - chY) > range)
				continue;
			++count;
		}
	}
	return count;
}

// Maps a ground effect state to the skill that placed it.
// OFFSET: 0x0056D089
// FUNCTION: fn_07597
bool CActor::IsGroundEffective(int in_EfstID, int& out_SKID, bool& out_bDontForgetMe)
{
	out_SKID = 0;
	out_bDontForgetMe = false;
	switch (in_EfstID)
	{
	case EFST_FOGWALL: out_SKID = SKID_PF_FOGWALL; break;
	case EFST_NYANGGRASS: out_SKID = SKID_SU_NYANGGRASS; break;
	case EFST_CREATINGSTAR: out_SKID = SKID_SJ_BOOKOFCREATINGSTAR; break;
	case EFST_NEUTRALBARRIER: out_SKID = SKID_NC_NEUTRALBARRIER; break;
	case EFST_STEALTHFIELD: out_SKID = SKID_NC_STEALTHFIELD; break;
	case EFST_BLOODYLUST: out_SKID = SKID_SC_BLOODYLUST; break;
	case EFST_WARMER: out_SKID = SKID_SO_WARMER; break;
	case EFST_DEMONIC_FIRE: out_SKID = SKID_GN_DEMONIC_FIRE; break;
	case EFST_FIRE_EXPANSION_SMOKE_POWDER: out_SKID = SKID_GN_FIRE_EXPANSION_SMOKE_POWDER; break;
	case EFST_FIRE_EXPANSION_TEAR_GAS: out_SKID = SKID_GN_FIRE_EXPANSION_TEAR_GAS; break;
	case EFST_BANDING_DEFENCE: out_SKID = SKID_LG_BANDING; break;
	case EFST_WATER_BARRIER: out_SKID = SKID_EL_WATER_BARRIER; break;
	case EFST_ZEPHYR: out_SKID = SKID_EL_ZEPHYR; break;
	case EFST_POWER_OF_GAIA: out_SKID = SKID_EL_POWER_OF_GAIA; break;
	case EFST_FIRE_INSIGNIA: out_SKID = SKID_SO_FIRE_INSIGNIA; break;
	case EFST_WATER_INSIGNIA: out_SKID = SKID_SO_WATER_INSIGNIA; break;
	case EFST_WIND_INSIGNIA: out_SKID = SKID_SO_WIND_INSIGNIA; break;
	case EFST_EARTH_INSIGNIA: out_SKID = SKID_SO_EARTH_INSIGNIA; break;
	default:
		return false;
	}
	return true;
}

// Resets every effect state that the reset type covers. ENDURE and
// ENDURE_MDEF go on every reset unless they are permanent (time 9999).
// OFFSET: 0x0056D616
// FUNCTION: fn_07607
void CActor::ResetAllEffective(int in_ResetType)
{
	for (std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.begin(); it != m_effectiveList.end(); ++it)
	{
		const int efstID = it->first;
		if (it->second.val[0] == 0)
			continue;

		if (in_ResetType != RESET_EFST_MAPMOVE && (efstID == EFST_ENDURE || efstID == EFST_ENDURE_MDEF))  // 0x56d616
		{
			if (it->second.time != 9999)
				ResetEffective(efstID, 0);
		}
		else
		{
			ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(efstID);
			if (estate == NULL)
				continue;
			switch (in_ResetType)
			{
			case RESET_MADOGEAR:
				if (estate->m_isResetMADOGEAR == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_DEAD:
				if (estate->m_isResetDead == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_DISPEL:
				if (estate->m_isResetDispel == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_TAROT:
				if (efstID == EFST_TRICKDEAD)
					break;
				// fall through
			case RESET_EFST_PRETEND_DEAD:
				if (estate->IsResetPretendDead() == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_CLEARANCE:
				if (estate->m_isResetCLEARANCE == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_DEBUFF:
				if (estate->m_isDeBuff == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_GC_NEWPOISON:
				if (estate->IsGC_POISON() == true)
					ResetEffective(efstID, 0);
				break;
			case 15:
			case 16:
			case RESET_EFST_WANDERERandMINSTREL_OVERLAPDENY_GROUP_A:
			case RESET_EFST_WANDERERandMINSTREL_OVERLAPDENY_GROUP_B:
				if (in_ResetType == estate->IsWANDERERandMINSTRELoverlapDeny())
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_MAPMOVE:
				if (!estate->IsSave() && estate->m_isResetMapMove == true)
					ResetEffective(efstID, 0);
				break;
			case RESET_EFST_ALL:
				ResetEffective(efstID, 0);
				break;
			}
		}
	}
}


// one entry of the state list for the character server: the state and its remaining seconds
template<class STATE>
static inline void WriteStateTime(unsigned char* out_pBuffer, int& io_Pos, STATE in_State, unsigned long in_Time)
{
	*(STATE*)(out_pBuffer + io_Pos) = in_State;
	io_Pos += sizeof(STATE);
	*(unsigned short*)(out_pBuffer + io_Pos) = (unsigned short)in_Time;
	io_Pos += sizeof(unsigned short);
}

// OFFSET: 0x0056CD61
// FUNCTION: fn_07590
int CActor::GetStateDBFmt(unsigned char* out_pBuffer, const int in_MaxLength) const
{
	// remaining seconds of an end time, as the base build sends it to the character server
	class CStateDBTime
	{
public:
		// OFFSET: 0x0056B26E
		// FUNCTION: fn_07550
		__declspec(noinline) unsigned long operator()(unsigned long in_Time) const
		{
			if (in_Time == 9999)
				return 9999;
			if (in_Time > m_now)
			{
				unsigned long remain = (in_Time - m_now) / 1000;
				return remain == 9999 ? 9998 : remain;
			}
			return 0;
		}
		CStateDBTime() : m_now(timeGetTime()) {}
		// OFFSET: 0x0056B267
		// FUNCTION: fn_07549
		virtual ~CStateDBTime() {}
private:
		unsigned long m_now;
	};
	CStateDBTime remain;
	int pos = 0;
	WriteStateTime(out_pBuffer, pos, (short)m_BodyStateValue, remain(m_BodyStateTime[1]));
	int i = 0;
	do
	{
		if (pos + 4 > in_MaxLength)
			break;
		if (m_HealthStateTime[i][1] != 0)
		{
			WriteStateTime(out_pBuffer, pos, (short)(1 << i), remain(m_HealthStateTime[i][1]));
		}
		++i;
	} while (i < 9);
	*(unsigned short*)(out_pBuffer + pos) = 0xffff;
	pos += 2;
	for (std::map<int, unsigned long>::const_iterator it = m_effectStateTimeL.begin(); it != m_effectStateTimeL.end() && pos + 6 <= in_MaxLength; ++it)
	{
		if (it->first != 2 && (it->first & m_characterPInfo.effectState) != 0)
		{
			WriteStateTime(out_pBuffer, pos, it->first, remain(it->second));
		}
	}
	return pos;
}

// OFFSET: 0x0056EB76
// FUNCTION: fn_07628
void CActor::SetStateDBFmt(const unsigned char* in_pData, const int in_Length)
{
	if (in_Length <= 0)
		return;
	unsigned long now = timeGetTime();
	unsigned short bodySec = *(const unsigned short*)(in_pData + 2);
	int pos = 4;
	if (bodySec > 300)
		bodySec = 0;
	m_BodyStateTime[1] = bodySec != 9999 ? bodySec * 1000 + now : bodySec;
	if (pos < in_Length)
	{
		do
	{
		unsigned short flag = *(const unsigned short*)(in_pData + pos);
		pos += 2;
		if (flag == 0xffff)
			break;
		unsigned short sec = *(const unsigned short*)(in_pData + pos);
		pos += 2;
			m_HealthStateTime[GetIndexFromBitFlag(flag)][1] = sec != 9999 ? sec * 1000 + now : sec;
		} while (pos < in_Length);
	}
	while (pos < in_Length)
	{
		unsigned long state = *(const unsigned long*)(in_pData + pos);
		pos += 4;
		unsigned short sec = *(const unsigned short*)(in_pData + pos);
		pos += 2;
		SetEffectStateTimeInfo(sec != 9999 ? sec * 1000 : sec, state);
	}
}

// takes back the amount of one status (in_Type) of one skill (in_Skill), or of all its entries when in_Type is 0
// OFFSET: 0x0056DD4F
// FUNCTION: fn_07619
void CActor::ResetStatusAmount(unsigned short in_Skill, unsigned short in_Type)
{
	std::map<int, std::map<unsigned short, AmountValue> >::iterator outer = m_statusEffInfo.find(in_Skill);
	if (outer == m_statusEffInfo.end())
		return;
	std::map<unsigned short, AmountValue>::iterator it;
	if (in_Type == 0)
	{
		it = outer->second.begin();
		while (it != outer->second.end())
		{
			NotifyStatusAmount(it->first, -it->second.resetAmount);
			it = outer->second.erase(it);
		}
		m_statusEffInfo.erase(outer);
	}
	else
	{
		it = outer->second.find(in_Type);
		if (it != outer->second.end())
		{
			NotifyStatusAmount(it->first, -it->second.resetAmount);
			outer->second.erase(it);
		}
		if (outer->second.empty())
			m_statusEffInfo.erase(outer);
	}
}

// takes back the amounts that ran out
// OFFSET: 0x0056D55E
// FUNCTION: fn_07606
void CActor::ProcessStatusAmount()
{
	std::map<int, std::map<unsigned short, AmountValue> >::iterator outer = m_statusEffInfo.begin();
	while (outer != m_statusEffInfo.end())
	{
		std::map<unsigned short, AmountValue>::iterator it = outer->second.begin();
		while (it != outer->second.end())
		{
			if (it->second.time != 9999 && it->second.time < timeGetTime())
			{
				NotifyStatusAmount(it->first, -it->second.resetAmount);
				it = outer->second.erase(it);
			}
			else
				++it;
		}
		if (outer->second.empty())
			outer = m_statusEffInfo.erase(outer);
		else
			++outer;
	}
}

// ticks every effective state: the ones that ran out end, the others run their check
// OFFSET: 0x0056D40E
// FUNCTION: fn_07604
void CActor::ProcessAllEffective()
{
	unsigned long now = timeGetTime();
	std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.begin();
	while (it != m_effectiveList.end())
	{
		EFFECTIVE_INFO& info = it->second;
		if (info.val[0] == 0)
		{
			it = m_effectiveList.erase(it);
		}
		else
		{
			int groundX = 0;
			bool groundFlag = false;
			if (info.time != 9999 && now > info.time)
				ResetEffective(it->first, 0);
			else if (info.time == 9999 && IsGroundEffective(it->first, groundX, groundFlag))
				ProcessGroundEffective(it->first, groundX, groundFlag);
			else
				ProcessCheckEffective(it->first, &info);
			++it;
		}
	}
}

// OFFSET: 0x0056D4DA
// FUNCTION: fn_07605
void CActor::ProcessCheckEffective(int in_Efst, EFFECTIVE_INFO* in_pInfo)
{
	if (in_Efst != EFST_RG_CCONFINE_M)
	{
		if (in_Efst != EFST_ELECTRICSHOCKER)
		{
			EStateTypeInfoMgr::GetObj()->Process(in_Efst, this, in_pInfo);
		}
		else
		{
			ProcessEffective_ELECTRICSHOCKER();
		}
	}
	else
	{
		CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(in_pInfo->val[1]);
		if (target == NULL)
		{
		ResetEffective(EFST_RG_CCONFINE_M, 0);
		}
		else if (!IsMyArea(target, 2))
		{
			ResetEffective(EFST_RG_CCONFINE_M, 0);
			target->ResetEffective(EFST_RG_CCONFINE_S, 0);
		}
	}
}

// the attacker's property bonus against this actor's property (the zone script's table), plus the
// bonus of the ground skill (Volcano, Deluge, Violent Gale) this actor stands in.
// OFFSET: 0x0056CB2C
// FUNCTION: fn_07587
int CActor::GetPlusPropertyDamage(CCharacter* attacker, int property, int value)
{
	if (attacker == NULL)
		return 0;
	int attackerProperty;
	attacker->GetParameterValue(VAR_CURRENTSTATE, attackerProperty);
	int plus = g_zoneScript.GetAttackPlusPower(attackerProperty, property, value);
	return plus + GetModifyAttackPowerByEffective_Variation(attacker, property, value);
}

// The bonus percent (the skill's message 8) of the ground skill under this actor whose element matches the property
// (property % 10: 3 fire, 1 water, 4 wind); EFST_SPECIALZONE's bits say which skill it stands in.
// OFFSET: 0x0056CA26
// FUNCTION: fn_07586
int CActor::GetModifyAttackPowerByEffective_Variation(CCharacter* attacker, int property, int value)
{
	int percent = 0;
	const int zone = GetEffective(EFST_SPECIALZONE, 0);
	if (zone != 0) {
		int xPos, yPos;
		GetParameterValue(VAR_CURXPOS, xPos);
		GetParameterValue(VAR_CURYPOS, yPos);
		CSkill* skill = InstanceCCharacterMgr()->GetSkill(xPos, yPos, m_mapRes);
		if (skill == NULL)
			ResetEffective(EFST_SPECIALZONE, 0);
		else if ((zone & 1) && property % 10 == 3) {
			if (skill->GetSKID() == SKID_SA_VOLCANO)
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VOLCANO, SM_GET_PLUSATTPOWER, skill->m_level, 0, 0, MSGpar::CVar());
		} else if ((zone & 2) && property % 10 == 1) {
			if (skill->GetSKID() == SKID_SA_DELUGE)
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_DELUGE, SM_GET_PLUSATTPOWER, skill->m_level, 0, 0, MSGpar::CVar());
		} else if ((zone & 4) && property % 10 == 4) {
			if (skill->GetSKID() == SKID_SA_VIOLENTGALE)
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VIOLENTGALE, SM_GET_PLUSATTPOWER, skill->m_level, 0, 0, MSGpar::CVar());
		}
	}
	return percent * value / 100;
}


// LTCG: this in esi, index in edi, &time in edx.
// OFFSET: 0x0056DF2F
// FUNCTION: fn_07623
bool CActor::SetEffectiveCheckup(int index, int& time, int& val1, int& val2, int& val3)
{
	if (time == 0)
		return false;

	switch (index)
	{
	case EFST_TARGET_BLOOD:
		if (GetEffective(EFST_TARGET_BLOOD, 0))
			return false;
		break;
	case EFST_PROVOKE:
	case EFST_QUAGMIRE:
	case EFST_DEC_AGI:
	case EFST_JOINTBEAT:
		if (GetEffective(EFST_REFRESH, 0))
			return false;
		break;
	case EFST_CRITICALWOUND:
		if (GetEffective(EFST_CRITICALWOUND, 0))
			ResetEffective(EFST_CRITICALWOUND, 0);
		break;
	case EFST_GIANTGROWTH:
	case EFST_VITALITYACTIVATION:
	case EFST_FIGHTINGSPIRIT:
	case EFST_ABUNDANCE:
		if (GetEffective(index, 0))
			ResetEffective(index, 0);
		break;
	case EFST_ELECTRICSHOCKER:
		val3 = 0;
		val2 = 0;
		break;
	default:
	{
		if (!EStateTypeInfoMgr::GetObj()->SetCheckup(index, this, time, val1, val2, val3))
			return false;
		ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(index);
		if (estate == NULL)
			break;
		if (estate->IsExistScript())
		{
			int current = GetEffective(index, 0);
			if (current > val1)
				return false;
			if (current != 0)
				EStateTypeInfoMgr::GetObj()->RunScript(GetAccountID(), 4, index);
		}
		if (estate->IsGC_POISON())
		{
			if (GetEffective(EFST_INSPIRATION, 0))
				return false;
			ResetAllEffective(7);
		}
		break;
	}
	}
	return true;
}

// LTCG: this in esi, val1 in ecx.
// OFFSET: 0x0056E0B7
// FUNCTION: fn_07624
void CActor::SetEffectiveComplete(int index, int time, int val1, int val2, int val3)
{
	switch (index)
	{
	case EFST_ASSUMPTIO:
		ResetEffective(EFST_KAITE, 0);  // ASB7: 0x56e189: no longer 19 and 49
		SetOnShowEFST(0x800);
		break;
	case EFST_MOVESLOW_POTION:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_RG_CCONFINE_M:
		SetEffective(EFST_DISABLEMOVE, time, 1, 0, 0, 0);
		OnChangeStatusAmount(SKID_RG_CLOSECONFINE, VAR_BASICAVOIDANCE, time, 10);
		if (GetType() != PC_TYPE)
			OnShowEffect(604);
		break;
	case EFST_CRITICALWOUND:
		m_charBuff2.m_heal.hp_modifyPercent -= val1;
		break;
	case EFST_GIANTGROWTH:
		OnChangeStatusAmount(SKID_RK_GIANTGROWTH, VAR_STR, time, 30);
		break;
	default:
		EStateTypeInfoMgr::GetObj()->SetComplete(index, this, time, val1, val2, val3);
		break;
	}
}

// LTCG: this is passed on the stack.
bool CActor::ResetEffectiveCheckup(int index, int defaultValue, EFFECTIVE_INFO* info)
{
	return EStateTypeInfoMgr::GetObj()->ResetCheckup(index, this, defaultValue, info) ? true : false;
}

// LTCG: this in esi, old1 in edi.
// OFFSET: 0x0056DBA4
// FUNCTION: fn_07617
void CActor::ResetEffectiveComplete(int index, int old1, int old2, int old3)
{
	switch (index)
	{
	case EFST_ASSUMPTIO:
		if (GetEffective(EFST_ASSUMPTIO2, 0) == 0)
			SetOffShowEFST(0x800);
		break;
	case EFST_MOVESLOW_POTION:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_RG_CCONFINE_M:
		ResetStatusAmount(SKID_RG_CLOSECONFINE, 0);
		ResetEffective(EFST_DISABLEMOVE, 0);
		if (GetType() != PC_TYPE)
			OnShowEffect(605);
		break;
	case EFST_CRITICALWOUND:
		m_charBuff2.m_heal.hp_modifyPercent += old1;
		break;
	case EFST_GIANTGROWTH:
		ResetStatusAmount(SKID_RK_GIANTGROWTH, 0);
		break;
	default:
		EStateTypeInfoMgr::GetObj()->ResetComplete(index, this, old1, old2, old3);
		break;
	}
}
