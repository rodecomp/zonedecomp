// SK_DA_SPACE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_COLLECTOR.h"

class SK_DA_SPACE : public SK_COLLECTOR
{
public:
	// OFFSET: 0x006057AF
	// FUNCTION: fn_12642
	SK_DA_SPACE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13977
	virtual short GetSPCost(short level)
	{
		return (7 - level) * 20;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
