// SK_WHITESMITH: a job's skills' base class (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_WHITESMITH : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	virtual short GetMaxLevel() = 0;
	// OFFSET: 0x0061C097
	// FUNCTION: fn_14143
	virtual int IsAvailableJob(short job)
	{
		return job == JT_BLACKSMITH_H;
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
