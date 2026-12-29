// SK_CH_PALMSTRIKE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CHAMPION.h"

class SK_CH_PALMSTRIKE : public SK_CHAMPION
{
public:
	// OFFSET: 0x00604F43
	// FUNCTION: fn_12593
	SK_CH_PALMSTRIKE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13874
	virtual short GetSPCost(short level)
	{
		return level * 2;
	}
};
