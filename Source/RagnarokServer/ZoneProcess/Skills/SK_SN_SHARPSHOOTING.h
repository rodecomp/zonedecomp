// SK_SN_SHARPSHOOTING: a skill's type information (base build PDB; SkillTypeInfo2_2_2_.cpp makes Init and OnMsg).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SNIPER.h"

class SK_SN_SHARPSHOOTING : public SK_SNIPER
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
	// FOLDED: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
};
