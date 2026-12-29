// SK_CR_TRUST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_TRUST : public SK_CRUSADER
{
public:
	// OFFSET: 0x006052DF
	// FUNCTION: fn_12614
	SK_CR_TRUST() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
};
