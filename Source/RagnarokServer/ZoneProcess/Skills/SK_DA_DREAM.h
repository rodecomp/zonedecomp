// SK_DA_DREAM: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_DREAM : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605497
	// FUNCTION: fn_12624
	SK_DA_DREAM() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617491
	// FUNCTION: fn_13972
	virtual short GetSPCost(short level)
	{
		return (7 - level) * 100;
	}
	// OFFSET: 0x00616FDC
	// FUNCTION: fn_13904
	virtual short GetPreDelayTime(short level)
	{
		return (7 - level) * 5000;
	}
};
