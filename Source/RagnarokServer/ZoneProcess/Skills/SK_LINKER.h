// SK_LINKER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_LINKER : public CSkillTypeInfo
{
public:
	// OFFSET: 0x00609F66
	// FUNCTION: fn_12950
	SK_LINKER() {}
	virtual void Init() = 0;
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061BE62
	// FUNCTION: fn_14123
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_LINKER);
	}
};
