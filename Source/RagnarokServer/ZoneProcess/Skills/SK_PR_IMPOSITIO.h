// SK_PR_IMPOSITIO: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_IMPOSITIO : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061787A
	// FUNCTION: fn_14035
	virtual short GetSPCost(short level)
	{
		return level * 3 + 56;
	}
};
