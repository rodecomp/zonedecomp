// SK_ALL_TIMEIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_ALL_TIMEIN : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060382A
	// FUNCTION: fn_12472
	SK_ALL_TIMEIN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02904
	virtual short GetSPCost(short level)
	{
		return 100;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
