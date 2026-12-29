// SK_CHAMPION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_CHAMPION : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00604EEB
	// FUNCTION: fn_12591
	SK_CHAMPION() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BD40
	// FUNCTION: fn_14109
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_MONK_H);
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
