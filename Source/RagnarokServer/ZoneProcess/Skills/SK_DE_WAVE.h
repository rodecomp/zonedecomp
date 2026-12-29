// SK_DE_WAVE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_WAVE : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x006061EF
	// FUNCTION: fn_12696
	SK_DE_WAVE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x006175C2
	// FUNCTION: fn_13991
	virtual short GetSPCost(short level)
	{
		return (12 - level) * 5;
	}
};
