// SK_SWORDMAN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_SWORDMAN : public CSkillTypeInfo
{
public:
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BFA1
	// FUNCTION: fn_14135
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_SWORDMAN) || (job == JT_KNIGHT)) || (job == JT_CRUSADER)) || (job == JT_SUPERNOVICE))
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
