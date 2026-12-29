// SK_MB_M_GAIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_M_GAIN : public SK_GANGSI
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_07693
	virtual short GetSPCost(short level)
	{
		return 1;
	}
	// FOLDED: fn_13915
	virtual short GetPreDelayTime(short level)
	{
		return (12 - level) * 200;
	}
};
