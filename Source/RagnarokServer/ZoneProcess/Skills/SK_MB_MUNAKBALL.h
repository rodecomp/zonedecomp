// SK_MB_MUNAKBALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_MUNAKBALL : public SK_GANGSI
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_02906
	virtual short GetSPCost(short level)
	{
		return 0x14;
	}
	// OFFSET: 0x006170D8
	// FUNCTION: fn_13917
	virtual short GetPreDelayTime(short level)
	{
		if (level <= 4) return 1500;
		if (level <= 8) return 1000;
		return 500;
	}
};
