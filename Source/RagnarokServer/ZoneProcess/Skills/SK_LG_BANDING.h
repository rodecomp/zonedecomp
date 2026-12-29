// SK_LG_BANDING: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_BANDING : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetReduceSPValue(int in_SKLevel);
	int GetPlusATK(int in_SKLevel);
	int GetPlusDEF(int in_SKLevel);
	// OFFSET: 0x00465A4F
	// FUNCTION: fn_02942
	virtual int GetGNDRange(short level)
	{
		return 3;
	}
};
