// SK_RK_ENCHANTBLADE: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RK_ENCHANTBLADE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetLifeTM(int in_SKLevel) const;
};
