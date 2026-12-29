// SK_DE_SLASH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_SLASH : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x0060613F
	// FUNCTION: fn_12692
	SK_DE_SLASH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006175B3
	// FUNCTION: fn_13990
	virtual short GetSPCost(short level)
	{
		return (6 - level) * 2;
	}
};
