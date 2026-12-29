// SK_NPC_WIDEHELLDIGNITY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_NPC_SELFSKILL.h"

class SK_NPC_WIDEHELLDIGNITY : public SK_NPC_SELFSKILL
{
public:
	virtual void Init();
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
