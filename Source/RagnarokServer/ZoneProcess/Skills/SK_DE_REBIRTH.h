// SK_DE_REBIRTH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_REBIRTH : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x006060E7
	// FUNCTION: fn_12690
	SK_DE_REBIRTH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
};
