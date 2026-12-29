// SK_HUNTER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HUNTER : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// OFFSET: 0x00616F2A
	// FUNCTION: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061BDF5
	// FUNCTION: fn_14118
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_HUNTER);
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
