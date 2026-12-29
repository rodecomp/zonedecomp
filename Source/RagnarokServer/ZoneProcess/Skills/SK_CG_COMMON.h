// SK_CG_COMMON: a job's skills' base class (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_CG_COMMON : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	virtual short GetMaxLevel() = 0;
	// OFFSET: 0x0061BD20
	// FUNCTION: fn_14108
	virtual int IsAvailableJob(short job)
	{
		return job == JT_BARD_H || job == JT_DANCER_H;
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
