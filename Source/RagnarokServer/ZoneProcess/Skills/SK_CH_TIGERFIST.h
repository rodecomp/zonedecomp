// SK_CH_TIGERFIST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CHAMPION.h"

class SK_CH_TIGERFIST : public SK_CHAMPION
{
public:
	// OFFSET: 0x00604F9B
	// FUNCTION: fn_12595
	SK_CH_TIGERFIST() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13950
	virtual short GetSPCost(short level)
	{
		return level * 3 + 10;
	}
};
