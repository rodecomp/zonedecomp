// SK_DA_EGUARDIAN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_EGUARDIAN : public SK_COLLECTOR
{
public:
	// OFFSET: 0x0060551B
	// FUNCTION: fn_12627
	SK_DA_EGUARDIAN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174B6
	// FUNCTION: fn_13974
	virtual short GetSPCost(short level)
	{
		return 1500 - level * 200;
	}
	// FOLDED: fn_13905
	virtual short GetPreDelayTime(short level)
	{
		return 15000 - level * 2000;
	}
};
