// SK_MB_B_GAIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_GAIN : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A3DE
	// FUNCTION: fn_12976
	SK_MB_B_GAIN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x006176D2
	// FUNCTION: fn_14011
	virtual short GetSPCost(short level)
	{
		return (level + 3) * 3;
	}
	// OFFSET: 0x006170B2
	// FUNCTION: fn_13915
	virtual short GetPreDelayTime(short level)
	{
		return (12 - level) * 200;
	}
};
