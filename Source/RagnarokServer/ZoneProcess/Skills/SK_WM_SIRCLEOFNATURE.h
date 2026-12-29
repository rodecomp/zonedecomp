// SK_WM_SIRCLEOFNATURE: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_WM_SIRCLEOFNATURE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetEFSTLifeTM(int in_SKLevel) const;
	int GetReduceSPamountPerSecond(int in_SKLevel) const;
	int GetRecoveryHPamountPerSecond(int in_SKLevel) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
