// SK_CR_DEFENDER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_DEFENDER : public SK_CRUSADER
{
public:
	// OFFSET: 0x006050CF
	// FUNCTION: fn_12602
	SK_CR_DEFENDER() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006172F4
	// FUNCTION: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
};
