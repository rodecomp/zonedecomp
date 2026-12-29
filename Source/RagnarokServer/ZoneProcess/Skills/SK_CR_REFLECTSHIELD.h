// SK_CR_REFLECTSHIELD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_REFLECTSHIELD : public SK_CRUSADER
{
public:
	// OFFSET: 0x006051D7
	// FUNCTION: fn_12608
	SK_CR_REFLECTSHIELD() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061745E
	// FUNCTION: fn_13969
	virtual short GetSPCost(short level)
	{
		return (level + 6) * 5;
	}
};
