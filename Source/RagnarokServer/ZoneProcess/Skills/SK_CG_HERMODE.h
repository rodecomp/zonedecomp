// SK_CG_HERMODE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CG_COMMON.h"

class SK_CG_HERMODE : public SK_CG_COMMON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617414
	// FUNCTION: fn_13964
	virtual short GetSPCost(short level)
	{
		return (level + 1) * 10;
	}
};
