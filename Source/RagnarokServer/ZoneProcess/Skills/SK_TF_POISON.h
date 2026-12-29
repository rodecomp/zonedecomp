// SK_TF_POISON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_THIEF.h"

class SK_TF_POISON : public SK_THIEF
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13942
	virtual short GetSPCost(short level)
	{
		return 0xc;
	}
};
