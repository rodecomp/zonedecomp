// SK_MO_COMBOFINISH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MONK.h"

class SK_MO_COMBOFINISH : public SK_MONK
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006177BD
	// FUNCTION: fn_14023
	virtual short GetSPCost(short level)
	{
		return level + 2;
	}
};
