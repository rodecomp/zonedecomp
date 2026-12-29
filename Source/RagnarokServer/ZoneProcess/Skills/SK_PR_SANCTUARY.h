// SK_PR_SANCTUARY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_SANCTUARY : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14024
	virtual short GetSPCost(short level)
	{
		return (level + 4) * 3;
	}
	// FOLDED: fn_02948
	virtual short GetPreDelayTime(short level)
	{
		return 5000;
	}
};
