// SK_PA_PRESSURE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PALADIN.h"

class SK_PA_PRESSURE : public SK_PALADIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617841
	// FUNCTION: fn_14031
	virtual short GetSPCost(short level)
	{
		return (level + 5) * 5;
	}
	// FOLDED: fn_13925
	virtual short GetPreDelayTime(short level)
	{
		return (level + 3) * 500;
	}
};
