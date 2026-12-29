// SK_ALL_CATCRY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"

class SK_ALL_CATCRY : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_02939
	virtual short GetSPCost(short level)
	{
		return 0x32;
	}
};
