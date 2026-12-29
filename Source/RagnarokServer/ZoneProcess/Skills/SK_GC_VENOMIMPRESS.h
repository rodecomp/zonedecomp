// SK_GC_VENOMIMPRESS: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GC_VENOMIMPRESS : public CSkillTypeInfo2
{
public:
	// derives from CSkillTypeInfo2 in the base build (RTTI); its OnMsg is identical to
	// CSkillTypeInfo_ThirdJob_Operate's (one ICF copy)
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetEFSTLifeTM(int in_SKLevel) const;
	int GetPoisonResistPercent(int in_SKLevel) const;
};
