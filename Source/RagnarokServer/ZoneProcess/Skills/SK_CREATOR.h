// SK_CREATOR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_CREATOR : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	virtual short GetMaxLevel() = 0;
	// OFFSET: 0x0061BD6A
	// FUNCTION: fn_14111
	virtual int IsAvailableJob(short job)
	{
		return job == JT_ALCHEMIST_H;
	}
	// FOLDED: fn_00180
	virtual short GetSPCost(short level)
	{ return 0; }
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{
		return 0;
	}
};
