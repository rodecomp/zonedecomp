// SK_CR_PROVIDENCE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_PROVIDENCE : public SK_CRUSADER
{
public:
	// OFFSET: 0x006051AB
	// FUNCTION: fn_12607
	SK_CR_PROVIDENCE() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
};
