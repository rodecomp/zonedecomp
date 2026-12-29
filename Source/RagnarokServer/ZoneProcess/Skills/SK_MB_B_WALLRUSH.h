// SK_MB_B_WALLRUSH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_WALLRUSH : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A436
	// FUNCTION: fn_12978
	SK_MB_B_WALLRUSH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x006176F6
	// FUNCTION: fn_14013
	virtual short GetSPCost(short level)
	{
		return level + 8;
	}
};
