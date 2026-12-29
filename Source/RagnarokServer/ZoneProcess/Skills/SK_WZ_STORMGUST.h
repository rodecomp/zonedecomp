// SK_WZ_STORMGUST: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_STORMGUST : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A7B
	// FUNCTION: fn_14065
	virtual short GetSPCost(short level)
	{
		return 0x4e;
	}
	// OFFSET: 0x006172B2
	// FUNCTION: fn_13938
	virtual short GetPreDelayTime(short level)
	{
		return (level + 5) * 1000;
	}
	// FOLDED: fn_02948
	virtual short GetPostDelayTM(short level)
	{
		return 5000;
	}
};
