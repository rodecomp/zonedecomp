// SK_LG_EARTHDRIVE: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_EARTHDRIVE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetSplashRange(int in_SKLevel);
	int GetAttackCount(int in_SKLevel);
	int GetPenaltyPercent(int in_SKLevel);
	int GetDelayTime(int in_SKLevel);
};
