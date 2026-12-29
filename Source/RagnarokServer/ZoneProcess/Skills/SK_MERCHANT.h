// SK_MERCHANT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_MERCHANT : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BEB6
	// FUNCTION: fn_14126
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_MERCHANT) || (job == JT_BLACKSMITH)) || (job == JT_ALCHEMIST)) || (job == JT_SUPERNOVICE))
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
