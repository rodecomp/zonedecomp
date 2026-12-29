// SK_WL_FREEZE_SP: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class CPC;

class SK_WL_FREEZE_SP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetReduceSPper10sec(int in_SKLevel) const;
	int GetMaxPreservationPoint(CPC* in_cpPlayer, int in_SKLevel) const;
};
