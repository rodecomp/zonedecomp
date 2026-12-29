// SK_AL_TELEPORT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_TELEPORT : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13888
	virtual short GetMaxLevel()
	{
		return 2;
	}
	virtual short GetSPCost(short level);
	// OFFSET: 0x00616F98
	// FUNCTION: fn_13900
	virtual short GetPreDelayTime(short level)
	{
		return level == 4 ? 5000 : 0;
	}
};
