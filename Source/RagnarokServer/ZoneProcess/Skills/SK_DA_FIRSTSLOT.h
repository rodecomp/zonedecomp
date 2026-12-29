// SK_DA_FIRSTSLOT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_FIRSTSLOT : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006055CB
	// FUNCTION: fn_12631
	SK_DA_FIRSTSLOT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174DB
	// FUNCTION: fn_13976
	virtual short GetSPCost(short level)
	{
		return (11 - level) * 10;
	}
	// FOLDED: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
};
