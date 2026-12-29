// SK_WZ_WATERBALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_WATERBALL : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617A92
	// FUNCTION: fn_14067
	virtual short GetSPCost(short level)
	{
		if (level >= 4) return 25;
		if (level >= 2) return 20;
		return 15;
	}
	// FOLDED: fn_13924
	virtual short GetPreDelayTime(short level)
	{
		return level * 1000;
	}
};
