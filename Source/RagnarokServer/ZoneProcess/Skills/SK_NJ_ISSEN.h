// SK_NJ_ISSEN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_ISSEN : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006177EA
	// FUNCTION: fn_14026
	virtual short GetSPCost(short level)
	{
		return (level + 10) * 5;
	}
	// FOLDED: fn_02947
	virtual short GetPostDelayTM(short level)
	{
		return 3000;
	}
};
