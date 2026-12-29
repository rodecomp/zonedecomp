// SK_WL_HELLINFERNO: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class SK_WL_HELLINFERNO : public CSkillTypeInfo2
{
public:
	int GetBURNNINGSuccessPermil(int in_SKLevel) const;
	int GetBURNNINGLifeTM(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
};
