// SK_CR_SHIELDBOOMERANG: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_SHIELDBOOMERANG : public SK_CRUSADER
{
public:
	// OFFSET: 0x00605203
	// FUNCTION: fn_12609
	SK_CR_SHIELDBOOMERANG() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13942
	virtual short GetSPCost(short level)
	{
		return 0xc;
	}
	// OFFSET: 0x00616E94
	// FUNCTION: fn_13869
	virtual short GetAttackRange(int level)
	{
		return level * 2 + 1;
	}
};
