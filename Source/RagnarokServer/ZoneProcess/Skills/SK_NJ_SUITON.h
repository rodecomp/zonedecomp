// SK_NJ_SUITON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_SUITON : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14024
	virtual short GetSPCost(short level)
	{
		return (level + 4) * 3;
	}
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
	// FOLDED: fn_13893
	virtual short GetPostDelayTM(short level)
	{
		return 2000;
	}
};
