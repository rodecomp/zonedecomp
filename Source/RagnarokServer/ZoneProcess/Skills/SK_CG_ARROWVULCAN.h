// SK_CG_ARROWVULCAN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CG_COMMON.h"

class SK_CG_ARROWVULCAN : public SK_CG_COMMON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_13955
	virtual short GetSPCost(short level)
	{
		return level * 2 + 10;
	}
	// OFFSET: 0x00616FAE
	// FUNCTION: fn_13901
	virtual short GetPreDelayTime(short level)
	{
		return (level + 9) * 200;
	}
};
