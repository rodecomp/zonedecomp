// SK_SC_STRIPACCESSARY: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class CPC;

class SK_SC_STRIPACCESSARY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetLifeTM(int) const;
	int GetSuccessPercent(int) const;
};
