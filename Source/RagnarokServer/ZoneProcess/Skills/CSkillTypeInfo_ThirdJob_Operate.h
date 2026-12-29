// CSkillTypeInfo_ThirdJob_Operate: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class CSkillTypeInfo_ThirdJob_Operate : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel, int targetID, int spCost,
		MSGpar::CVar par4);
};
