// SK_CRUSADER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_CRUSADER : public CSkillTypeInfo
{
public:
	// OFFSET: 0x0060501F
	// FUNCTION: fn_12598
	SK_CRUSADER() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BD7F
	// FUNCTION: fn_14112
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_CRUSADER);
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
