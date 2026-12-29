// SK_NPC_WIDEFROSTMISTY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NPC_WIDEFROSTMISTY : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
