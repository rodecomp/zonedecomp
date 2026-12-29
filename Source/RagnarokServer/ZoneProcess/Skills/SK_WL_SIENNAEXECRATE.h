// SK_WL_SIENNAEXECRATE: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class SK_WL_SIENNAEXECRATE : public CSkillTypeInfo2
{
public:
	int GetApplyEFSTrange(int in_SKLevel) const;
	int GetSTONECURSElifeTM(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
