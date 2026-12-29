// SK_GN_TRAINING_SWORD: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_TRAINING_SWORD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetPlusATKAmount(int in_SKLevel) const;
	int GetPlusHitSuccessValueAmount(int in_SKLevel) const;
};
