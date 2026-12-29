// SK_DE_DANGERATTACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_DANGERATTACK : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605CC7
	// FUNCTION: fn_12666
	SK_DE_DANGERATTACK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
