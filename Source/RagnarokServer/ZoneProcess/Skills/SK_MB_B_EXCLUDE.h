// SK_MB_B_EXCLUDE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_EXCLUDE : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A3B2
	// FUNCTION: fn_12975
	SK_MB_B_EXCLUDE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006176C2
	// FUNCTION: fn_14010
	virtual short GetSPCost(short level)
	{
		return (10 - level) * 20;
	}
	// FOLDED: fn_13904
	virtual short GetPreDelayTime(short level)
	{
		return (7 - level) * 5000;
	}
};
