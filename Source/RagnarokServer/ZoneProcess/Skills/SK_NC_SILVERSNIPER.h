// SK_NC_SILVERSNIPER: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "Skills/SK_NC_FAW.h"

class SK_NC_SILVERSNIPER : public SK_NC_FAW
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetPlusATKamount(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};
