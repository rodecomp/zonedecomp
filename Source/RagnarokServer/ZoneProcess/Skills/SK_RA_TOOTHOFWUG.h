// SK_RA_TOOTHOFWUG: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RA_TOOTHOFWUG : public CSkillTypeInfo2
{
public:
	static int GetPlusATKAmount(int in_SKLevel);
};
