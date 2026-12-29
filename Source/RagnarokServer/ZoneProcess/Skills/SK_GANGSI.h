// SK_GANGSI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"
#include "AegisChanges.h"

class SK_GANGSI : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00606F9D
	// FUNCTION: fn_12746
	SK_GANGSI() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BDB6
	// FUNCTION: fn_14115
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_GANGSI);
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
