// SK_CR_SHIELDCHARGE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_SHIELDCHARGE : public SK_CRUSADER
{
public:
	// OFFSET: 0x0060522F
	// FUNCTION: fn_12610
	SK_CR_SHIELDCHARGE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
};
