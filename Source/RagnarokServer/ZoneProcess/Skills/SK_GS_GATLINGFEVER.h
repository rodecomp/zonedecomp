// SK_GS_GATLINGFEVER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_GUNSLINGER.h"

class SK_GS_GATLINGFEVER : public SK_GUNSLINGER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617608
	// FUNCTION: fn_13995
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x1c;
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
