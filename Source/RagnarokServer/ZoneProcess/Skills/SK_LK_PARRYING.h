// SK_LK_PARRYING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_PARRYING : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x0060A09A
	// FUNCTION: fn_12957
	SK_LK_PARRYING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x004659C7
	// FUNCTION: fn_02939
	virtual short GetSPCost(short level)
	{
		return 0x32;
	}
};
