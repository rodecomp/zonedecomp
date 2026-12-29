// SK_PR_MAGNUS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_MAGNUS : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006178BB
	// FUNCTION: fn_14038
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x26;
	}
	// OFFSET: 0x006171C4
	// FUNCTION: fn_13927
	virtual short GetPreDelayTime(short level)
	{
		return 15000;
	}
	// FOLDED: fn_13894
	virtual short GetPostDelayTM(short level)
	{
		return 4000;
	}
};
