// SK_ASC_METEORASSAULT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ASSASSINCROSS.h"

class SK_ASC_METEORASSAULT : public SK_ASSASSINCROSS
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
	// FOLDED: fn_13950
	virtual short GetSPCost(short level)
	{
		return level * 3 + 10;
	}
};
