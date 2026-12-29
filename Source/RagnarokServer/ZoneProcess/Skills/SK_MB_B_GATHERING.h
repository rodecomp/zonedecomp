// SK_MB_B_GATHERING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_GATHERING : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A40A
	// FUNCTION: fn_12977
	SK_MB_B_GATHERING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x006176E2
	// FUNCTION: fn_14012
	virtual short GetSPCost(short level)
	{
		return 19 - level * 2;
	}
	// FOLDED: fn_13897
	virtual short GetPreDelayTime(short level)
	{ return 10000; }
};
