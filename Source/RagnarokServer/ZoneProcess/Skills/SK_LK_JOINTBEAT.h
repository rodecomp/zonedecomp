// SK_LK_JOINTBEAT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_JOINTBEAT : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x0060A06E
	// FUNCTION: fn_12956
	SK_LK_JOINTBEAT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x006176AB
	// FUNCTION: fn_14009
	virtual short GetSPCost(short level)
	{
		if (level % 2) return level + 11;
		return level + 10;
	}
};
