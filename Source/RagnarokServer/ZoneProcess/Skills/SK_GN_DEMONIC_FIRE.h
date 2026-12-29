// SK_GN_DEMONIC_FIRE: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_DEMONIC_FIRE : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	bool IsExistInSCREEN(CCharacter* ch, int level) const;
	int GetLifeTM(int in_SKLevel) const;
	int Get2secondMATKpercent(int in_SKLevel) const;
	int Get2secondBURNNINGpercent(int in_SKLevel) const;
};
