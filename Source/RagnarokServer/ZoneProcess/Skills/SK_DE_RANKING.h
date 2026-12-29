// SK_DE_RANKING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_RANKING : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x006060BB
	// FUNCTION: fn_12689
	SK_DE_RANKING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
