// SK_SL_KAAHI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_KAAHI : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
	// FOLDED: fn_00180
	virtual short GetPreDelayTime(short level)
	{ return 0; }
};
