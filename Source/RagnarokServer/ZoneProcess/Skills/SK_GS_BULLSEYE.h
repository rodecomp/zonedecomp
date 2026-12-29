// SK_GS_BULLSEYE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_GUNSLINGER.h"

class SK_GS_BULLSEYE : public SK_GUNSLINGER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 0x1e;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
