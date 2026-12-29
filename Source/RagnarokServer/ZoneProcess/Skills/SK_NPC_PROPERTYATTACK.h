// SK_NPC_PROPERTYATTACK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_NPC_PROPERTYATTACK : public CSkillTypeInfo
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
};
