// SK_GD_ITEMEMERGENCYCALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"

class SK_GD_ITEMEMERGENCYCALL : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// FOLDED: fn_07693
	virtual int IsAvailableJob(short job)
	{
		return 1;
	}
};
