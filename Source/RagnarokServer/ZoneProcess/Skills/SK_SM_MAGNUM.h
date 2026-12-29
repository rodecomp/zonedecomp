// SK_SM_MAGNUM: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SWORDMAN.h"

class SK_SM_MAGNUM : public SK_SWORDMAN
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
