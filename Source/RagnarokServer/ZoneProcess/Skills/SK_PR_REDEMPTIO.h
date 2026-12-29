// SK_PR_REDEMPTIO: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_REDEMPTIO : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x006178CC
	// FUNCTION: fn_14039
	virtual short GetSPCost(short level)
	{
		return 400;
	}
	// FOLDED: fn_13894
	virtual short GetPreDelayTime(short level)
	{
		return 4000;
	}
};
