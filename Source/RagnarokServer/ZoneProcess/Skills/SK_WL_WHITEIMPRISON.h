// SK_WL_WHITEIMPRISON: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

class SK_WL_WHITEIMPRISON : public CSkillTypeInfo2
{
public:
	int GetLifeTM_when_targetISplayer_and_exclusionOneself(int in_SKLevel) const;
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	static int ModifyDamageATKED(CCharacter* in_cpCharacter, CCharacter* in_cpAttacker, int& io_Damage, int in_SKID);
	static void TimeOutProc_BODYSTATE_IMPRISON(CCharacter* in_cpCharacter, CCharacter* in_cpSource);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
