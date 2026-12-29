// SK_HW_SOULDRAIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_SOULDRAIN : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608F7C
	// FUNCTION: fn_12887
	SK_HW_SOULDRAIN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
};
