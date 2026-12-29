// SK_NC_TRAININGAXE: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NC_TRAININGAXE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	static int GetPlusHitAmountByAXE(CPC* in_cpPC);
	static int GetPlusHitAmountByMACE(CPC* in_cpPC);
	static int GetPlusATKamount(CPC* in_cpPC, short in_WeaponType);
};
