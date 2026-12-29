// EStateTypeInfo3rd1_blreo.obj: the Warlock's effect states (base build PDB): Frost Misty, the spell book's preserved
// spells (Freeze SP drains SP every ten seconds while any is kept) and the five summoned spheres (each a task taking SP
// every second; the state ends when the SP runs out).
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo3rd1_blreo.h"
#include "ESTATE_FROSTMISTY.h"
#include "ESTATE_SPELLBOOK.h"
#include "Actor.h"
#include "NPC.h"
#include "ActorScheduler.h"
#include "CSKCastingApplyObjMgr.h"
#include "SKcastingTMvar.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>

using SKcastingTMvarStuff::CIdentity;

std::vector<int> ESTATE_SPELLBOOK::m_EFSTs;

// OFFSET: 0x005AC5D9
// FUNCTION: fn_09417
bool ESTATE_FROSTMISTY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_INSPIRATION, 0))
		return false;
	if (in_cpActor->GetEffective(EFST_KINGS_GRACE, 0))  // ASB6 0x55be92
		return false;
	int value = 0;
	in_cpActor->GetParameterValue(VAR_CLASS, value);
	if (value == 1)
		return false;
	if (in_cpActor->GetEffective(EFST_WARMER, 0))
		return false;
	return true;
}

// OFFSET: 0x005AC717
// FUNCTION: fn_09420
void ESTATE_FROSTMISTY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.SetDEFPercentInfo(2203, in_Time + 1000, -30);
		CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity,
			CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), 500));
		in_cpActor->FixedSKcastingTMPropertyPermillAdd(item);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->SetDEFPercentInfo(2203, in_Time + 1000, -10);
	}
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// OFFSET: 0x005AC3E7
// FUNCTION: fn_09410
void ESTATE_FROSTMISTY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		((CPC*)in_cpActor)->m_pcBattle.ResetDEFPercentInfo(2203);
		in_cpActor->FixedSKcastingTMPropertyPermillRemove(CIdentity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID));
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		((CNPC*)in_cpActor)->ResetDEFPercentInfo(2203);
	}
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->UpdateParameterValue(VAR_ASPD, 0);
}

// the target's two parameters (0x24, 0x22) shorten a 30 s base, 10 s at least
// OFFSET: 0x005AC249
// FUNCTION: fn_09405
int ESTATE_FROSTMISTY::GetDefaultLifeTM(CCharacter* in_cpCharacter)
{
	int resist2 = 0;
	int resist1 = 0;
	in_cpCharacter->GetParameterValue(VAR_STANDARD_DEX, resist1);
	in_cpCharacter->GetParameterValue(VAR_STANDARD_VIT, resist2);
	int lifeTM = 10000;
	int bonus = (30 - (resist2 + resist1) / 20) * 1000;
	if (bonus > 0)
		lifeTM += bonus;
	return lifeTM;
}

// OFFSET: 0x005AC204
// FUNCTION: fn_09404
void ESTATE_SPELLBOOK::GetCurPreservationSK(CActor* in_cpActor, int& out_EfstID, int& out_SPAmount)
{
	out_EfstID = 0;
	out_SPAmount = 0;
	for (std::vector<int>::iterator iter = m_EFSTs.begin(); iter != m_EFSTs.end(); ++iter)
	{
		int amount = in_cpActor->GetEffective(*iter, 2);
		if (amount != 0)
			out_SPAmount += amount;
		else
			out_EfstID = *iter;
	}
}

// OFFSET: 0x005AC3B0
// FUNCTION: fn_09408
void ESTATE_SPELLBOOK::ResetAllPreservationSK(CActor* in_cpActor)
{
	for (std::vector<int>::iterator iter = m_EFSTs.begin(); iter != m_EFSTs.end(); ++iter)
		in_cpActor->UpdateEffectiveTime(*iter, 0);
}

// OFFSET: 0x005AC29E
// FUNCTION: fn_09406
int ESTATE_SPELLBOOK::GetRandomPreservationSKEfstID(CActor* in_cpActor)
{
	std::vector<int> list;
	for (std::vector<int>::iterator iter = m_EFSTs.begin(); iter != m_EFSTs.end(); ++iter)
	{
		if (in_cpActor->GetEffective(*iter, 0))
			list.push_back(*iter);
	}
	return list.empty() ? 0 : list[(unsigned int)GetServerRandom(0, 20000) % list.size()];
}

namespace
{
class CTask_FREEZE_SP : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int SPAmount = 0;
		int efstID;
		ESTATE_SPELLBOOK::GetCurPreservationSK(in_cpActor, efstID, SPAmount);
		if (SPAmount > 0)
		{
			in_cpActor->UpdateParameterValue(VAR_SP, -SPAmount);
			int sp = 0;
			in_cpActor->GetParameterValue(VAR_SP, sp);
			if (sp <= 0)
				ESTATE_SPELLBOOK::ResetAllPreservationSK(in_cpActor);
		}
		m_Time += 10000;
		return false;
	}
	CTask_FREEZE_SP() : CTask(19, timeGetTime())
	{
		m_Time = timeGetTime() + 10000;
	}
	virtual ~CTask_FREEZE_SP() {}
};

// a summoned sphere: takes its SP every second, ends its state when the SP is not there
class CTask_WL_SUMMON : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp < m_SP)
		{
			in_cpActor->UpdateEffectiveTime(m_EfstID, 0);
			return true;
		}
		in_cpActor->ReduceSPByUseSkill(m_SP);
		m_Time += 1000;
		return false;
	}
	CTask_WL_SUMMON(int in_Identity, int in_EfstID, int in_SP) : CTask(in_Identity, timeGetTime())
	{
		m_SP = in_SP;
		m_EfstID = in_EfstID;
		m_Time = timeGetTime() + 1000;
	}
	virtual ~CTask_WL_SUMMON() {}
private:
	int m_SP;  // +0xc
	int m_EfstID;  // +0x10
};

class CTask_WL_SUMMON1 : public CTask_WL_SUMMON
{
public:
	CTask_WL_SUMMON1(int in_SP) : CTask_WL_SUMMON(30, EFST_SUMMON1, in_SP) {}
	virtual ~CTask_WL_SUMMON1() {}
};

class CTask_WL_SUMMON2 : public CTask_WL_SUMMON
{
public:
	CTask_WL_SUMMON2(int in_SP) : CTask_WL_SUMMON(31, EFST_SUMMON2, in_SP) {}
	virtual ~CTask_WL_SUMMON2() {}
};

class CTask_WL_SUMMON3 : public CTask_WL_SUMMON
{
public:
	CTask_WL_SUMMON3(int in_SP) : CTask_WL_SUMMON(32, EFST_SUMMON3, in_SP) {}
	virtual ~CTask_WL_SUMMON3() {}
};

class CTask_WL_SUMMON4 : public CTask_WL_SUMMON
{
public:
	CTask_WL_SUMMON4(int in_SP) : CTask_WL_SUMMON(33, EFST_SUMMON4, in_SP) {}
	virtual ~CTask_WL_SUMMON4() {}
};

class CTask_WL_SUMMON5 : public CTask_WL_SUMMON
{
public:
	CTask_WL_SUMMON5(int in_SP) : CTask_WL_SUMMON(34, EFST_SUMMON5, in_SP) {}
	virtual ~CTask_WL_SUMMON5() {}
};
}

// OFFSET: 0x005AC686
// FUNCTION: fn_09419
void ESTATE_FREEZE_SP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new (std::nothrow) CTask_FREEZE_SP));
}

// OFFSET: 0x005AC3D6
// FUNCTION: fn_09409
void ESTATE_FREEZE_SP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(19);
}

// Val2's bits 6..9: the SP each sphere takes per second
// OFFSET: 0x005AC84D
// FUNCTION: fn_09421
void ESTATE_SUMMON1::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_WL_SUMMON1(((unsigned int)in_Val1 >> 6) & 0xf)));
}

// OFFSET: 0x005AC47A
// FUNCTION: fn_09411
void ESTATE_SUMMON1::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(30);
}

// OFFSET: 0x005AC8D2
// FUNCTION: fn_09422
void ESTATE_SUMMON2::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_WL_SUMMON2(((unsigned int)in_Val1 >> 6) & 0xf)));
}

// OFFSET: 0x005AC48B
// FUNCTION: fn_09412
void ESTATE_SUMMON2::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(31);
}

// OFFSET: 0x005AC957
// FUNCTION: fn_09423
void ESTATE_SUMMON3::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_WL_SUMMON3(((unsigned int)in_Val1 >> 6) & 0xf)));
}

// OFFSET: 0x005AC49C
// FUNCTION: fn_09413
void ESTATE_SUMMON3::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(32);
}

// OFFSET: 0x005AC9DC
// FUNCTION: fn_09424
void ESTATE_SUMMON4::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_WL_SUMMON4(((unsigned int)in_Val1 >> 6) & 0xf)));
}

// OFFSET: 0x005AC4AD
// FUNCTION: fn_09414
void ESTATE_SUMMON4::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(33);
}

// OFFSET: 0x005ACA61
// FUNCTION: fn_09425
void ESTATE_SUMMON5::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
		new (std::nothrow) CTask_WL_SUMMON5(((unsigned int)in_Val1 >> 6) & 0xf)));
}

// OFFSET: 0x005AC4BE
// FUNCTION: fn_09415
void ESTATE_SUMMON5::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(34);
}
