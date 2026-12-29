// SK_SR_RIDEINLIGHTNING: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_SR_RIDEINLIGHTNING : public CSkillTypeInfo2
{
public:
	// derives from CSkillTypeInfo2 in the base build (RTTI); its OnMsg is identical to
	// CSkillTypeInfo_ThirdJob_Ground's (one ICF copy)
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int spCost, int postionData,
		MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetRadiusRange(int in_SKLevel) const;
	int GetReduceSpiritsCnt(int in_SKLevel) const;
	int GetIncATKpercentWhenWINDpropertyWeapon(int in_SKLevel) const;
};
