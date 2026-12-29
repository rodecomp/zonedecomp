// SK_NC_FAW: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NC_FAW : public CSkillTypeInfo2
{
public:
	static bool IsFAW(int in_SKID);
	static bool IsMyFAW(CPC* in_cpPC, CCharacter* in_cpCharacter);
};
