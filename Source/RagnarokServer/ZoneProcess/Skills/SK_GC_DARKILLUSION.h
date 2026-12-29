// SK_GC_DARKILLUSION: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GC_DARKILLUSION : public CSkillTypeInfo2
{
public:
	// derives from CSkillTypeInfo2 in the base build (RTTI); its OnMsg is identical to
	// CSkillTypeInfo_ThirdJob_Attack's (one ICF copy)
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetCROSSIMPACTgenerationPercent(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
