// SK_MH_SILVERVEIN_RUSH: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_SILVERVEIN_RUSH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	const int GetStunPercent(int in_SKLevel);
};
