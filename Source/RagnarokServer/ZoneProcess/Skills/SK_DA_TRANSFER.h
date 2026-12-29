// SK_DA_TRANSFER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_TRANSFER : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605807
	// FUNCTION: fn_12644
	SK_DA_TRANSFER() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617520
	// FUNCTION: fn_13980
	virtual short GetSPCost(short level)
	{
		return (8 - level) * 10;
	}
	// FOLDED: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
};
