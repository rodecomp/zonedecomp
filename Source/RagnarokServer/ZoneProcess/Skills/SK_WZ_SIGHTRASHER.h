// SK_WZ_SIGHTRASHER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_SIGHTRASHER : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A6A
	// FUNCTION: fn_14064
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x21;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
