// SK_NPC_ALLHEAL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_NPC_CHARACTERSKILL.h"

class SK_NPC_ALLHEAL : public SK_NPC_CHARACTERSKILL
{
public:
	virtual void Init();
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
