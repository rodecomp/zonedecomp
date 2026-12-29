// SK_EL_WATER_SCREEN: an elemental's skill type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_EL_WATER_SCREEN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetEFSTLifeTM(int in_SKLevel) const;
	int GetCostSPAmount(int in_SKLevel) const;
};
