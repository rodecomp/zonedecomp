// SK_NJ_UTSUSEMI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_UTSUSEMI : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_14011
	virtual short GetSPCost(short level)
	{
		return (level + 3) * 3;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
