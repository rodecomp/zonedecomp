// SK_CR_AUTOGUARD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_AUTOGUARD : public SK_CRUSADER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061737D
	// FUNCTION: fn_13955
	virtual short GetSPCost(short level)
	{
		return level * 2 + 10;
	}
};
