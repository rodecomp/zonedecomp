// SK_WS_MELTDOWN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WHITESMITH.h"

class SK_WS_MELTDOWN : public SK_WHITESMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x00617A08
	// FUNCTION: fn_14059
	virtual short GetSPCost(short level)
	{
		return ((level + 1) / 2 + 4) * 10;
	}
	// OFFSET: 0x00617251
	// FUNCTION: fn_13934
	virtual short GetPreDelayTime(short level)
	{
		return level == 10 ? 10 : (level + 1) / 2 + 4;
	}
};
