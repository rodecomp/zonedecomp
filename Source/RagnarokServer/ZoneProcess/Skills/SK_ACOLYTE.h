// SK_ACOLYTE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_ACOLYTE : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BB9F
	// FUNCTION: fn_14096
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_ACOLYTE) || (job == JT_PRIEST)) || (job == JT_MONK)) || (job == JT_SUPERNOVICE))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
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
