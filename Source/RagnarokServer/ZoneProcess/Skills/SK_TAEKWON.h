// SK_TAEKWON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_TAEKWON : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061C058
	// FUNCTION: fn_14141
	virtual int IsAvailableJob(short job)
	{
		return job == JT_TAEKWON;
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
