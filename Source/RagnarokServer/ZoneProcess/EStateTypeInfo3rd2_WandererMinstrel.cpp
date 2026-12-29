// EStateTypeInfo3rd2_WandererMinstrel.obj: the Wanderer's and Minstrel's song effect states (base build PDB). Deep
// Sleep and Melody of Sink run a task on the actor (a class in an anonymous namespace).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo3rd2_WandererMinstrel.h"
#include "PC3rd2_WandererMinstrel.h"
#include "Actor.h"
#include "ActorScheduler.h"
#include "CSKCastingApplyObjMgr.h"
#include "PCStuff.h"
#include "SKcastingTMvar.h"
#include "SkillID.h"
#include "ZoneProcessStuff.h"
#include <mmsystem.h>
#include <new>

short GetThirdJobGroup(short job);

// CPC's job (+0x870), not declared in PC.h yet
#define AEGIS_WM_JOB(actor) ((unsigned short)((CPC*)(actor))->m_characterInfo.job)

namespace
{
class CTask_HANDICAPSTATE_DEEP_SLEEP : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->UpdateParameterValue(VAR_HP, (int)(maxHP * 0.03));
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_SP, (int)(maxSP * 0.03));
		m_Time += 2000;
		return false;
	}
	CTask_HANDICAPSTATE_DEEP_SLEEP() : CTask(4, timeGetTime())
	{
		m_Time = timeGetTime() + 2000;
	}
	virtual ~CTask_HANDICAPSTATE_DEEP_SLEEP() {}
};

class CTask_MELODYOFSINK : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		in_cpActor->UpdateParameterValue(VAR_SP, -(int)(maxSP * (m_Percent / 100.0)));
		m_Time += 1000;
		return false;
	}
	CTask_MELODYOFSINK(int in_Percent) : CTask(86, timeGetTime()), m_Percent(in_Percent)
	{
	}
	virtual ~CTask_MELODYOFSINK() {}
private:
	int m_Percent;
};
}

// OFFSET: 0x005B4005
// FUNCTION: fn_09717
void ESTATE_MOONLIT_SERENADE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(SKID_WA_MOONLIT_SERENADE, in_Val2);
}

// OFFSET: 0x005B39F1
// FUNCTION: fn_09706
void ESTATE_MOONLIT_SERENADE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(SKID_WA_MOONLIT_SERENADE);
}

// OFFSET: 0x005B4022
// FUNCTION: fn_09718
void ESTATE_RUSH_WINDMILL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Set(SKID_MI_RUSH_WINDMILL, in_Val2);
}

// OFFSET: 0x005B3A0B
// FUNCTION: fn_09707
void ESTATE_RUSH_WINDMILL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarshistory_ItemATK_Amount.Reset(SKID_MI_RUSH_WINDMILL);
}

// OFFSET: 0x005B3A5F
// FUNCTION: fn_09709
bool ESTATE_HANDICAPSTATE_DEEP_SLEEP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1 || value == 2 || value == 4)
		return false;
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0))
		return false;
	in_cpActor->ResetAllEffective(IsWANDERERandMINSTRELoverlapDeny());
	return true;
}

// OFFSET: 0x005B3E15
// FUNCTION: fn_09714
void ESTATE_HANDICAPSTATE_DEEP_SLEEP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_ChatBlock();
	if (in_cpActor->GetType() != NPC_MOB_TYPE)
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_HANDICAPSTATE_DEEP_SLEEP));
}

// OFFSET: 0x005B398A
// FUNCTION: fn_09703
void ESTATE_HANDICAPSTATE_DEEP_SLEEP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ValidTest_MoveBlock();
	in_cpActor->ValidTest_MeleeAtkBlock();
	in_cpActor->ValidTest_SkillUseBlock();
	in_cpActor->ValidTest_ChatBlock();
	in_cpActor->DeleteSchedule(4);
}

// OFFSET: 0x005B3D00
// FUNCTION: fn_09713
void ESTATE_GLOOMYDAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int flee = PAR_SEGREATE_INT_HIGH(in_Val2);
	in_cpActor->OnChangeStatusAmount(SKID_WM_GLOOMYDAY, VAR_BASICAVOIDANCE, 9999, -flee);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	const bool bSpeed = GetServerRandom(0, 20000) % 100 < in_Val1;
	if (bSpeed)
		in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(SKID_WM_GLOOMYDAY, 50);
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	if (bSpeed)
	{
		const int state = in_cpActor->GetEffectState();
		if (state & 0x20)
			in_cpActor->ResetEffectState(EFFECTSTATE_CHICKEN);
		else if (DragonStuff::IsMount(state, DragonStuff::KINDMASK_ALL))
			DragonStuff::Dismount(static_cast<CPC*>(in_cpActor));
	}
	const int percent = PAR_SEGREATE_INT_LOW(in_Val2);
	CPCBattle& battle = static_cast<CPC*>(in_cpActor)->m_pcBattle;
	battle.SetDamagePercent_SKID(SKID_KN_BRANDISHSPEAR, percent, 1);
	battle.SetDamagePercent_SKID(SKID_LK_SPIRALPIERCE, percent, 1);
	battle.SetDamagePercent_SKID(SKID_RK_HUNDREDSPEAR, percent, 1);
	battle.SetDamagePercent_SKID(SKID_CR_SHIELDCHARGE, percent, 1);
	battle.SetDamagePercent_SKID(SKID_CR_SHIELDBOOMERANG, percent, 1);
	battle.SetDamagePercent_SKID(SKID_PA_SHIELDCHAIN, percent, 1);
}

// OFFSET: 0x005B38E1
// FUNCTION: fn_09702
void ESTATE_GLOOMYDAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(SKID_WM_GLOOMYDAY);
	in_cpActor->ResetStatusAmount(SKID_WM_GLOOMYDAY, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	int percent = PAR_SEGREATE_INT_LOW(in_Val2);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_KN_BRANDISHSPEAR, -percent, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_LK_SPIRALPIERCE, -percent, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_RK_HUNDREDSPEAR, -percent, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_CR_SHIELDCHARGE, -percent, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_CR_SHIELDBOOMERANG, -percent, 1);
	static_cast<CPC*>(in_cpActor)->m_pcBattle.SetDamagePercent_SKID(SKID_PA_SHIELDCHAIN, -percent, 1);
}

// OFFSET: 0x005B3B2A
// FUNCTION: fn_09711
void ESTATE_DANCE_WITH_WUG::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int count = PAR_SEGREATE_INT_HIGH(in_Val2);
	const int castPercent = PAR_SEGREATE_INT_LOW(in_Val2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		const int group = GetThirdJobGroup(AEGIS_WM_JOB(in_cpActor));
		if (group == JT_RANGER || group == JT_WANDERER || group == JT_MINSTREL)
			in_cpActor->m_fvarshistory_ItemATK_Amount.Set(SKID_WM_DANCE_WITH_WUG, (count > 7 ? 7 : count) * in_Val1 * 2);
	}
	{
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(
			SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID),
			CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), castPercent * -10));
		in_cpActor->FixedSKcastingTMPropertyPermillAdd(item);
	}
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005B37FD
// FUNCTION: fn_09700
void ESTATE_DANCE_WITH_WUG::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	const int count = PAR_SEGREATE_INT_HIGH(in_Val2);  // asked and not used (0x5b380e)
	(void)count;
	if (in_cpActor->GetType() == PC_TYPE)
	{
		const int group = GetThirdJobGroup(AEGIS_WM_JOB(in_cpActor));
		if (group == JT_RANGER || group == JT_WANDERER || group == JT_MINSTREL)
			in_cpActor->m_fvarshistory_ItemATK_Amount.Reset(SKID_WM_DANCE_WITH_WUG);
	}
	in_cpActor->FixedSKcastingTMPropertyPermillRemove(SKcastingTMvarStuff::CIdentity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID));
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005B3F5E
// FUNCTION: fn_09716
void ESTATE_MELODYOFSINK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_MELODYOFSINK(in_Val2)));
	in_cpActor->OnChangeStatusAmount(SKID_WM_MELODYOFSINK, VAR_INT, 9999, -in_Val3);
}

// OFFSET: 0x005B39D1
// FUNCTION: fn_09705
void ESTATE_MELODYOFSINK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(86);
	in_cpActor->ResetStatusAmount(SKID_WM_MELODYOFSINK, 0);
}

// OFFSET: 0x005B3AD4
// FUNCTION: fn_09710
void ESTATE_BEYOND_OF_WARCRY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	const int amount = in_Val1 * in_Val3;
	in_cpActor->OnChangeStatusAmount(SKID_WM_BEYOND_OF_WARCRY, VAR_STR, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_WM_BEYOND_OF_WARCRY, VAR_CRITICALSUCCESSVALUE, 9999, amount * 10);
}

// OFFSET: 0x005B37D2
// FUNCTION: fn_09699
void ESTATE_BEYOND_OF_WARCRY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	in_cpActor->ResetStatusAmount(SKID_WM_BEYOND_OF_WARCRY, 0);
}

// OFFSET: 0x005B3ED2
// FUNCTION: fn_09715
void ESTATE_HARMONIZE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int amount = -in_Val2;
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_STR, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_AGI, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_VIT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_INT, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_DEX, 9999, amount);
	in_cpActor->OnChangeStatusAmount(SKID_MI_HARMONIZE, VAR_LUK, 9999, amount);
}

// OFFSET: 0x005B39BB
// FUNCTION: fn_09704
void ESTATE_HARMONIZE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_MI_HARMONIZE, 0);
}
