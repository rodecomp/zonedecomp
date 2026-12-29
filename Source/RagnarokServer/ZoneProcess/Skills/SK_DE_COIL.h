// SK_DE_COIL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_COIL : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605C9B
	// FUNCTION: fn_12665
	SK_DE_COIL() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617580
	// FUNCTION: fn_13986
	virtual short GetSPCost(short level)
	{
		return level * 2 + 6;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
