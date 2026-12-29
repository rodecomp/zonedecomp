// SK_ALL_BUYING_STORE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo.h"

class SK_ALL_BUYING_STORE : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13888
	virtual short GetMaxLevel()
	{
		return 2;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
