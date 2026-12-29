// SK_RG_SNATCHER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ROGUE.h"

class SK_RG_SNATCHER : public SK_ROGUE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
};
