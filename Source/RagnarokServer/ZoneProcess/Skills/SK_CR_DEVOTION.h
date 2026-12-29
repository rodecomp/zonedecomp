// SK_CR_DEVOTION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_DEVOTION : public SK_CRUSADER
{
public:
	// OFFSET: 0x006050FB
	// FUNCTION: fn_12603
	SK_CR_DEVOTION() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00465B5D
	// FUNCTION: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
	// OFFSET: 0x00617371
	// FUNCTION: fn_13953
	virtual short GetSPCost(short level)
	{
		return 25;
	}
	// OFFSET: 0x00616E87
	// FUNCTION: fn_13868
	virtual short GetAttackRange(int level)
	{
		return level + 6;
	}
};
