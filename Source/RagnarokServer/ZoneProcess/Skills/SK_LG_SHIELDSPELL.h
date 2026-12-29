// SK_LG_SHIELDSPELL: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "Skills/CSkillTypeInfo_ThirdJob_Operate.h"

class SK_LG_SHIELDSPELL : public CSkillTypeInfo_ThirdJob_Operate
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
