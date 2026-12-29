// SK_DE_INSTANT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_INSTANT : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605E53
	// FUNCTION: fn_12675
	SK_DE_INSTANT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617591
	// FUNCTION: fn_13987
	virtual short GetSPCost(short level)
	{
		return level * 50;
	}
};
