// SK_LG_PINPOINTATTACK: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "Skills/CSkillTypeInfo_ThirdJob_Attack.h"

class SK_LG_PINPOINTATTACK : public CSkillTypeInfo_ThirdJob_Attack
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
