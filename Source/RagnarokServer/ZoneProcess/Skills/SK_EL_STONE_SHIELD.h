// SK_EL_STONE_SHIELD: an elemental's skill type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_EL_STONE_SHIELD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetEFSTLifeTM(int in_SKLevel) const;
	int GetCostSPAmount(int in_SKLevel) const;
};
