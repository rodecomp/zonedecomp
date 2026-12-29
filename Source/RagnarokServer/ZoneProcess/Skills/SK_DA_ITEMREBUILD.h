// SK_DA_ITEMREBUILD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_ITEMREBUILD : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060564F
	// FUNCTION: fn_12634
	SK_DA_ITEMREBUILD() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174FB
	// FUNCTION: fn_13978
	virtual short GetSPCost(short level)
	{
		return (6 - level) * 10;
	}
	// FOLDED: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
};
