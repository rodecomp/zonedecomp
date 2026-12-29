// SK_LK_TENSIONRELAX: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_TENSIONRELAX : public SK_LORDKNIGHT
{
public:
	// OFFSET: 0x0060A0F2
	// FUNCTION: fn_12959
	SK_LK_TENSIONRELAX() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
};
