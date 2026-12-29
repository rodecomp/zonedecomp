// SK_CG_MARIONETTE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CG_COMMON.h"

class SK_CG_MARIONETTE : public SK_CG_COMMON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02904
	virtual short GetSPCost(short level)
	{
		return 100;
	}
};
