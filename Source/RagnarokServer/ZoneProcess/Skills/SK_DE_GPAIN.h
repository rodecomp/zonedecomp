// SK_DE_GPAIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_GPAIN : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605DCF
	// FUNCTION: fn_12672
	SK_DE_GPAIN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
