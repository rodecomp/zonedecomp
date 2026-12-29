// SK_SR_KNUCKLEARROW: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_SR_KNUCKLEARROW : public CSkillTypeInfo2
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	// derives from CSkillTypeInfo2 in the base build (RTTI); its OnMsg is identical to
	// CSkillTypeInfo_ThirdJob_Attack's (one ICF copy)
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetKnockbackDistance(int in_SKLevel) const;
	int GetNeedSpiritCount(int in_SKLevel) const;  // 0x6764dc; name ours
};
