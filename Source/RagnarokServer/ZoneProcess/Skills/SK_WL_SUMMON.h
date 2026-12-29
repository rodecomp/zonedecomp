// SK_WL_SUMMON: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class SK_WL_SUMMON : public CSkillTypeInfo2
{
public:
	static int m_EFSTList[5];
	virtual int GetLifeSupportSPCost(int in_SKLevel) = 0;
	virtual int GetLifeTM(int in_SKLevel) = 0;
	static int GetEmptyEFST(CCharacter* in_cpPlayer, int in_SKLevel);
	static int GetMaxSummonNum(int in_SKLevel);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
};
