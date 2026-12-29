// SK_MO_EXTREMITYFIST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MONK.h"

class SK_MO_EXTREMITYFIST : public SK_MONK
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_07693
	virtual short GetSPCost(short level)
	{
		return 1;
	}
	// FOLDED: fn_13908
	virtual short GetPreDelayTime(short level)
	{
		return (9 - level) * 500;
	}
};
