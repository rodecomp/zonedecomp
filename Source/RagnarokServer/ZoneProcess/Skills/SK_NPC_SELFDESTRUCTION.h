// SK_NPC_SELFDESTRUCTION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NPC_SELFSKILL.h"

class SK_NPC_SELFDESTRUCTION : public SK_NPC_SELFSKILL
{
public:
	virtual void Init();
	// OFFSET: 0x0061C0E5
	// FUNCTION: fn_14147
	virtual bool IsEnableIgnoreMagicImmune(int skLevel)
	{
		if (skLevel == 2) return true;
		return false;
	}
};
