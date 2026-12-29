// SK_MC_VENDING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MERCHANT.h"

class SK_MC_VENDING : public SK_MERCHANT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 0x1e;
	}
};
