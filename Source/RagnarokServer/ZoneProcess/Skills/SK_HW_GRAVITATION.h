// SK_HW_GRAVITATION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHWIZARD.h"

class SK_HW_GRAVITATION : public SK_HIGHWIZARD
{
public:
	// OFFSET: 0x00608ECC
	// FUNCTION: fn_12883
	SK_HW_GRAVITATION() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13958
	virtual short GetSPCost(short level)
	{
		return (level + 5) * 10;
	}
	// FOLDED: fn_02948
	virtual short GetPreDelayTime(short level)
	{
		return 5000;
	}
};
