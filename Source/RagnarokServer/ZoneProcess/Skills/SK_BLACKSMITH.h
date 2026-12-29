// SK_BLACKSMITH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_BLACKSMITH : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061BD0F
	// FUNCTION: fn_14107
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_BLACKSMITH);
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
