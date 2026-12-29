// SK_WZ_SIGHTBLASTER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_SIGHTBLASTER : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 0x28;
	}
	// FOLDED: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
};
