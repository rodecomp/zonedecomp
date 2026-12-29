// SK_NJ_RAIGEKISAI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_RAIGEKISAI : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061781B
	// FUNCTION: fn_14029
	virtual short GetSPCost(short level)
	{
		return level * 4 + 0xc;
	}
	// FOLDED: fn_13894
	virtual short GetPreDelayTime(short level)
	{
		return 4000;
	}
};
