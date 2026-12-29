// SK_PA_SHIELDCHAIN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PALADIN.h"

class SK_PA_SHIELDCHAIN : public SK_PALADIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// 0x6595e6
	// OFFSET: 0x006595E6
	// FUNCTION: fn_14572
	virtual short GetAttackRange(int level)
	{
		if (level < 3)
			return 7;
		if (level < 5)
			return 9;
		return 11;
	}
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617851
	// FUNCTION: fn_14032
	virtual short GetSPCost(short level)
	{
		return level * 3 + 25;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
