// SK_HT_ANKLESNARE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HUNTER.h"

class SK_HT_ANKLESNARE : public SK_HUNTER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13942
	virtual short GetSPCost(short level)
	{
		return 0xc;
	}
	int GetLifeTM(int in_SKLevel) const;  // ASB6 0x5cea24
};
