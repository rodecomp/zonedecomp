// SK_MH_XENO_SLASHER: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_XENO_SLASHER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	int GetSplashRange(int in_SKLevel) const;
	int GetSkillProperty(int in_SKLevel) const;
};
