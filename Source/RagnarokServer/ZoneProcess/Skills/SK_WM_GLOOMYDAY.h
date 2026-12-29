// SK_WM_GLOOMYDAY: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_WM_GLOOMYDAY : public CSkillTypeInfo2
{
public:
	int GetReduceAvoidanceAmount(int in_SKLevel) const;
	int GetReduceASPDpercent(int in_SKLevel) const;
	int GetEFSTLifeTM(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
