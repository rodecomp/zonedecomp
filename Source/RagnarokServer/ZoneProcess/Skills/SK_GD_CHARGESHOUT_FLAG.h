// SK_GD_CHARGESHOUT_FLAG: the guild master sets up a flag in a castle (ASB7 only, class name after the skill's).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GD_CHARGESHOUT_FLAG : public CSkillTypeInfo2
{
public:
	// FOLDED: fn_07693
	virtual int IsAvailableJob(short job) { return 1; }  // 0x571481
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
