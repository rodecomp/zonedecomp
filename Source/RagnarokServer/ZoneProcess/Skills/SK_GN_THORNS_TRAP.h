// SK_GN_THORNS_TRAP: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_THORNS_TRAP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual void Init();
	int GetLifeTM(int in_SKLevel) const;
	int GetDamagePerSec(int in_SKLevel) const;
	int GetMaxInstallCnt(int in_SKLevel) const;
};
