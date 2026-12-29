// SK_WL_CHAINLIGHTNING_ATK: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class CPC;

class SK_WL_CHAINLIGHTNING_ATK : public CSkillTypeInfo2
{
public:
	CCharacter* SelectTarget(CPC* in_cpCaster, CCharacter* in_cpTarget);
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID,
	int spCost, MSGpar::CVar par4);
};
