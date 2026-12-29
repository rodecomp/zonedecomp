// SK_GS_DESPERADO: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_GUNSLINGER.h"

class SK_GS_DESPERADO : public SK_GUNSLINGER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006175E7
	// FUNCTION: fn_13993
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x1e;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
