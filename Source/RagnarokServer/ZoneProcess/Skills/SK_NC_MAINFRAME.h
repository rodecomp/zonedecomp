// SK_NC_MAINFRAME: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NC_MAINFRAME : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	static int GetExpireOverHeatLimitPoint(CPC* in_cpPC);

private:
	int GetIncDEFamount(int in_SKLevel) const;
	int GetAdditionalMaxOverHeatLimitPoint(int in_SKLevel) const;
};
