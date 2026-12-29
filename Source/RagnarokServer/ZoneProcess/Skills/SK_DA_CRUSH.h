// SK_DA_CRUSH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_CRUSH : public SK_COLLECTOR
{
public:
	// OFFSET: 0x00605413
	// FUNCTION: fn_12621
	SK_DA_CRUSH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061747F
	// FUNCTION: fn_13971
	virtual short GetSPCost(short level)
	{
		return 150 - level * 20;
	}
	// OFFSET: 0x00616FC9
	// FUNCTION: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
};
