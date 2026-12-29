// SK_DA_EXPLOSION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_EXPLOSION : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060559F
	// FUNCTION: fn_12630
	SK_DA_EXPLOSION() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174CB
	// FUNCTION: fn_13975
	virtual short GetSPCost(short level)
	{
		return (8 - level) * 20;
	}
	// OFFSET: 0x00617006
	// FUNCTION: fn_13906
	virtual short GetPreDelayTime(short level)
	{
		return (8 - level) * 1000;
	}
};
