// SK_DE_PASSIVE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_PASSIVE : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605EAB
	// FUNCTION: fn_12677
	SK_DE_PASSIVE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
