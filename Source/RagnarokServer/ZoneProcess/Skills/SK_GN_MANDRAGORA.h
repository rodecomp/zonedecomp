// SK_GN_MANDRAGORA: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_MANDRAGORA : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetApplySuccessPercent(int in_SKLevel) const;
	int GetReduceINTAmount(int in_SKLevel) const;
	int GetReduceSPPercent(int in_SKLevel) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
};
