// SK_TF_THROWSTONE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_THIEF.h"

class SK_TF_THROWSTONE : public SK_THIEF
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13883
	virtual short GetSPCost(short level)
	{
		return 2;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
	// FOLDED: fn_02904
	virtual short GetPostDelayTM(short level)
	{
		return 100;
	}
};
