// SK_LK_CONCENTRATION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_CONCENTRATION : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x00609FEA
	// FUNCTION: fn_12953
	SK_LK_CONCENTRATION() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_02906
	virtual short GetSPCost(short level)
	{
		return 20;
	}
};
