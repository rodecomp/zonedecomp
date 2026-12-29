// SK_MH_SILENT_BREEZE: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_SILENT_BREEZE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	const int GetDelayTime(int in_SKLevel);
};
