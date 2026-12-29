// SK_HP_ASSUMPTIO: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHPRIEST.h"

class SK_HP_ASSUMPTIO : public SK_HIGHPRIEST
{
public:
	// OFFSET: 0x006089D0
	// FUNCTION: fn_12854
	SK_HP_ASSUMPTIO() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13964
	virtual short GetSPCost(short level)
	{
		return (level + 1) * 10;
	}
	// OFFSET: 0x00617058
	// FUNCTION: fn_13910
	virtual short GetPreDelayTime(short level)
	{
		return (level + 1) * 500;
	}
};
