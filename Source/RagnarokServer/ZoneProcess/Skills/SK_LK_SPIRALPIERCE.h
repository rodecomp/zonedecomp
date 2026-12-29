// SK_LK_SPIRALPIERCE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LORDKNIGHT.h"

class SK_LK_SPIRALPIERCE : public SK_LORDKNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13951
	virtual short GetSPCost(short level)
	{
		return (level + 5) * 3;
	}
	// OFFSET: 0x00617092
	// FUNCTION: fn_13914
	virtual short GetPreDelayTime(short level)
	{
		if (level == 5) return 1000;
		return level * 200 + 100;
	}
};
