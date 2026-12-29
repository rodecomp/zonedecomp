// SK_DA_CARTSWING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_CARTSWING : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605363
	// FUNCTION: fn_12617
	SK_DA_CARTSWING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_02906
	virtual short GetSPCost(short level)
	{
		return 0x14;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
