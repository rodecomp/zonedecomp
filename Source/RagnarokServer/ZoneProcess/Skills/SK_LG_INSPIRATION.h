// SK_LG_INSPIRATION: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_INSPIRATION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetDelayTime(int in_SKLevel) const;
	int GetReduceHPValue(int in_SKLevel);
	int GetReduceSPValue(int in_SKLevel);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
