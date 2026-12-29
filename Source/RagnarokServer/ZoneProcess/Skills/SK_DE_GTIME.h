// SK_DE_GTIME: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_GTIME : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605E27
	// FUNCTION: fn_12674
	SK_DE_GTIME() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
