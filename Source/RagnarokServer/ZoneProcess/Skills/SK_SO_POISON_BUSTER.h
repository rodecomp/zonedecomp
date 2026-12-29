// SK_SO_POISON_BUSTER: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_POISON_BUSTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_02963
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const
	{
		return 1;
	}
	int GetApplyRadiusRange(int in_SKLevel) const;
};
