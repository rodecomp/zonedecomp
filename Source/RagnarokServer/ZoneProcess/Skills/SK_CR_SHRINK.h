// SK_CR_SHRINK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_SHRINK : public SK_CRUSADER
{
public:
	// OFFSET: 0x0060525B
	// FUNCTION: fn_12611
	SK_CR_SHRINK() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
};
