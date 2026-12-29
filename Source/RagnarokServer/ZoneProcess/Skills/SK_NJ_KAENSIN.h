// SK_NJ_KAENSIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_KAENSIN : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13953
	virtual short GetSPCost(short level)
	{
		return 0x19;
	}
	// OFFSET: 0x006171B1
	// FUNCTION: fn_13926
	virtual short GetPreDelayTime(short level)
	{
		return (0xd - level) * 500;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
