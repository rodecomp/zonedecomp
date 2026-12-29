// SK_PR_SLOWPOISON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_SLOWPOISON : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13889
	virtual short GetMaxLevel()
	{
		return 4;
	}
	// OFFSET: 0x006178D4
	// FUNCTION: fn_14040
	virtual short GetSPCost(short level)
	{
		return level * 2 + 4;
	}
};
