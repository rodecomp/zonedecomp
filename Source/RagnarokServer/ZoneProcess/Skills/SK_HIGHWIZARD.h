// SK_HIGHWIZARD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HIGHWIZARD : public CSkillTypeInfo
{
public:
	// OFFSET: 0x006088F4
	// FUNCTION: fn_12849
	SK_HIGHWIZARD() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BDE0
	// FUNCTION: fn_14117
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_WIZARD_H);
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
