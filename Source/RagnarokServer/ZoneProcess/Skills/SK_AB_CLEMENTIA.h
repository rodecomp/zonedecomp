// SK_AB_CLEMENTIA: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_AB_CLEMENTIA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};
