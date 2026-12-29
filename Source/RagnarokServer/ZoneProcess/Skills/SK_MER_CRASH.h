// SK_MER_CRASH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MER_CRASH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetVAL1(int in_SKLevel) const;
	int GetVAL2(int in_SKLevel) const;
};
