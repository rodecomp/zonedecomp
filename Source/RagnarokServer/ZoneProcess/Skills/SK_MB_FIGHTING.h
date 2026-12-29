// SK_MB_FIGHTING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_FIGHTING : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A4BA
	// FUNCTION: fn_12981
	SK_MB_FIGHTING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
