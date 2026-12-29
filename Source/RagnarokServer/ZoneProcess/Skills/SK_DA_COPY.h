// SK_DA_COPY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_COPY : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006053E7
	// FUNCTION: fn_12620
	SK_DA_COPY() {}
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
	// OFFSET: 0x00616FC1
	// FUNCTION: fn_13902
	virtual short GetPreDelayTime(short level)
	{
		return 20000;
	}
};
