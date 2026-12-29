// SK_BS_ADRENALINE2: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_BLACKSMITH.h"

class SK_BS_ADRENALINE2 : public SK_BLACKSMITH
{
public:
	// OFFSET: 0x006048C8
	// FUNCTION: fn_12556
	SK_BS_ADRENALINE2() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x006173F1
	// FUNCTION: fn_13961
	virtual short GetSPCost(short level)
	{
		return 64;
	}
};
