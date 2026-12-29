// SK_HW_NAPALMVULCAN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_NAPALMVULCAN : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608F50
	// FUNCTION: fn_12886
	SK_HW_NAPALMVULCAN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13965
	virtual short GetSPCost(short level)
	{
		return (level + 2) * 10;
	}
};
