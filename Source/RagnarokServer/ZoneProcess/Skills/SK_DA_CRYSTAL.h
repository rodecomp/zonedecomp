// SK_DA_CRYSTAL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_CRYSTAL : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060543F
	// FUNCTION: fn_12622
	SK_DA_CRYSTAL() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_07693
	virtual short GetSPCost(short level)
	{
		return 1;
	}
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{ return 0; }
};
