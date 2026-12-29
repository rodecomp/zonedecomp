// SK_MH_NEEDLE_OF_PARALYZE: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_NEEDLE_OF_PARALYZE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	const int GetParalyzePercent(int in_SKLevel);
};
