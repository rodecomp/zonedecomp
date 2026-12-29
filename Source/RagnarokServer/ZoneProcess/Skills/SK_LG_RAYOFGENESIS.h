// SK_LG_RAYOFGENESIS: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_RAYOFGENESIS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetNeedHPPercent(int in_SKLevel) const;
	int GetSplashRange(int in_SKLevel);
};
