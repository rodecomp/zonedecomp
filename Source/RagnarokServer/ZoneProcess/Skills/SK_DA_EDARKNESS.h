// SK_DA_EDARKNESS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_EDARKNESS : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006054EF
	// FUNCTION: fn_12626
	SK_DA_EDARKNESS() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006174A1
	// FUNCTION: fn_13973
	virtual short GetSPCost(short level)
	{
		return 1300 - level * 200;
	}
	// OFFSET: 0x00616FF1
	// FUNCTION: fn_13905
	virtual short GetPreDelayTime(short level)
	{
		return 15000 - level * 2000;
	}
};
