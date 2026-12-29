// SK_CG_TAROTCARD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CG_COMMON.h"

class SK_CG_TAROTCARD : public SK_CG_COMMON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 40;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
