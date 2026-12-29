// SK_DE_AURA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_AURA : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605B93
	// FUNCTION: fn_12659
	SK_DE_AURA() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617540
	// FUNCTION: fn_13982
	virtual short GetSPCost(short level)
	{
		return (17 - level) * 5;
	}
};
