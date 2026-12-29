// SK_CR_GRANDCROSS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_GRANDCROSS : public SK_CRUSADER
{
public:
	// OFFSET: 0x00605153
	// FUNCTION: fn_12605
	SK_CR_GRANDCROSS() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
	// OFFSET: 0x00617443
	// FUNCTION: fn_13967
	virtual short GetSPCost(short level)
	{
		return level * 7 + 30;
	}
};
