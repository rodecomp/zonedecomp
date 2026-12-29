// SK_AM_TWILIGHT2: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_AM_TWILIGHT2 : public SK_LINKER
{
public:
	// OFFSET: 0x00603F36
	// FUNCTION: fn_12513
	SK_AM_TWILIGHT2() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02946
	virtual short GetSPCost(short level)
	{
		return 200;
	}
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
};
