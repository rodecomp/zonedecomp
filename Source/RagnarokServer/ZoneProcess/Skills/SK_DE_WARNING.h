// SK_DE_WARNING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_WARNING : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00606197
	// FUNCTION: fn_12694
	SK_DE_WARNING() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_02939
	virtual short GetSPCost(short level)
	{
		return 0x32;
	}
	// OFFSET: 0x0061702E
	// FUNCTION: fn_13908
	virtual short GetPreDelayTime(short level)
	{
		return (9 - level) * 500;
	}
};
