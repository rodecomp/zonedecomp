// SK_DA_BLACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_BLACK : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605337
	// FUNCTION: fn_12616
	SK_DA_BLACK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13944
	virtual short GetSPCost(short level)
	{
		return 0x3c;
	}
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{ return 0; }
};
