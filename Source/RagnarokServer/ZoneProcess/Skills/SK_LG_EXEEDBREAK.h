// SK_LG_EXEEDBREAK: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_EXEEDBREAK : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetDelayTime(int in_SKLevel);
	int GetReduceCastingPercent(int in_SKLevel);
};
