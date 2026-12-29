// SK_MB_PETPITCHER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_PETPITCHER : public SK_GANGSI
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x0061773A
	// FUNCTION: fn_14017
	virtual short GetSPCost(short level)
	{
		return 11 - level;
	}
	// OFFSET: 0x006170FE
	// FUNCTION: fn_13918
	virtual short GetPreDelayTime(short level)
	{
		if (level <= 5) return 1000;
		return 500;
	}
};
