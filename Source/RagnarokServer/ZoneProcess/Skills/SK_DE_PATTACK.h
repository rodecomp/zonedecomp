// SK_DE_PATTACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_PATTACK : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605ED7
	// FUNCTION: fn_12678
	SK_DE_PATTACK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
};
