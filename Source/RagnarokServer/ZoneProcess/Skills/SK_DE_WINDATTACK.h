// SK_DE_WINDATTACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_WINDATTACK : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x0060621B
	// FUNCTION: fn_12697
	SK_DE_WINDATTACK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x00617041
	// FUNCTION: fn_13909
	virtual short GetPreDelayTime(short level)
	{
		if (level <= 5) return 1000;
		return 0;
	}
	// OFFSET: 0x006175D2
	// FUNCTION: fn_13992
	virtual short GetSPCost(short level)
	{
		if (level <= 5) return 20;
		return 50;
	}
};
