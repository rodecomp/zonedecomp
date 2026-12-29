// SK_COLLECTOR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"
#include "AegisChanges.h"

class SK_COLLECTOR : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00604FC7
	// FUNCTION: fn_12596
	SK_COLLECTOR() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BD55
	// FUNCTION: fn_14110
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_COLLECTOR);
	}
	// FOLDED: fn_00180
	virtual short GetSPCost(short level)
	{
		return 0;
	}
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{
		return 0;
	}
};
