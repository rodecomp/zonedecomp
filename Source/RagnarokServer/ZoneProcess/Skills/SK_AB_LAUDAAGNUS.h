// SK_AB_LAUDAAGNUS: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_AB_LAUDAAGNUS : public CSkillTypeInfo2
{
public:
	int GetDeBuffApplyPercent(int in_SKLevel) const;
	int GetVITplusTime(int in_SKLevel) const;
	int GetVITplusValue(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
