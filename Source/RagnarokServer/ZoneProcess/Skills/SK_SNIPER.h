// SK_SNIPER: the Sniper skills' base class (base build PDB; only what SK_SN_SHARPSHOOTING needs).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_SNIPER : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061C019
	// FUNCTION: fn_14138
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_ARCHER_H);
	}
	// FOLDED: fn_00180
	virtual short GetSPCost(short level)
	{ return 0; }
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{ return 0; }
};
