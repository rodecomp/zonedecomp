// SK_DA_TIMEOUT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_TIMEOUT : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006057DB
	// FUNCTION: fn_12643
	SK_DA_TIMEOUT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// OFFSET: 0x0061750B
	// FUNCTION: fn_13979
	virtual short GetSPCost(short level)
	{
		return 700 - level * 200;
	}
	// OFFSET: 0x00617019
	// FUNCTION: fn_13907
	virtual short GetPreDelayTime(short level)
	{
		return 7000 - level * 2000;
	}
};
