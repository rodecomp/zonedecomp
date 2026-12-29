// SK_LG_OVERBRAND_BRANDISH: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_LG_OVERBRAND_BRANDISH : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int spCost, int postionData, MSGpar::CVar par4);
	int GetKnockBackDistance(int in_SKLevel) const;
};
