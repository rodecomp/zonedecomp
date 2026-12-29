// SK_HP_MANARECHARGE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHPRIEST.h"

class SK_HP_MANARECHARGE : public SK_HIGHPRIEST
{
public:
	// OFFSET: 0x00608A28
	// FUNCTION: fn_12856
	SK_HP_MANARECHARGE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
};
