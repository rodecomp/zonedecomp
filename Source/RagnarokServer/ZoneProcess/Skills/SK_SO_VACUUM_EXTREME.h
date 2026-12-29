// SK_SO_VACUUM_EXTREME: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_VACUUM_EXTREME : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int GetGNDRange(short level);
	int GetLifeTM(int in_SKLevel) const;
};
