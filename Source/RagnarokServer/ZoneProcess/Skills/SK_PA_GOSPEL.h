// SK_PA_GOSPEL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PALADIN.h"

class SK_PA_GOSPEL : public SK_PALADIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061782C
	// FUNCTION: fn_14030
	virtual short GetSPCost(short level)
	{
		return level > 5 ? 100 : 80;
	}
};
