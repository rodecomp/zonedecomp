// SK_CR_HOLYCROSS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_HOLYCROSS : public SK_CRUSADER
{
public:
	// OFFSET: 0x0060517F
	// FUNCTION: fn_12606
	SK_CR_HOLYCROSS() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617451
	// FUNCTION: fn_13968
	virtual short GetSPCost(short level)
	{
		return level + 10;
	}
};
