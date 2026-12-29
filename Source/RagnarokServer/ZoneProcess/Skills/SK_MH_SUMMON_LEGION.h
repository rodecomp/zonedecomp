// SK_MH_SUMMON_LEGION: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_SUMMON_LEGION : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, int level, int& result) const;
	int GetSummonLegionJob(int in_SKLevel) const;
	int GetMaxSummonCount(int in_SKLevel) const;
	int GetSummonLegionDelayTime(int in_SKLevel) const;
};
