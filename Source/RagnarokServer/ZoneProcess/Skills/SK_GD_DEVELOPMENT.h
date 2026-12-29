// SK_GD_DEVELOPMENT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"

class SK_GD_DEVELOPMENT : public CSkillTypeInfo
{
public:
	virtual void Init();
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_07693
	virtual int IsAvailableJob(short job)
	{
		return 1;
	}
};
