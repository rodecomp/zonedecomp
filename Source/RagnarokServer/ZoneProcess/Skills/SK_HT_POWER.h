// SK_HT_POWER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ARCHER.h"

class SK_HT_POWER : public SK_ARCHER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14118
	virtual int IsAvailableJob(short job)
	{
		return (job == JT_HUNTER);
	}
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13942
	virtual short GetSPCost(short level)
	{
		return 0xc;
	}
};
