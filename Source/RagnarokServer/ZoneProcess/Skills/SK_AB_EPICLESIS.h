// SK_AB_EPICLESIS: a skill's type information (base build PDB; SkillTypeInfo3rd1_Archbishop.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"
#include "MyRect.h"

class CPC;

class SK_AB_EPICLESIS : public CSkillTypeInfo2
{
public:
	int GetLifeTime(int in_SKLevel) const;
	int GetRecoveryHPpercent(int in_SKLevel) const;
	int GetRecoverySPpercent(int in_SKLevel) const;
	int GetMAXHPPercent(int in_SKLevel) const;
	bool IsDUPLICATE(CPC* in_cpPC, const CMyRect& in_Rect) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
