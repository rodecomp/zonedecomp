// SK_HW_MAGICPOWER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_MAGICPOWER : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608F24
	// FUNCTION: fn_12885
	SK_HW_MAGICPOWER() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14004
	virtual short GetSPCost(short level)
	{
		return level * 4 + 10;
	}
};
