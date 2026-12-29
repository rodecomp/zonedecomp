// SK_DEATHKNIGHT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"
#include "AegisChanges.h"

class SK_DEATHKNIGHT : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00605B3B
	// FUNCTION: fn_12657
	SK_DEATHKNIGHT() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BDA1
	// FUNCTION: fn_14114
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_DEATHKNIGHT);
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
