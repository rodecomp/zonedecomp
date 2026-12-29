// SK_AB_ADORAMUS: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class CPC;

class SK_AB_ADORAMUS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	static CPC* GetHELPERPtr(CPC* in_cpPC, int in_Level);
	int GetBLINDLifeTM(int in_SKLevel) const;
	int GetDECAGILifeTM(int in_SKLevel) const;
	int GetDECAGIAmount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetVAL4(int in_SKLevel) const;
};
