// EStateTypeInfo3rd2_Sorcerer.obj: the Sorcerer's insignia effect states (base build PDB). Each one starts a task that heals
// or hurts by the actor's property every five seconds, and changes the actor's factors by the insignia's level.
#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "EStateTypeInfo3rd2_Sorcerer.h"
#include "Actor.h"
#include "NPCElemental.h"
#include "ActorScheduler.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"
#include <mmsystem.h>
#include <new>

// CActor's members not declared in Actor.h yet: the element of its insignia (+0x864), a counter (+0x4b0)

namespace
{
class CTask_SO_FIRE_INSIGNIA : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->IsRightProperty(PROPERTY_FIRE))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / 100);
		}
		else if (in_cpActor->IsRightProperty(PROPERTY_GROUND))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / -100);
		}
		m_Time += 5000;
		return false;
	}
	CTask_SO_FIRE_INSIGNIA() : CTask(71, timeGetTime())
	{
		m_Time += 5000;
	}
	virtual ~CTask_SO_FIRE_INSIGNIA() {}
};

class CTask_SO_WATER_INSIGNIA : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->IsRightProperty(PROPERTY_WATER))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / 100);
		}
		else if (in_cpActor->IsRightProperty(PROPERTY_FIRE))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / -100);
		}
		m_Time += 5000;
		return false;
	}
	CTask_SO_WATER_INSIGNIA() : CTask(72, timeGetTime())
	{
		m_Time += 5000;
	}
	virtual ~CTask_SO_WATER_INSIGNIA() {}
};

class CTask_SO_WIND_INSIGNIA : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->IsRightProperty(PROPERTY_WIND))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / 100);
		}
		else if (in_cpActor->IsRightProperty(PROPERTY_WATER))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / -100);
		}
		m_Time += 5000;
		return false;
	}
	CTask_SO_WIND_INSIGNIA() : CTask(73, timeGetTime())
	{
		m_Time += 5000;
	}
	virtual ~CTask_SO_WIND_INSIGNIA() {}
};

class CTask_SO_EARTH_INSIGNIA : public ActorScheduler::CTask
{
public:
	virtual bool operator()(CActor* in_cpActor)
	{
		if (in_cpActor->IsRightProperty(PROPERTY_GROUND))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / 100);
		}
		else if (in_cpActor->IsRightProperty(PROPERTY_WIND))
		{
			int maxHP = 0;
			in_cpActor->GetParameterValue(VAR_MAXHP, maxHP);
			in_cpActor->UpdateParameterValue(VAR_HP, maxHP / -100);
		}
		m_Time += 5000;
		return false;
	}
	CTask_SO_EARTH_INSIGNIA() : CTask(74, timeGetTime())
	{
		m_Time += 5000;
	}
	virtual ~CTask_SO_EARTH_INSIGNIA() {}
};

}

// OFFSET: 0x005B30F9
// FUNCTION: fn_09686
void ESTATE_FIRE_INSIGNIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SO_FIRE_INSIGNIA));
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 1)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2465, 20);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->m_fvarshistory_ItemATK_Amount.Set(2465, 50);
		in_cpActor->m_fvarh_ATK_Property.Set(2465, 3);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2465, 10);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->m_fvarshistory_ItemMATK_Amount.Set(2465, 50);
	}
}

// OFFSET: 0x005B2D99
// FUNCTION: fn_09680
void ESTATE_FIRE_INSIGNIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(71);
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 1)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2465);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->m_fvarshistory_ItemATK_Amount.Reset(2465);
		in_cpActor->m_fvarh_ATK_Property.Reset(2465);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2465);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->m_fvarshistory_ItemMATK_Amount.Reset(2465);
	}
}

// OFFSET: 0x005B3273
// FUNCTION: fn_09689
void ESTATE_WATER_INSIGNIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SO_WATER_INSIGNIA));
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 2)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2466, 20);
	}
	else if (in_Val1 == 2)
	{
		(static_cast<CActor*>(in_cpActor)->m_charBuff2.m_heal.hp_modifyPercent) += 10;
		in_cpActor->m_fvarh_ATK_Property.Set(2466, 1);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2466, 10);
	}
}

// OFFSET: 0x005B2E82
// FUNCTION: fn_09683
void ESTATE_WATER_INSIGNIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(72);
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 2)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2466);
	}
	else if (in_Val1 == 2)
	{
		(static_cast<CActor*>(in_cpActor)->m_charBuff2.m_heal.hp_modifyPercent) -= 10;
		in_cpActor->m_fvarh_ATK_Property.Reset(2466);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2466);
	}
}

// OFFSET: 0x005B334F
// FUNCTION: fn_09690
void ESTATE_WIND_INSIGNIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SO_WIND_INSIGNIA));
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 3)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2467, 20);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, 10);
		in_cpActor->m_fvarh_ATK_Property.Set(2467, 4);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2467, 10);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(20, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(21, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(84, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(85, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(2214, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(2223, 2467, -50);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Set(2454, 2467, -50);
	}
}

// OFFSET: 0x005B2EF0
// FUNCTION: fn_09684
void ESTATE_WIND_INSIGNIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(73);
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 3)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2467);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->UpdateParameterValue(VAR_PLUSASPDPERCENT, -10);
		in_cpActor->m_fvarh_ATK_Property.Reset(2467);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2467);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(20, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(21, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(84, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(85, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(2214, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(2223, 2467);
		in_cpActor->m_fvarindsumhistory_GlobalPostDelay_Percent.Reset(2454, 2467);
	}
}

// OFFSET: 0x005B2FD6
// FUNCTION: fn_09685
void ESTATE_EARTH_INSIGNIA::SetComplete(CActor* in_cpActor, int in_Time, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_SO_EARTH_INSIGNIA));
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 4)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2468, 20);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, 500);
		in_cpActor->m_fvars_Item_DEF_INC_Amount.Set(2468, 50);
		in_cpActor->m_fvarh_ATK_Property.Set(2468, 2);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Set(2468, 10);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->UpdateParameterValue(VAR_MAXSPAMOUNT, 50);
		in_cpActor->OnChangeStatusAmount(SKID_SO_EARTH_INSIGNIA, VAR_MDEFPOWER, 9999, 50);
	}
}

// OFFSET: 0x005B2CF3
// FUNCTION: fn_09679
void ESTATE_EARTH_INSIGNIA::ResetComplete(CActor* in_cpActor, int in_Val1, int in_Val2, int in_Val3)
{
	in_cpActor->DeleteSchedule(74);
	if (in_Val1 == 1)
	{
		if (in_cpActor->GetType() == NPC_ELEMENTAL_TYPE && (static_cast<CNpcElemental*>(in_cpActor)->m_Kind) == 4)
			in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2468);
	}
	else if (in_Val1 == 2)
	{
		in_cpActor->UpdateParameterValue(VAR_MAXHPAMOUNT, -500);
		// the base build calls the identical BOOLvar::Reset (its ICF copy) here
		((FactorVAR::BOOLvar*)&in_cpActor->m_fvars_Item_DEF_INC_Amount)->Reset(2468);
		in_cpActor->m_fvarh_ATK_Property.Reset(2468);
		in_cpActor->m_fvarshistory_INC_ItemATK_Percent.Reset(2468);
	}
	else if (in_Val1 == 3)
	{
		in_cpActor->UpdateParameterValue(VAR_MAXSPAMOUNT, -50);
		in_cpActor->ResetStatusAmount(SKID_SO_EARTH_INSIGNIA, 47);
	}
}

// FOLDED: fn_08216
bool ESTATE_EARTH_INSIGNIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_FIRE_INSIGNIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WATER_INSIGNIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}

// FOLDED: fn_08216
bool ESTATE_WIND_INSIGNIA::SetCheckup(CActor* in_cpActor, int& io_Time, int& io_Val1, int& io_Val2, int& io_val3)
{
	if (in_cpActor->GetEffective(m_EfstID, 0) != 0)
		return false;
	return true;
}
