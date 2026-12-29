// SK_RK_DRAGONBREATH: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RK_DRAGONBREATH : public CSkillTypeInfo2
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4);
	// OFFSET: 0x00668887
	// FUNCTION: fn_15293
	virtual void Init() { this->AddFlag(0x100); }  // ASB6 0x5e4a4b
};
