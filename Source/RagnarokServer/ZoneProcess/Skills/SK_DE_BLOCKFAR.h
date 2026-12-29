// SK_DE_BLOCKFAR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_BLOCKFAR : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605C17
	// FUNCTION: fn_12662
	SK_DE_BLOCKFAR() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// OFFSET: 0x00617560
	// FUNCTION: fn_13984
	virtual short GetSPCost(short level)
	{
		return (5 - level) * 25;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
