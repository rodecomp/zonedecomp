// SK_MB_M_GATHERING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_M_GATHERING : public SK_GANGSI
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617717
	// FUNCTION: fn_14015
	virtual short GetSPCost(short level)
	{
		return (17 - level) * 2;
	}
	// FOLDED: fn_13897
	virtual short GetPreDelayTime(short level)
	{ return 10000; }
};
