// SK_LK_HEADCRUSH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_HEADCRUSH : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x0060A042
	// FUNCTION: fn_12955
	SK_LK_HEADCRUSH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006176A5
	// FUNCTION: fn_14008
	virtual short GetSPCost(short level)
	{
		return 23;
	}
};
