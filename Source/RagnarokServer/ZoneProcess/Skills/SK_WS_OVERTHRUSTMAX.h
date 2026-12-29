// SK_WS_OVERTHRUSTMAX: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WHITESMITH.h"

class SK_WS_OVERTHRUSTMAX : public SK_WHITESMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 15;
	}
};
