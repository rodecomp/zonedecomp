// SK_HW_GANBANTEIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_GANBANTEIN : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608EA0
	// FUNCTION: fn_12882
	SK_HW_GANBANTEIN() {}
	virtual void Init();
	// FOLDED: fn_00608
	virtual bool IsWarningPlane() { return true; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 40;
	}
	// FOLDED: fn_02947
	virtual short GetPreDelayTime(short level)
	{
		return 3000;
	}
};
