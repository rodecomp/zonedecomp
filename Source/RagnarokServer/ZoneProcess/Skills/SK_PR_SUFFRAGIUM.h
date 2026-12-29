// SK_PR_SUFFRAGIUM: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_SUFFRAGIUM : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// OFFSET: 0x006178E5
	// FUNCTION: fn_14041
	virtual short GetSPCost(short level)
	{
		return level * 12 + 33;
	}
};
