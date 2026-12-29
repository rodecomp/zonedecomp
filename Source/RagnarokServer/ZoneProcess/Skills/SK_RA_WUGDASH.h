// SK_RA_WUGDASH: a third job skill's type information (base build PDB).
#pragma once

#include "Skills/CSkillTypeInfo_ThirdJob_Operate.h"

class SK_RA_WUGDASH : public CSkillTypeInfo_ThirdJob_Operate
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
