// SK_DA_NUETRALIZE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_NUETRALIZE : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006056D3
	// FUNCTION: fn_12637
	SK_DA_NUETRALIZE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
