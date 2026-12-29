// SK_PR_LEXAETERNA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_LEXAETERNA : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
};
