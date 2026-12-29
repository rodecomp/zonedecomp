// SK_DE_GKILL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_GKILL : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605DA3
	// FUNCTION: fn_12671
	SK_DE_GKILL() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
