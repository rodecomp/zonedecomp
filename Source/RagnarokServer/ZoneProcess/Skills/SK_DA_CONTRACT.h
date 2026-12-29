// SK_DA_CONTRACT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_CONTRACT : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006053BB
	// FUNCTION: fn_12619
	SK_DA_CONTRACT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
