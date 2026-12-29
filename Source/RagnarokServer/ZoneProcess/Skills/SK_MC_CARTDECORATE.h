// SK_MC_CARTDECORATE: a skill's type information (base build PDB).
#pragma once

#include <vector>
#include "SkillTypeInfo2.h"

class SK_MC_CARTDECORATE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	std::vector<unsigned char> GetSelectCartArray(int in_Type) const;
};
