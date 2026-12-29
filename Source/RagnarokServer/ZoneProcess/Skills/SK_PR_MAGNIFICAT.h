// SK_PR_MAGNIFICAT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_MAGNIFICAT : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617377
	// FUNCTION: fn_13954
	virtual short GetSPCost(short level)
	{
		return 0x28;
	}
	// OFFSET: 0x00616F4C
	// FUNCTION: fn_13894
	virtual short GetPreDelayTime(short level)
	{
		return 4000;
	}
};
