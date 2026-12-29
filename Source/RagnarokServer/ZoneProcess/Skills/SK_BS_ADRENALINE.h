// SK_BS_ADRENALINE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_BLACKSMITH.h"

class SK_BS_ADRENALINE : public SK_BLACKSMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006173F7
	// FUNCTION: fn_13962
	virtual short GetSPCost(short level)
	{
		return level * 3 + 0x11;
	}
};
