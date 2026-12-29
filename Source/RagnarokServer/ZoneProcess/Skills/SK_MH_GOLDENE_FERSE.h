// SK_MH_GOLDENE_FERSE: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once

#include "SkillTypeInfo2.h"

class SK_MH_GOLDENE_FERSE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
	MSGpar::CVar par4);
	const int GetFleeValue(int in_SKLevel);
	const int GetAspdPercent(int in_SKLevel);
	const int GetPROPERTY_SAINTPercent(int in_SKLevel);
	const int GetDelayTime(int in_SKLevel);
};
