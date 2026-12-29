// SK_LG_FORCEOFVANGUARD: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_FORCEOFVANGUARD : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
	int GetMaxForceOfRageCount(int in_SKLevel) const;
	int GetReduceSPValue(int in_SKLevel) const;
	int GetForceOfRageAcquirePercent(int in_SKLevel) const;
};
