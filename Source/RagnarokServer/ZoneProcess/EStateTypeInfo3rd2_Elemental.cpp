// EStateTypeInfo3rd2_Elemental.obj: the Sorcerer's elementals' effect states (base build PDB). An elemental's passive
// and defensive skills start a task that costs the elemental SP every few seconds and give its owner the matching
// _OPTION state; the _OPTION states change the owner's factors (auto spells, property tolerance, casting time).
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "EStateTypeInfo3rd2_Elemental.h"
#include "EStateTypeInfoAll.h"
#include "EStateTypeInfoUpperExtended_Kagerou_Oboro.h"
#include "EStateTypeInfoCommon.h"
#include "Actor.h"
#include "NPC.h"
#include "NPCElemental.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "CSKCastingApplyObjMgr.h"
#include "SKILLATTACK_MSG.h"
#include "SKcastingTMvar.h"
#include "SkillTypeInfo.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneProcessStuff.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>
#include <vector>

using SKcastingTMvarStuff::CIdentity;

// CNpcElemental's members not declared in NPCElemental.h yet: its element (+0x864) and level (+0x868)
// CActor's map<int,int> at +0x388 (not declared in Actor.h yet)

namespace SkillStuff
{
struct Operation_BT { virtual void operator()(CActor*) const = 0; };
const std::vector<CActor*> GetNeighborActorList(CMapRes* in_cpMapRes, int in_xPos, int in_yPos, int in_Range);
// name ours: Gravity's code walks the list that GetNeighborActorList returns in an inlined helper
inline void ForEachActor(const std::vector<CActor*>& in_List, const Operation_BT& in_Operation)
{
	for (std::vector<CActor*>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		in_Operation(*iter);
}
}

// the INDHISTORYvar index the elementals' property changes use
static const int AEGIS_EL_CHANGE_PROPERTY_IND = 2449;

// OFFSET: 0x00585DC7
// FUNCTION: fn_08256
void ESTATE_WATER_BARRIER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = static_cast<CPC*>(in_cpActor)->m_pcBattle;
		battle.SetDEFPercentInfo(8406, 9999, 30);
		battle.SetMDEFPercentInfo(8406, 9999, 20);
		battle.SetATKPercentInfo(8406, 9999, -30);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		CNPC* npc = static_cast<CNPC*>(in_cpActor);
		npc->SetDEFPercentInfo(8406, 9999, 30);
		npc->SetMDEFPercentInfo(8406, 9999, 20);
		npc->SetATKPercentInfo(8406, 9999, -30);
	}
	in_cpActor->OnChangeStatusAmount(SKID_EL_WATER_BARRIER, VAR_BASICAVOIDANCE, 9999, -30);
}

// OFFSET: 0x0058437A
// FUNCTION: fn_08204
void ESTATE_WATER_BARRIER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == PC_TYPE)
	{
		CPCBattle& battle = static_cast<CPC*>(in_cpActor)->m_pcBattle;
		battle.ResetDEFPercentInfo(8406);
		battle.ResetMDEFPercentInfo(8406);
		battle.ResetATKPercentInfo(8406);
	}
	else if (in_cpActor->GetType() == NPC_MOB_TYPE)
	{
		CNPC* npc = static_cast<CNPC*>(in_cpActor);
		npc->ResetDEFPercentInfo(8406);
		npc->ResetMDEFPercentInfo(8406);
		npc->ResetATKPercentInfo(8406);
	}
	in_cpActor->ResetStatusAmount(SKID_EL_WATER_BARRIER, 0);
}

// OFFSET: 0x00586552
// FUNCTION: fn_08267
void ESTATE_ZEPHYR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->OnChangeStatusAmount(SKID_EL_ZEPHYR, VAR_BASICAVOIDANCE, 9999, 25);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->mfvarb_RNG_Physics_ATKED_Cancel.Set(8409);
	in_cpActor->mfvarb_Skill_ATKED_Cancel.Set(8409);
	in_cpActor->mfvarm_Melee_Physics_ATKED_Cancel_Percent.Set(8409, in_Val2);
	in_cpActor->mfvarm_Magic_ATKED_Cancel_Percent.Set(8409, in_Val2);
}

// OFFSET: 0x0058471A
// FUNCTION: fn_08215
void ESTATE_ZEPHYR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->ResetStatusAmount(SKID_EL_ZEPHYR, 0);
	in_cpActor->UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
	in_cpActor->mfvarb_RNG_Physics_ATKED_Cancel.Reset(8409);
	in_cpActor->mfvarb_Skill_ATKED_Cancel.Reset(8409);
	in_cpActor->mfvarm_Melee_Physics_ATKED_Cancel_Percent.Reset(8409);
	in_cpActor->mfvarm_Magic_ATKED_Cancel_Percent.Reset(8409);
}

// OFFSET: 0x005855D8
// FUNCTION: fn_08241
void ESTATE_POWER_OF_GAIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_HEALTH_BLOODING_Cancel.Set(8412);
	in_cpActor->m_fvarb_BODYSTATE_STONECURSE_Cancel.Set(8412);
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, 20);
	in_cpActor->m_fvars_Item_DEF_INC_Amount.Set(8412, 100);
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(8412, (in_Val2));  // ASB6 0x52d015
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x00583E5D
// FUNCTION: fn_08189
void ESTATE_POWER_OF_GAIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarb_HEALTH_BLOODING_Cancel.Reset(8412);
	in_cpActor->m_fvarb_BODYSTATE_STONECURSE_Cancel.Reset(8412);
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -20);
	// the base build calls BOOLvar::Reset here: the ICF name of SUMvar's identical Reset
	reinterpret_cast<FactorVAR::BOOLvar&>(in_cpActor->m_fvars_Item_DEF_INC_Amount).Reset(8412);
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(8412);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

namespace
{
class CTask_EL_WAIT : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582A03
	// FUNCTION: fn_08134
	virtual bool operator()(CActor* in_cpActor)
	{
		int maxHP = 0;
		int maxSP = 0;
		in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
		in_cpActor->GetParameterValue(VAR_MAXSP, maxSP);
		int percent = 2;
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
		{
			const int element = (static_cast<CNpcElemental*>(in_cpActor)->m_Kind);
			if (element == 1)
			{
				if (in_cpActor->GetEffective(EFST_FIRE_INSIGNIA, 0) == 1)
					percent = 4;
			}
			else if (element == 2)
			{
				if (in_cpActor->GetEffective(EFST_WATER_INSIGNIA, 0) == 1)
					percent = 4;
			}
			else if (element == 3)
			{
				if (in_cpActor->GetEffective(EFST_WIND_INSIGNIA, 0) == 1)
					percent = 4;
			}
			else if (element == 4)
			{
				if (in_cpActor->GetEffective(EFST_EARTH_INSIGNIA, 0) == 1)
					percent = 4;
			}
		}
		const double rate = percent / 100.0;
		const int hpUp = (int)(maxHP * rate);
		int hp = 0;
		in_cpActor->GetParameterValue(VAR_HP, hp);
		if (hp != maxHP)
			in_cpActor->UpdateParameterValue(202, hpUp);
		in_cpActor->UpdateParameterValue(203, (int)(maxSP * rate));
		m_Time += 3000;
		return false;
	}
	CTask_EL_WAIT() : CTask(48, timeGetTime()) {}
	virtual ~CTask_EL_WAIT() {}
};

class CTask_EL_COST : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005825E9
	// FUNCTION: fn_08123
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->GetType() == PC_TYPE)
		{
			if (static_cast<CPC*>(in_cpActor)->m_Elemental.GetAID() == 0)
			{
				in_cpActor->UpdateEffectiveTime(EFST_EL_COST, 0);
				return true;
			}
			int sp = 0;
			in_cpActor->GetParameterValue(VAR_SP, sp);
			if (sp < m_ReduceSPAmount)
			{
				in_cpActor->UpdateEffectiveTime(EFST_EL_COST, 0);
				return true;
			}
			in_cpActor->UpdateParameterValue(VAR_SP, -m_ReduceSPAmount);
		}
		m_Time += 10000;
		return false;
	}
	CTask_EL_COST(const int in_ReduceSPAmount) : CTask(49, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount)
	{
		m_Time = timeGetTime() + 10000;
	}
	virtual ~CTask_EL_COST() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_PYROTECHNIC : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x0058282D
	// FUNCTION: fn_08129
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_PYROTECHNIC, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_PYROTECHNIC(const int in_ReduceSPAmount) : CTask(50, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_PYROTECHNIC() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_HEATER : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582771
	// FUNCTION: fn_08127
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_HEATER, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_HEATER(const int in_ReduceSPAmount) : CTask(51, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_HEATER() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_TROPIC : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582947
	// FUNCTION: fn_08132
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_TROPIC, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_TROPIC(const int in_ReduceSPAmount) : CTask(52, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_TROPIC() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_AQUAPLAY : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582413
	// FUNCTION: fn_08118
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_AQUAPLAY, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_AQUAPLAY(const int in_ReduceSPAmount) : CTask(53, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_AQUAPLAY() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_COOLER : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x0058258B
	// FUNCTION: fn_08122
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_COOLER, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_COOLER(const int in_ReduceSPAmount) : CTask(54, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_COOLER() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_CHILLY_AIR : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005824CF
	// FUNCTION: fn_08120
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_CHILLY_AIR, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_CHILLY_AIR(const int in_ReduceSPAmount) : CTask(55, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_CHILLY_AIR() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_GUST : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582713
	// FUNCTION: fn_08126
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_GUST, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_GUST(const int in_ReduceSPAmount) : CTask(56, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_GUST() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_BLAST : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582471
	// FUNCTION: fn_08119
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_BLAST, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_BLAST(const int in_ReduceSPAmount) : CTask(57, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_BLAST() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_WILD_STORM : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_WILD_STORM, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_WILD_STORM(const int in_ReduceSPAmount) : CTask(58, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_WILD_STORM() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_PETROLOGY : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005827CF
	// FUNCTION: fn_08128
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_PETROLOGY, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_PETROLOGY(const int in_ReduceSPAmount) : CTask(59, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_PETROLOGY() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_CURSED_SOIL : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582657
	// FUNCTION: fn_08124
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_CURSED_SOIL, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_CURSED_SOIL(const int in_ReduceSPAmount) : CTask(60, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_CURSED_SOIL() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_UPHEAVAL : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005829A5
	// FUNCTION: fn_08133
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_UPHEAVAL, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 10000;
		return false;
	}
	CTask_EL_UPHEAVAL(const int in_ReduceSPAmount) : CTask(61, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_UPHEAVAL() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_CIRCLE_OF_FIRE : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x0058252D
	// FUNCTION: fn_08121
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_CIRCLE_OF_FIRE, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_CIRCLE_OF_FIRE(const int in_ReduceSPAmount) : CTask(62, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_CIRCLE_OF_FIRE() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_FIRE_CLOAK : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005826B5
	// FUNCTION: fn_08125
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_FIRE_CLOAK, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_FIRE_CLOAK(const int in_ReduceSPAmount) : CTask(63, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_FIRE_CLOAK() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_WATER_SCREEN : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582B87
	// FUNCTION: fn_08136
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_WATER_SCREEN, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_WATER_SCREEN(const int in_ReduceSPAmount) : CTask(64, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_WATER_SCREEN() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_WATER_DROP : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x00582B29
	// FUNCTION: fn_08135
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_WATER_DROP, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_WATER_DROP(const int in_ReduceSPAmount) : CTask(66, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_WATER_DROP() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_WIND_STEP : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_WIND_STEP, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_WIND_STEP(const int in_ReduceSPAmount) : CTask(67, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_WIND_STEP() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_WIND_CURTAIN : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_WIND_CURTAIN, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_WIND_CURTAIN(const int in_ReduceSPAmount) : CTask(68, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_WIND_CURTAIN() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_SOLID_SKIN : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x0058288B
	// FUNCTION: fn_08130
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_SOLID_SKIN, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_SOLID_SKIN(const int in_ReduceSPAmount) : CTask(69, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_SOLID_SKIN() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_EL_STONE_SHIELD : public ActorScheduler::CTask
{
public:
	// OFFSET: 0x005828E9
	// FUNCTION: fn_08131
	virtual bool operator()(CActor* in_cpActor)
	{
		int sp = 0;
		in_cpActor->GetParameterValue(VAR_SP, sp);
		if (sp - m_ReduceSPAmount <= 0)
		{
			in_cpActor->UpdateEffectiveTime(EFST_STONE_SHIELD, 0);
			return true;
		}
		in_cpActor->UpdateParameterValue(203, -m_ReduceSPAmount);
		m_Time += 1000;
		return false;
	}
	CTask_EL_STONE_SHIELD(const int in_ReduceSPAmount) : CTask(70, timeGetTime()), m_ReduceSPAmount(in_ReduceSPAmount) {}
	virtual ~CTask_EL_STONE_SHIELD() {}
private:
	const int m_ReduceSPAmount;
};

class CTask_WATER_SCREEN_OPTION : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		in_cpActor->UpdateParameterValue(VAR_HP, 1000);
		m_Time += 10000;
		return false;
	}
	CTask_WATER_SCREEN_OPTION() : CTask(65, timeGetTime())
	{
		m_Time = timeGetTime() + 10000;
	}
};

// the Circle of Fire's counter attack: every enemy next to the player is hit and pushed back
class CIRCLE_OF_FIRE_OPTIONoperation : public SkillStuff::Operation_BT
{
public:
	CPC* const m_cpPlayer;
	CNpcElemental* const m_cpElemental;
	std::vector<CActor*> m_Targets;
	// OFFSET: 0x005823E2
	// FUNCTION: fn_08117
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->IsTarget(m_cpPlayer, 0) && in_cpActor != m_cpPlayer)
			const_cast<std::vector<CActor*>&>(m_Targets).push_back(in_cpActor);
	}
	// OFFSET: 0x005865C1
	// FUNCTION: fn_08268
	void final(const int in_Level, const int in_xPos, const int in_yPos, const int in_Damage) const
	{
		if (m_Targets.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.actionType = ACTION_SPLASH;
		msg.SKID = SKID_EL_CIRCLE_OF_FIRE;
		msg.m_SKLevel = -1;
		msg.skLevel = in_Level;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		msg.m_HitCount = 1;
		m_cpElemental->Broadcast_ZC_NOTIFY_SKILL2(m_cpPlayer->GetAccountID(), SKID_EL_CIRCLE_OF_FIRE, in_Level);
		for (std::vector<CActor*>::const_iterator iter = m_Targets.begin(); iter != m_Targets.end(); ++iter)
		{
			CActor* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpElemental)->SkillAttack(&msg, in_Damage, 100, 0) == 0)
				continue;
			PosInfo from;
			from.x = in_xPos;
			from.y = in_yPos;
			PosInfo targetPos;
			target->GetParameterValue(VAR_CURXPOS, targetPos.x);
			target->GetParameterValue(VAR_CURYPOS, targetPos.y);
			PosInfo pushed;
			m_cpPlayer->GetPushedPosition(from, targetPos, 3, pushed);  // base: called on the player, not the elemental
			CCharacterMgr::GetObj()->SendMsg(m_cpPlayer, target, CM_KNOCKBACK, pushed.x, pushed.y, 1, MSGpar::CVar());
		}
	}
	CIRCLE_OF_FIRE_OPTIONoperation(CPC* in_cpPlayer, CNpcElemental* in_cpElemental)
		: m_cpPlayer(in_cpPlayer), m_cpElemental(in_cpElemental)
	{
	}
};
} // namespace

// OFFSET: 0x0058506E
// FUNCTION: fn_08232
void ESTATE_EL_WAIT::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WAIT));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
		static_cast<CNpcElemental*>(in_cpActor)->ChangeControlMode(ELEMENTAL_TYPE_WAIT);
}

// OFFSET: 0x00583BE0
// FUNCTION: fn_08180
void ESTATE_EL_WAIT::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(48);
}

// OFFSET: 0x00584F74
// FUNCTION: fn_08228
void ESTATE_EL_COST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_COST(in_Val2)));
}

// OFFSET: 0x00583A31
// FUNCTION: fn_08176
void ESTATE_EL_COST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(49);
	CCharacterMgr::GetObj()->SendMsg(in_cpActor, in_cpActor, CM_ELEMENTAL_DELETE, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x0058504D
// FUNCTION: fn_08231
void ESTATE_EL_PASSIVE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
		static_cast<CNpcElemental*>(in_cpActor)->ChangeControlMode(ELEMENTAL_TYPE_PASSIVE);
}

// OFFSET: 0x00583B18
// FUNCTION: fn_08179
void ESTATE_EL_PASSIVE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateEffectiveTime(EFST_PYROTECHNIC, 0);
	in_cpActor->UpdateEffectiveTime(EFST_HEATER, 0);
	in_cpActor->UpdateEffectiveTime(EFST_TROPIC, 0);
	in_cpActor->UpdateEffectiveTime(EFST_AQUAPLAY, 0);
	in_cpActor->UpdateEffectiveTime(EFST_COOLER, 0);
	in_cpActor->UpdateEffectiveTime(EFST_CHILLY_AIR, 0);
	in_cpActor->UpdateEffectiveTime(EFST_GUST, 0);
	in_cpActor->UpdateEffectiveTime(EFST_BLAST, 0);
	in_cpActor->UpdateEffectiveTime(EFST_WILD_STORM, 0);
	in_cpActor->UpdateEffectiveTime(EFST_PETROLOGY, 0);
	in_cpActor->UpdateEffectiveTime(EFST_CURSED_SOIL, 0);
	in_cpActor->UpdateEffectiveTime(EFST_UPHEAVAL, 0);
	in_cpActor->SetEffective(EFST_EL_WAIT, 9999, 1, 0, 0, 0);
}

// OFFSET: 0x0058563A
// FUNCTION: fn_08242
void ESTATE_PYROTECHNIC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_PYROTECHNIC(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_PYROTECHNIC_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 60, in_Val2 / 3, 0);
	}
}

// OFFSET: 0x00583EBA
// FUNCTION: fn_08190
void ESTATE_PYROTECHNIC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(50);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_PYROTECHNIC_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x005853B9
// FUNCTION: fn_08237
void ESTATE_HEATER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_HEATER(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_HEATER_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 60, in_Val2, 0);
	}
}

// OFFSET: 0x00583D32
// FUNCTION: fn_08185
void ESTATE_HEATER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(51);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_HEATER_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00585A07
// FUNCTION: fn_08252
void ESTATE_TROPIC::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_TROPIC(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_TROPIC_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 60, in_Val2, 0);
	}
}

// OFFSET: 0x00584114
// FUNCTION: fn_08200
void ESTATE_TROPIC::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(52);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_TROPIC_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00584796
// FUNCTION: fn_08217
void ESTATE_AQUAPLAY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_AQUAPLAY(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_AQUAPLAY_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 40, in_Val2, 0);
	}
}

// OFFSET: 0x005835E1
// FUNCTION: fn_08165
void ESTATE_AQUAPLAY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(53);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_AQUAPLAY_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00584D31
// FUNCTION: fn_08224
void ESTATE_COOLER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_COOLER(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_COOLER_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 40, in_Val2, 0);
	}
}

// OFFSET: 0x005838E3
// FUNCTION: fn_08172
void ESTATE_COOLER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(54);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_COOLER_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00584A84
// FUNCTION: fn_08221
void ESTATE_CHILLY_AIR::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_CHILLY_AIR(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_CHILLY_AIR_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 40, in_Val2, 0);
	}
}

// OFFSET: 0x0058375A
// FUNCTION: fn_08169
void ESTATE_CHILLY_AIR::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(55);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_CHILLY_AIR_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x005851F6
// FUNCTION: fn_08235
void ESTATE_GUST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_GUST(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_GUST_OPTION, 9999, 1, 1, in_Val2, 0);
	}
}

// OFFSET: 0x00583C6C
// FUNCTION: fn_08183
void ESTATE_GUST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(56);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_GUST_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x005848A4
// FUNCTION: fn_08219
void ESTATE_BLAST::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_BLAST(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_BLAST_OPTION, 9999, 1, 1, in_Val2, 0);
	}
}

// OFFSET: 0x00583675
// FUNCTION: fn_08167
void ESTATE_BLAST::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(57);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_BLAST_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x005860AD
// FUNCTION: fn_08261
void ESTATE_WILD_STORM::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WILD_STORM(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_WILD_STORM_OPTION, 9999, 1, 1, in_Val2, 0);
	}
}

// OFFSET: 0x005844BF
// FUNCTION: fn_08209
void ESTATE_WILD_STORM::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(58);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_WILD_STORM_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x005854CD
// FUNCTION: fn_08239
void ESTATE_PETROLOGY::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_PETROLOGY(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_PETROLOGY_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 5, in_Val2, 0);
	}
}

// OFFSET: 0x00583DCC
// FUNCTION: fn_08187
void ESTATE_PETROLOGY::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(59);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_PETROLOGY_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00584E44
// FUNCTION: fn_08226
void ESTATE_CURSED_SOIL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_CURSED_SOIL(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_CURSED_SOIL_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 5, in_Val2, 0);
	}
}

// OFFSET: 0x0058397A
// FUNCTION: fn_08174
void ESTATE_CURSED_SOIL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(60);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_CURSED_SOIL_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00585BF0
// FUNCTION: fn_08254
void ESTATE_UPHEAVAL::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_UPHEAVAL(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_UPHEAVAL_OPTION, 9999, 1, (static_cast<CNpcElemental*>(in_cpActor)->m_Scale) * 5, in_Val2, 0);
	}
}

// OFFSET: 0x0058424F
// FUNCTION: fn_08202
void ESTATE_UPHEAVAL::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(61);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_UPHEAVAL_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_PASSIVE, 0);
	}
}

// OFFSET: 0x00584C70
// FUNCTION: fn_08223
void ESTATE_CIRCLE_OF_FIRE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_CIRCLE_OF_FIRE(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_CIRCLE_OF_FIRE_OPTION, 9999, in_Val1, in_Val2, 0, 0);
	}
}

// OFFSET: 0x00583898
// FUNCTION: fn_08171
void ESTATE_CIRCLE_OF_FIRE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(62);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_CIRCLE_OF_FIRE_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x00585108
// FUNCTION: fn_08233
void ESTATE_FIRE_CLOAK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_FIRE_CLOAK(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_FIRE_CLOAK_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x00583BF1
// FUNCTION: fn_08181
void ESTATE_FIRE_CLOAK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(63);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_FIRE_CLOAK_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x00585F54
// FUNCTION: fn_08259
void ESTATE_WATER_SCREEN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WATER_SCREEN(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_WATER_SCREEN_OPTION, 9999, in_cpActor->GetAccountID(), 0, 0, 0);
	}
}

// OFFSET: 0x00584463
// FUNCTION: fn_08207
void ESTATE_WATER_SCREEN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(64);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_WATER_SCREEN_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x00585E66
// FUNCTION: fn_08257
void ESTATE_WATER_DROP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WATER_DROP(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_WATER_DROP_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x005843E8
// FUNCTION: fn_08205
void ESTATE_WATER_DROP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(66);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_WATER_DROP_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x00586439
// FUNCTION: fn_08265
void ESTATE_WIND_STEP::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WIND_STEP(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_WIND_STEP_OPTION, 9999, 1, 50, 0, 0);
	}
}

// OFFSET: 0x005846A8
// FUNCTION: fn_08213
void ESTATE_WIND_STEP::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(67);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_WIND_STEP_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x0058634B
// FUNCTION: fn_08263
void ESTATE_WIND_CURTAIN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_WIND_CURTAIN(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_WIND_CURTAIN_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x0058462D
// FUNCTION: fn_08211
void ESTATE_WIND_CURTAIN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(68);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_WIND_CURTAIN_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x0058579C
// FUNCTION: fn_08246
void ESTATE_SOLID_SKIN::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_SOLID_SKIN(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_SOLID_SKIN_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x00583F88
// FUNCTION: fn_08194
void ESTATE_SOLID_SKIN::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(69);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_SOLID_SKIN_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}

// OFFSET: 0x00585899
// FUNCTION: fn_08248
void ESTATE_STONE_SHIELD::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_EL_STONE_SHIELD(in_Val3)));
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_STONE_SHIELD_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x00584028
// FUNCTION: fn_08196
void ESTATE_STONE_SHIELD::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(70);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_STONE_SHIELD_OPTION, 0);
		in_cpActor->UpdateEffectiveTime(EFST_EL_DEFENSIVE, 0);
	}
}
// ---- the owner's _OPTION states

// OFFSET: 0x00585708
// FUNCTION: fn_08243
void ESTATE_PYROTECHNIC_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(18, in_Val3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(19, in_Val3);
}

// OFFSET: 0x00583F05
// FUNCTION: fn_08191
void ESTATE_PYROTECHNIC_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(18, -in_Val3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(19, -in_Val3);
}

// OFFSET: 0x00585480
// FUNCTION: fn_08238
void ESTATE_HEATER_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2443, in_Val3 / 2);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Set(AEGIS_EL_CHANGE_PROPERTY_IND, 8414, 3);
}

// OFFSET: 0x00583D7D
// FUNCTION: fn_08186
void ESTATE_HEATER_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2443, -(in_Val3 / 2));
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Reset(AEGIS_EL_CHANGE_PROPERTY_IND, 8414);
}

// the bolt the _OPTION states cast automatically when the player attacks (melee), up to the bolt's top level
// OFFSET: 0x00585ACE
// FUNCTION: fn_08253
void ESTATE_TROPIC_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		static CSkillTypeInfo* cpSK_MG_FIREBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_FIREBOLT);
		int level = in_Val3 / 10;
		if (level >= 1)
		{
			if (level >= cpSK_MG_FIREBOLT->GetMaxLevel())
				level = cpSK_MG_FIREBOLT->GetMaxLevel();
			double val = in_Val3;
			double percent = val * 0.5;
			double permil = percent * 10.0;
			static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_MG_FIREBOLT, level, (int)permil, m_EfstID);
		}
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(280, 8415, 500);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(285, 8415, 500);
}

// OFFSET: 0x0058415F
// FUNCTION: fn_08201
void ESTATE_TROPIC_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	if (in_cpActor->GetType() == PC_TYPE && in_Val3 / 10 >= 1)
	{
		static CSkillTypeInfo* cpSK_MG_FIREBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_FIREBOLT);
		if (in_Val3 / 10 >= cpSK_MG_FIREBOLT->GetMaxLevel())
			cpSK_MG_FIREBOLT->GetMaxLevel();
		static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_MG_FIREBOLT, m_EfstID);
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(280, 8415);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(285, 8415);
}

// OFFSET: 0x0058485D
// FUNCTION: fn_08218
void ESTATE_AQUAPLAY_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(14, in_Val3 / 3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(15, in_Val3 / 3);
}

// OFFSET: 0x0058362C
// FUNCTION: fn_08166
void ESTATE_AQUAPLAY_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(14, in_Val3 / -3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(15, in_Val3 / -3);
}

// OFFSET: 0x00584DF8
// FUNCTION: fn_08225
void ESTATE_COOLER_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2447, in_Val3 * 5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Set(AEGIS_EL_CHANGE_PROPERTY_IND, 8417, 1);
}

// OFFSET: 0x0058392E
// FUNCTION: fn_08173
void ESTATE_COOLER_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2447, in_Val3 * -5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Reset(AEGIS_EL_CHANGE_PROPERTY_IND, 8417);
}

// OFFSET: 0x00584B4B
// FUNCTION: fn_08222
void ESTATE_CHILLY_AIR_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, in_Val2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		static CSkillTypeInfo* cpSK_MG_COLDBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_COLDBOLT);
		double percent = 0;
		int level = in_Val3 / 10;
		if (level >= 1)
		{
			if (level >= cpSK_MG_COLDBOLT->GetMaxLevel())
				level = cpSK_MG_COLDBOLT->GetMaxLevel();
			double val = in_Val3;
			percent = val * 0.5;
			double permil = percent * 10.0;
			static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_MG_COLDBOLT, level, (int)permil, m_EfstID);
		}
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(281, 8418, 500);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(286, 8418, 500);
}

// OFFSET: 0x005837A5
// FUNCTION: fn_08170
void ESTATE_CHILLY_AIR_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(200, -in_Val2);
	if (in_cpActor->GetType() == PC_TYPE && in_Val3 / 10 >= 1)
	{
		static CSkillTypeInfo* cpSK_MG_COLDBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_COLDBOLT);
		if (in_Val3 / 10 >= cpSK_MG_COLDBOLT->GetMaxLevel())
			cpSK_MG_COLDBOLT->GetMaxLevel();
		static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_MG_COLDBOLT, m_EfstID);
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(281, 8418);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(286, 8418);
}

// the wind _OPTION states shorten the fixed casting time by a second (CSKCastingApplyObjMgr::m_cpSelf: friends only)
#define AegisElCastingTMAdd(in_cpActor, in_EfstID) \
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, in_EfstID); \
	{ \
		std::tr1::shared_ptr<SKcastingTMvarStuff::CItem> item(new (std::nothrow) SKcastingTMvarStuff::CItem(identity, \
			CSKCastingApplyObjMgr::GetObj()->GetApplyer(0), -1000)); \
		in_cpActor->FixedSKcastingTMPropertyAmountAdd(item); \
	}

// OFFSET: 0x005852B7
// FUNCTION: fn_08236
void ESTATE_GUST_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, 5);
	AegisElCastingTMAdd(in_cpActor, m_EfstID);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(20, in_Val3 / 3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(21, in_Val3 / 3);
}

// OFFSET: 0x00583CB7
// FUNCTION: fn_08184
void ESTATE_GUST_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, -5);
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyAmountRemove(identity);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(20, in_Val3 / -3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(21, in_Val3 / -3);
}

// OFFSET: 0x00584965
// FUNCTION: fn_08220
void ESTATE_BLAST_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, 5);
	AegisElCastingTMAdd(in_cpActor, m_EfstID);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2444, in_Val3 / 2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2454, in_Val3 * 5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Set(AEGIS_EL_CHANGE_PROPERTY_IND, 8420, 4);
}

// OFFSET: 0x005836C0
// FUNCTION: fn_08168
void ESTATE_BLAST_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, -5);
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyAmountRemove(identity);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2444, -(in_Val3 / 2));
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2454, in_Val3 * -5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Reset(AEGIS_EL_CHANGE_PROPERTY_IND, 8420);
}

// OFFSET: 0x0058616E
// FUNCTION: fn_08262
void ESTATE_WILD_STORM_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, 5);
	AegisElCastingTMAdd(in_cpActor, m_EfstID);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		static CSkillTypeInfo* cpSK_MG_LIGHTNINGBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_LIGHTNINGBOLT);
		int level = in_Val3 / 10;
		if (level >= 1)
		{
			if (level >= cpSK_MG_LIGHTNINGBOLT->GetMaxLevel())
				level = cpSK_MG_LIGHTNINGBOLT->GetMaxLevel();
			double percent = in_Val3 * 0.5;
			double permil = percent * 10.0;
			int nPermil = (int)permil;
			static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_MG_LIGHTNINGBOLT, level, nPermil, m_EfstID);
		}
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(282, 8421, 500);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(287, 8421, 500);
}

// OFFSET: 0x0058450A
// FUNCTION: fn_08210
void ESTATE_WILD_STORM_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_PLUSASPD, -5);
	CIdentity identity(SKcastingTMvarStuff::IDENTITY_EFST, m_EfstID);
	in_cpActor->FixedSKcastingTMPropertyAmountRemove(identity);
	if (in_cpActor->GetType() == PC_TYPE && in_Val3 / 10 >= 1)
	{
		static CSkillTypeInfo* cpSK_MG_LIGHTNINGBOLT = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_MG_LIGHTNINGBOLT);
		if (in_Val3 / 10 >= cpSK_MG_LIGHTNINGBOLT->GetMaxLevel())
			cpSK_MG_LIGHTNINGBOLT->GetMaxLevel();
		static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_MG_LIGHTNINGBOLT, m_EfstID);
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(282, 8421);
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(287, 8421);
}

// OFFSET: 0x00585594
// FUNCTION: fn_08240
void ESTATE_PETROLOGY_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(90, in_Val3 / 3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(91, in_Val3 / 3);
}

// OFFSET: 0x00583E17
// FUNCTION: fn_08188
void ESTATE_PETROLOGY_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(90, in_Val3 / -3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(91, in_Val3 / -3);
}

// the base build keeps this one copy for every SetCheckup of this shape (ESTATE_EXEEDBREAK's and the elementals')
// FOLDED: fn_08216
bool ESTATE_AKAITSUKI::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// OFFSET: 0x00584F0B
// FUNCTION: fn_08227
void ESTATE_CURSED_SOIL_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2450, in_Val3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2448, in_Val3 * 5);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2446, in_Val3 * 5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Set(AEGIS_EL_CHANGE_PROPERTY_IND, 8423, 2);
}

// OFFSET: 0x005839C5
// FUNCTION: fn_08175
void ESTATE_CURSED_SOIL_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2450, -in_Val3);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2448, in_Val3 * -5);
	in_cpActor->m_fvarind_Appoint_Skill_MATK_Percent.Set(2446, in_Val3 * -5);
	in_cpActor->m_fvarindhistory_Appoint_Skill_Change_Property.Reset(AEGIS_EL_CHANGE_PROPERTY_IND, 8423);
}

// OFFSET: 0x00585CB7
// FUNCTION: fn_08255
void ESTATE_UPHEAVAL_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, in_Val2);
	if (in_cpActor->GetType() == PC_TYPE)
	{
		static CSkillTypeInfo* cpSK_WZ_EARTHSPIKE = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WZ_EARTHSPIKE);
		int level = in_Val3 / 10;
		if (level >= 1)
		{
			if (level >= cpSK_WZ_EARTHSPIKE->GetMaxLevel())
				level = cpSK_WZ_EARTHSPIKE->GetMaxLevel();
			static_cast<CPC*>(in_cpActor)->m_pcBattle.SetAutoSpell2_MLEATK(1, SKID_WZ_EARTHSPIKE, level, (int)(in_Val3 * 0.5 * 10.0), m_EfstID);
		}
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Set(283, 8424, 500);
}

// OFFSET: 0x0058429A
// FUNCTION: fn_08203
void ESTATE_UPHEAVAL_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_MAXHPPERCENT, -in_Val2);
	if (in_cpActor->GetType() == PC_TYPE && in_Val3 / 10 >= 1)
	{
		static CSkillTypeInfo* cpSK_WZ_EARTHSPIKE = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_WZ_EARTHSPIKE);
		if (in_Val3 / 10 >= cpSK_WZ_EARTHSPIKE->GetMaxLevel())
			cpSK_WZ_EARTHSPIKE->GetMaxLevel();
		static_cast<CPC*>(in_cpActor)->m_pcBattle.ResetAutoSpell2_MLEATK(1, SKID_WZ_EARTHSPIKE, m_EfstID);
	}
	in_cpActor->m_fvarindmaxhistory_UseSkill_ConsumItem_CancelPermil.Reset(283, 8424);
}

// OFFSET: 0x0058500B
// FUNCTION: fn_08229
void ESTATE_EL_DEFENSIVE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
		static_cast<CNpcElemental*>(in_cpActor)->ChangeControlMode(44);
}

// OFFSET: 0x00583A5E
// FUNCTION: fn_08177
void ESTATE_EL_DEFENSIVE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateEffectiveTime(EFST_CIRCLE_OF_FIRE, 0);
	in_cpActor->UpdateEffectiveTime(EFST_FIRE_CLOAK, 0);
	in_cpActor->UpdateEffectiveTime(EFST_WATER_SCREEN, 0);
	in_cpActor->UpdateEffectiveTime(EFST_WATER_DROP, 0);
	in_cpActor->UpdateEffectiveTime(EFST_WIND_STEP, 0);
	in_cpActor->UpdateEffectiveTime(EFST_WIND_CURTAIN, 0);
	in_cpActor->UpdateEffectiveTime(EFST_SOLID_SKIN, 0);
	in_cpActor->UpdateEffectiveTime(EFST_STONE_SHIELD, 0);
	in_cpActor->SetEffective(EFST_EL_WAIT, 9999, 1, 0, 0, 0);
}

// OFFSET: 0x00583506
// FUNCTION: fn_08164
void ESTATE_CIRCLE_OF_FIRE_OPTION::Operation(CPC* in_cpPlayer, int in_Damage)
{
	if (GetServerRandom(0, 20000) % 100 < 25)
		return;
	CMapRes* mapRes = in_cpPlayer->GetMapRes();
	if (mapRes == NULL)
		return;
	CNpcElemental* elemental = in_cpPlayer->GetNpcElemental();
	if (elemental == NULL)
		return;
	int xPos;
	int yPos;
	in_cpPlayer->GetParameterValue(VAR_CURXPOS, xPos);
	in_cpPlayer->GetParameterValue(VAR_CURYPOS, yPos);
	CIRCLE_OF_FIRE_OPTIONoperation operation(in_cpPlayer, elemental);
	{
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(mapRes, xPos, yPos, 1), operation);
	}
	operation.final(1, xPos, yPos, in_Damage);
}

static __forceinline void AegisElPropertyTolerance(CActor* in_cpActor, const int in_Up, const int in_Down, const int in_Amount)
{
	if (in_cpActor->GetType() != PC_TYPE)
		return;
	static_cast<CPC*>(in_cpActor)->ChangePropertyTolerance(in_Up, in_Amount, 0);
	static_cast<CPC*>(in_cpActor)->ChangePropertyTolerance(in_Down, -in_Amount, 0);
}

// OFFSET: 0x005851C6
// FUNCTION: fn_08234
void ESTATE_FIRE_CLOAK_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 3, 1, 100);
}

// OFFSET: 0x00583C3C
// FUNCTION: fn_08182
void ESTATE_FIRE_CLOAK_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 3, 1, -100);
}

// OFFSET: 0x0058601C
// FUNCTION: fn_08260
void ESTATE_WATER_SCREEN_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_WATER_SCREEN_OPTION));
}

// OFFSET: 0x005844AE
// FUNCTION: fn_08208
void ESTATE_WATER_SCREEN_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(65);
}

// OFFSET: 0x00585F24
// FUNCTION: fn_08258
void ESTATE_WATER_DROP_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 1, 4, 100);
}

// OFFSET: 0x00584433
// FUNCTION: fn_08206
void ESTATE_WATER_DROP_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 1, 4, -100);
}

// OFFSET: 0x005864F8
// FUNCTION: fn_08266
void ESTATE_WIND_STEP_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	const int efst = m_EfstID;
	(static_cast<CActor*>(in_cpActor)->m_MspdHastePercentEfstList)[efst] = 1;
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->OnChangeStatusAmount(SKID_EL_WIND_STEP, VAR_BASICAVOIDANCE, 9999, 10);
}

// OFFSET: 0x005846F3
// FUNCTION: fn_08214
void ESTATE_WIND_STEP_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
	in_cpActor->ResetStatusAmount(SKID_EL_WIND_STEP, 0);
}

// OFFSET: 0x00586409
// FUNCTION: fn_08264
void ESTATE_WIND_CURTAIN_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 4, 2, 100);
}

// OFFSET: 0x00584678
// FUNCTION: fn_08212
void ESTATE_WIND_CURTAIN_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 4, 2, -100);
}

// OFFSET: 0x0058585A
// FUNCTION: fn_08247
void ESTATE_SOLID_SKIN_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_INC_Percent.Set(8410, 100);
	in_cpActor->m_fvarm_Status_DEF_INC_Percent.Set(8410, 100);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, 2000);
}

// OFFSET: 0x00583FD3
// FUNCTION: fn_08195
void ESTATE_SOLID_SKIN_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_INC_Percent.Reset(8410);
	in_cpActor->UpdateParameterValue(VAR_ITEMDEFPOWER, 0);
	in_cpActor->m_fvarm_Status_DEF_INC_Percent.Reset(8410);
	in_cpActor->UpdateParameterValue(VAR_STATUSDEFPOWER, 0);
	in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -2000);
}

// OFFSET: 0x00585957
// FUNCTION: fn_08249
void ESTATE_STONE_SHIELD_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 2, 3, 100);
}

// OFFSET: 0x00584073
// FUNCTION: fn_08197
void ESTATE_STONE_SHIELD_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	AegisElPropertyTolerance(in_cpActor, 2, 3, -100);
}

// OFFSET: 0x0058502C
// FUNCTION: fn_08230
void ESTATE_EL_OFFENSIVE::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
		static_cast<CNpcElemental*>(in_cpActor)->ChangeControlMode(45);
}

// OFFSET: 0x00583AF2
// FUNCTION: fn_08178
void ESTATE_EL_OFFENSIVE::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->SetEffective(EFST_EL_WAIT, 9999, 1, 0, 0, 0);
}

// OFFSET: 0x00585987
// FUNCTION: fn_08250
void ESTATE_TIDAL_WEAPON::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, in_Val2);
	in_cpActor->m_fvarh_ATK_Property.Set(8433, 1);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->SetEffective(EFST_TIDAL_WEAPON_OPTION, 9999, 1, 0, 0, 0);
	}
}

// OFFSET: 0x005840A3
// FUNCTION: fn_08198
void ESTATE_TIDAL_WEAPON::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->UpdateParameterValue(VAR_ATTPOWER, -in_Val2);
	in_cpActor->m_fvarh_ATK_Property.Reset(8433);
	if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE)
	{
		CPC* owner = static_cast<CNpcElemental*>(in_cpActor)->GetOwner();
		if (owner != NULL)
			owner->ResetEffective(EFST_TIDAL_WEAPON_OPTION, 0);
	}
}

// OFFSET: 0x005859EB
// FUNCTION: fn_08251
void ESTATE_TIDAL_WEAPON_OPTION::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarh_ATK_Property.Set(8433, 1);
}

// OFFSET: 0x005840FA
// FUNCTION: fn_08199
void ESTATE_TIDAL_WEAPON_OPTION::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarh_ATK_Property.Reset(8433);
}

// OFFSET: 0x00585743
// FUNCTION: fn_08244
void ESTATE_ROCK_CRUSHER::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Set(8440, in_cpActor->GetType() == PC_TYPE ? 50 : 30);
}

// OFFSET: 0x00583F45
// FUNCTION: fn_08192
void ESTATE_ROCK_CRUSHER::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Item_DEF_DEC_Percent.Reset(8440);
}

// OFFSET: 0x00585771
// FUNCTION: fn_08245
void ESTATE_ROCK_CRUSHER_ATK::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Set(8441, 50);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x00583F5F
// FUNCTION: fn_08193
void ESTATE_ROCK_CRUSHER_ATK::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->m_fvarm_Move_Speed_DEC_Percent.Reset(8441);
	in_cpActor->UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// ICF-folded into the keeper named on each line: the base linker kept one copy, the logic is the keeper's (#304)
// FOLDED: fn_08216
bool ESTATE_ADORAMUS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUMMON1::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUMMON2::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUMMON3::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUMMON4::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SUMMON5::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_STRIPACCESSARY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_NETHERWORLD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_NEUTRALBARRIER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_STEALTHFIELD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_REPRODUCE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_DEMONIC_FIRE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_FIRE_EXPANSION_SMOKE_POWDER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_FIRE_EXPANSION_TEAR_GAS::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

bool ESTATE_MACRO_PERMIT::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_PYROTECHNIC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_HEATER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_TROPIC::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_AQUAPLAY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_COOLER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_CHILLY_AIR::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_GUST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_BLAST::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WILD_STORM::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_PETROLOGY::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_CURSED_SOIL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_UPHEAVAL::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_CIRCLE_OF_FIRE::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_FIRE_CLOAK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WATER_SCREEN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WATER_DROP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WIND_STEP::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WIND_CURTAIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_SOLID_SKIN::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_STONE_SHIELD::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_TIDAL_WEAPON::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_ROCK_CRUSHER::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_ROCK_CRUSHER_ATK::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_MEIKYOUSISUI::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

bool ESTATE_IZAYOI::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)  // base: ?SetCheckup@ESTATE_AKAITSUKI@@
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}
