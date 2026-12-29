// SK_DE_GAUGE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_GAUGE : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605D77
	// FUNCTION: fn_12670
	SK_DE_GAUGE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
