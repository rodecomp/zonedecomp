// SK_SO_SUMMON_VENTUS: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_SUMMON_VENTUS : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetReduceSPAmount(int in_SKLevel) const;
	int GetItemID(int in_SKLevel) const;
	int GetItemCnt(int in_SKLevel) const;
};
