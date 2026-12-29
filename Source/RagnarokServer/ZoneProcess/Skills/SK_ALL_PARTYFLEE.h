// SK_ALL_PARTYFLEE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"

class SK_ALL_PARTYFLEE : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_07693
	virtual short GetSPCost(short level)
	{
		return 1;
	}
};
