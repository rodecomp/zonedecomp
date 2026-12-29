// SK_WM_POEMOFNETHERWORLD: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_WM_POEMOFNETHERWORLD : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetLifeTime(int in_SKLevel) const;
	int GetEFSTLifeTime(int in_SKLevel) const;
};
