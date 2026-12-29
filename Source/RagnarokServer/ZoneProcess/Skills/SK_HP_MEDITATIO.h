// SK_HP_MEDITATIO: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHPRIEST.h"

class SK_HP_MEDITATIO : public SK_HIGHPRIEST
{
public:
	// OFFSET: 0x00608A54
	// FUNCTION: fn_12857
	SK_HP_MEDITATIO() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
};
