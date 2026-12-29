// SK_DE_PCRITICAL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_PCRITICAL : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605F03
	// FUNCTION: fn_12679
	SK_DE_PCRITICAL() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
};
