// SK_MB_B_DRIFT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_DRIFT : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A35A
	// FUNCTION: fn_12973
	SK_MB_B_DRIFT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13978
	virtual short GetSPCost(short level)
	{
		return (6 - level) * 10;
	}
};
