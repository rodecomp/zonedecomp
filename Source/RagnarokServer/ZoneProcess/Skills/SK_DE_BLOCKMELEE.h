// SK_DE_BLOCKMELEE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_BLOCKMELEE : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605C43
	// FUNCTION: fn_12663
	SK_DE_BLOCKMELEE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// FOLDED: fn_13983
	virtual short GetSPCost(short level)
	{
		return (5 - level) * 10;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
