// SK_DA_HEADDEF: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_HEADDEF : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006055F7
	// FUNCTION: fn_12632
	SK_DA_HEADDEF() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13889
	virtual short GetMaxLevel()
	{
		return 4;
	}
	// FOLDED: fn_13944
	virtual short GetSPCost(short level)
	{
		return 0x3c;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
