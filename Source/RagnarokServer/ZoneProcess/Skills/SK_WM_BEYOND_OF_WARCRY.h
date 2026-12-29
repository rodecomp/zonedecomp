// SK_WM_BEYOND_OF_WARCRY: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "Skills/SK_WM_CHORUS.h"
#include <utility>

class SK_WM_BEYOND_OF_WARCRY : public SK_WM_CHORUS
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	int GetSuccessPercent(int in_SKLevel) const;
};
