// SK_MH_POISON_MIST: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_POISON_MIST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	virtual int GetGNDRange(short in_SKLevel);
	const int GetMistDelayTime(int in_SKLevel);
	const int GetBlindPercent(int in_SKLevel);
	const int GetBlindDelayTime(int in_SKLevel);
	const int GetInvinsibleTime(int in_SKLevel);
};
