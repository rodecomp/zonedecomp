// SK_AB_EXPIATIO: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_AB_EXPIATIO : public CSkillTypeInfo2
{
public:
	int GetIgnoreDEFPercent(int in_SKLevel) const;
	int GetIgnoreMDEFPercent(int in_SKLevel) const { return this->GetData(0x272c, in_SKLevel); }  // 0x46484d, name ours
	int GetLifeTime(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
