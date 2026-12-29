// SK_AB_ORATIO: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_AB_ORATIO : public CSkillTypeInfo2
{
public:
	int GetLifeTime(int in_SKLevel) const;
	int GetSaintPropertyResistDecPercent(int in_SKLevel) const;
	int GetApplyRatio(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
