// SK_LG_REFLECTDAMAGE: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_REFLECTDAMAGE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetDelayTime(int in_SKLevel) const;
	int GetReflectPercent(int in_SKLevel) const;
	int GetReduceSPValue(int in_SKLevel) const;
	int GetSuccessRate(int in_SKLevel) const;
	int GetDamageCountToSkillOff(int in_SKLevel) const;
};
