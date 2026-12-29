// SK_AB_LAUDARAMUS: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_AB_LAUDARAMUS : public CSkillTypeInfo2
{
public:
	int GetDeBuffApplyPercent(int in_SKLevel) const;
	int GetLUKplusTime(int in_SKLevel) const;
	int GetLUKplusValue(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
