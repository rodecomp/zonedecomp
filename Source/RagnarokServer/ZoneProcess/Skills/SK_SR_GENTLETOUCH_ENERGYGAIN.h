// SK_SR_GENTLETOUCH_ENERGYGAIN: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_SR_GENTLETOUCH_ENERGYGAIN : public CSkillTypeInfo2
{
public:
	// derives from CSkillTypeInfo2 in the base build (RTTI); its OnMsg is identical to
	// CSkillTypeInfo_ThirdJob_Operate's (one ICF copy)
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetReduceHPpercent(int in_SKLevel) const;
	int GetGainPercent(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};
