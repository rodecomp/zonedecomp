// SK_AL_HOLYLIGHT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_HOLYLIGHT : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
	// FOLDED: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
};
