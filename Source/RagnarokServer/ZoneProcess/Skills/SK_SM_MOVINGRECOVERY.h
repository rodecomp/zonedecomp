// SK_SM_MOVINGRECOVERY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SWORDMAN.h"

class SK_SM_MOVINGRECOVERY : public SK_SWORDMAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
};
