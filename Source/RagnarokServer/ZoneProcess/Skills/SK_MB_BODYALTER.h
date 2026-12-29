// SK_MB_BODYALTER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_BODYALTER : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A302
	// FUNCTION: fn_12971
	SK_MB_BODYALTER() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
};
