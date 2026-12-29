// SK_DE_ACCEL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_ACCEL : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605B67
	// FUNCTION: fn_12658
	SK_DE_ACCEL() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13978
	virtual short GetSPCost(short level)
	{
		return (6 - level) * 10;
	}
};
