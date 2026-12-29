// SK_WM_CHORUS: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"
#include <utility>
#include <vector>

class CPC;

class SK_WM_CHORUS : public CSkillTypeInfo2
{
public:
	int GetChorusMember(CPC*, std::vector<CPC*>&) const;
	void ReduceSPamount(int, const std::vector<CPC*>&) const;
protected:
	virtual std::pair<bool, int> IsSpellConditionGratify2nd(CCharacter* ch, CCharacter* target, const int level, const int par) const;
};
