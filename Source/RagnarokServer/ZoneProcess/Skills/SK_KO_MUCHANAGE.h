// SK_KO_MUCHANAGE: a skill's type information (base build PDB; SkillTypeInfoUpperExt_Kagerou_Oboro.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_KO_MUCHANAGE : public CSkillTypeInfo2
{
public:
	int GetCostZeny(int in_SKLevel) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
