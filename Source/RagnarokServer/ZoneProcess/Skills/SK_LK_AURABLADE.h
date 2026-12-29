// SK_LK_AURABLADE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_AURABLADE : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x00609F92
	// FUNCTION: fn_12951
	SK_LK_AURABLADE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617694
	// FUNCTION: fn_14007
	virtual short GetSPCost(short level)
	{
		return level * 8 + 10;
	}
};
