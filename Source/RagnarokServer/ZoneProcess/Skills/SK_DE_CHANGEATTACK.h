// SK_DE_CHANGEATTACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_CHANGEATTACK : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00605C6F
	// FUNCTION: fn_12664
	SK_DE_CHANGEATTACK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617570
	// FUNCTION: fn_13985
	virtual short GetSPCost(short level)
	{
		return (9 - level) * 10;
	}
	// FOLDED: fn_13906
	virtual short GetPreDelayTime(short level)
	{
		return (8 - level) * 1000;
	}
};
