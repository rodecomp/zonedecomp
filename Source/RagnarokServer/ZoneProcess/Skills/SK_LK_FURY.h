// SK_LK_FURY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_FURY : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x0060A016
	// FUNCTION: fn_12954
	SK_LK_FURY() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02946
	virtual short GetSPCost(short level)
	{
		return 200;
	}
};
