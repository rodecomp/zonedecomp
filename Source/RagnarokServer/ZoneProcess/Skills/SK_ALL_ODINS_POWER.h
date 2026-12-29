// SK_ALL_ODINS_POWER: a skill's type information; its values per level from the skill script (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_ALL_ODINS_POWER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	const int GetATKValue(const int in_SKLevel);
	const int GetMATKValue(const int in_SKLevel);
	const int GetDEFValue(const int in_SKLevel);
	const int GetMDEFValue(const int in_SKLevel);
	const int GetDelayTime(const int in_SKLevel);
};
