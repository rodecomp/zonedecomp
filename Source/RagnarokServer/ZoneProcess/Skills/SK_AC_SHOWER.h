// SK_AC_SHOWER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ARCHER.h"

class SK_AC_SHOWER : public SK_ARCHER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
	// FOLDED: fn_02904
	virtual short GetPostDelayTM(short level)
	{
		return 100;
	}
};
