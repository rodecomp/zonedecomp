// SK_HIGHPRIEST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HIGHPRIEST : public CSkillTypeInfo
{
public:
	// OFFSET: 0x006088C8
	// FUNCTION: fn_12848
	SK_HIGHPRIEST() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BDCB
	// FUNCTION: fn_14116
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_PRIEST_H);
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
