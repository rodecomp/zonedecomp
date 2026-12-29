// SK_WL_JACKFROST: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

struct SKILLATTACK_MSG;

class SK_WL_JACKFROST : public CSkillTypeInfo2
{
public:
	int GetFREEZINGtime(int in_SKLevel) const;
	int GetDamageRange(int in_SKLevel) const;
	static bool OperationSplashAttackCheckup(CCharacter* in_cpTarget, CCharacter* in_cpCaster, SKILLATTACK_MSG& io_Msg, __int64& out_Damage);
	static void OperationSplashAttackComplete(int in_SKLevel, CCharacter* in_cpCaster, CCharacter* in_cpTarget);
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
};
