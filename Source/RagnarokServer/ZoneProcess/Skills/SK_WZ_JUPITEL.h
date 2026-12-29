// SK_WZ_JUPITEL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_JUPITEL : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13962
	virtual short GetSPCost(short level)
	{
		return level * 3 + 0x11;
	}
	// OFFSET: 0x0061729F
	// FUNCTION: fn_13937
	virtual short GetPreDelayTime(short level)
	{
		return (level + 4) * 500;
	}
};
