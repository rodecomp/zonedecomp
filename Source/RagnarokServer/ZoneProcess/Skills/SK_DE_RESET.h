// SK_DE_RESET: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_RESET : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00606113
	// FUNCTION: fn_12691
	SK_DE_RESET() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x006175AB
	// FUNCTION: fn_13989
	virtual short GetSPCost(short level)
	{
		return 280;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
