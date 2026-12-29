// SK_DE_PDEFENSE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_PDEFENSE : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605F2F
	// FUNCTION: fn_12680
	SK_DE_PDEFENSE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
};
