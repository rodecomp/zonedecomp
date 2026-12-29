// SK_DA_CLOUD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_CLOUD : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060538F
	// FUNCTION: fn_12618
	SK_DA_CLOUD() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 40;
	}
	// FOLDED: fn_02948
	virtual short GetPreDelayTime(short level)
	{
		return 5000;
	}
};
