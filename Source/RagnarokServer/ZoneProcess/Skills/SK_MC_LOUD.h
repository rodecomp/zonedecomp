// SK_MC_LOUD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MERCHANT.h"

class SK_MC_LOUD : public SK_MERCHANT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_14001
	virtual short GetSPCost(short level)
	{
		return 8;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
};
