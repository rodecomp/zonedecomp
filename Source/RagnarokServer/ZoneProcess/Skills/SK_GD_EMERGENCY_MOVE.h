// SK_GD_EMERGENCY_MOVE: the guild members around the master walk faster (ASB7 only, class name after the skill's).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GD_EMERGENCY_MOVE : public CSkillTypeInfo2
{
public:
	// FOLDED: fn_07693
	virtual int IsAvailableJob(short job) { return 1; }  // 0x571481
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetRange(int in_SKLevel);  // 0x6e6b8c; the three names are ours
	int GetLifeTM(int in_SKLevel);  // 0x6e6c08
	int GetSpeed(int in_SKLevel);  // 0x6e6c84
};
