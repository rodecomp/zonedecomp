// SK_SO_DIAMONDDUST: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_DIAMONDDUST : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetApplyRadiusRange(int in_SKLevel) const;
	int GetColdPercent(int in_SKLevel) const;
};
