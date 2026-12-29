// SK_WL_RADIUS: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class SK_WL_RADIUS : public CSkillTypeInfo2
{
public:
	int GetReduceSpellFixedCastingPercent(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetAddSkillRange(int in_SKLevel) const;
};
