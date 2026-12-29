// SK_MB_BODYSTUDY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_BODYSTUDY : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A32E
	// FUNCTION: fn_12972
	SK_MB_BODYSTUDY() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
};
