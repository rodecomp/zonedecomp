// SK_SO_STRIKING: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_STRIKING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetPlusCRIpercent(int in_SKLevel) const;
	int GetLifeTM(int in_SKLevel) const;
	int GetReduceSPValue(int in_SKLevel) const;  // SkillTypeInfo3rd2_Sorcerer.cpp, no source
};
