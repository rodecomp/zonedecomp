// SK_DE_POISON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_POISON : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605F87
	// FUNCTION: fn_12682
	SK_DE_POISON() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x0061759C
	// FUNCTION: fn_13988
	virtual short GetSPCost(short level)
	{
		return (8 - level) * 2;
	}
};
