// SK_WL_SUMMONSTONE: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "Skills/SK_WL_SUMMON.h"

class SK_WL_SUMMONSTONE : public SK_WL_SUMMON
{
public:
	virtual int GetLifeSupportSPCost(int in_SKLevel);
	virtual int GetLifeTM(int in_SKLevel);
};
