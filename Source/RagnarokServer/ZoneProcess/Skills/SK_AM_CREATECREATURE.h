// SK_AM_CREATECREATURE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ALCHEMIST.h"

class SK_AM_CREATECREATURE : public SK_ALCHEMIST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
};
