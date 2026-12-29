// SK_NJ_HUUJIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_HUUJIN : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13955
	virtual short GetSPCost(short level)
	{
		return level * 2 + 10;
	}
	// FOLDED: fn_13910
	virtual short GetPreDelayTime(short level)
	{
		return (level + 1) * 500;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
