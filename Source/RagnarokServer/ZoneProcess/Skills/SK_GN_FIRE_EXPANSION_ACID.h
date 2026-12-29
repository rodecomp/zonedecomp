// SK_GN_FIRE_EXPANSION_ACID: a skill's type information (base build PDB; SkillTypeInfo3rd2_Genetic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_GN_FIRE_EXPANSION_ACID : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetATKCnt(int in_SKLevel) const;
	int GetDestructionItemPercent(int in_SKLevel) const;
};
