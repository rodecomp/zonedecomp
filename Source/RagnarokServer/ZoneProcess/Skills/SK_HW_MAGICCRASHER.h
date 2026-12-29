// SK_HW_MAGICCRASHER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_MAGICCRASHER : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608EF8
	// FUNCTION: fn_12884
	SK_HW_MAGICCRASHER() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_14001
	virtual short GetSPCost(short level)
	{
		return 8;
	}
	// FOLDED: fn_02928
	virtual short GetPreDelayTime(short level)
	{
		return 300;
	}
};
