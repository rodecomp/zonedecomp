// SK_RK_HUNDREDSPEAR: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RK_HUNDREDSPEAR : public CSkillTypeInfo2
{
public:
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
};
