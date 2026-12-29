// SK_RA_ICEBOUNDTRAP: a skill's type information (base build PDB; SkillTypeInfo3rd1_Ranger.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RA_ICEBOUNDTRAP : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetApplyEFSTPercent(int in_SKLevel) const;
};
