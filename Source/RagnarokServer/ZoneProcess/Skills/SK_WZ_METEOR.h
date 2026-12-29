// SK_WZ_METEOR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_METEOR : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A39
	// FUNCTION: fn_14062
	virtual short GetSPCost(short level)
	{
		if (level % 2) return ((level + 1) / 2 + 1) * 10;
		return level / 2 * 10 + 14;
	}
	// FOLDED: fn_13927
	virtual short GetPreDelayTime(short level)
	{
		return 15000;
	}
	// OFFSET: 0x00616F54
	// FUNCTION: fn_13895
	virtual short GetPostDelayTM(short level)
	{
		return (level / 2 + 2) * 1000;
	}
};
