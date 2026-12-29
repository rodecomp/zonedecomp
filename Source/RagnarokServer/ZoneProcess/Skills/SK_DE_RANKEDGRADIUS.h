// SK_DE_RANKEDGRADIUS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_RANKEDGRADIUS : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00606063
	// FUNCTION: fn_12687
	SK_DE_RANKEDGRADIUS() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_02906
	virtual short GetSPCost(short level)
	{
		return 0x14;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
