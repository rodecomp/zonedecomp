// SK_BS_OVERTHRUST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_BLACKSMITH.h"

class SK_BS_OVERTHRUST : public SK_BLACKSMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617405
	// FUNCTION: fn_13963
	virtual short GetSPCost(short level)
	{
		return (10 - level) * 2;
	}
};
