// SK_LG_HESPERUSLIT: a third job skill's type information (base build PDB).
#pragma once

#include "Skills/CSkillTypeInfo_ThirdJob_Attack.h"

class SK_LG_HESPERUSLIT : public CSkillTypeInfo_ThirdJob_Attack
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
