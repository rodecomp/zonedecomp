// SK_KO_HAPPOKUNAI: a skill's type information (base build PDB; SkillTypeInfoUpperExt_Kagerou_Oboro.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_KO_HAPPOKUNAI : public CSkillTypeInfo2
{
public:
	int GetApplyRadiusRange(int in_SKLevel) const;
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
