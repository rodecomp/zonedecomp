// SK_DA_ILLUSION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_ILLUSION : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605623
	// FUNCTION: fn_12633
	SK_DA_ILLUSION() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174EB
	// FUNCTION: fn_13977
	virtual short GetSPCost(short level)
	{
		return (7 - level) * 20;
	}
	// FOLDED: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
};
