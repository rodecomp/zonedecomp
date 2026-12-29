// SK_NPC_WIDE_DEEP_SLEEP: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NPC_WIDE_DEEP_SLEEP : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetLifeTM(int in_SKLevel);
};
