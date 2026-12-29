// SK_WE_BABY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_WE_BABY : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
	// FOLDED: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
};
