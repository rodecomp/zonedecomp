// SK_RK_WINDCUTTER: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class CActor;

class SK_RK_WINDCUTTER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	static void ApplyFEAR(CActor* in_cpActor, CCharacter* in_cpTarget, int in_SKLevel);
};
