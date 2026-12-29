// SK_EL_STONE_RAIN: an elemental's skill type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_EL_STONE_RAIN : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
};
