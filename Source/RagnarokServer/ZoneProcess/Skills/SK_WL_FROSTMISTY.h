// SK_WL_FROSTMISTY: a Warlock skill's type information (base build PDB; SkillTypeInfo3rd1_Warlock.obj makes the functions declared
// here, the rest of the class comes with its other units).
#pragma once

#include "SkillTypeInfo2.h"

struct SKILLATTACK_MSG;

class SK_WL_FROSTMISTY : public CSkillTypeInfo2
{
public:
	int GetDamageRange(int in_SKLevel) const;
	int GetContinueAtkCnt(int in_SKLevel) const;
	static bool OperationSplashAttack(int in_SKLevel, CCharacter* in_cpTarget, CCharacter* in_cpCaster, SKILLATTACK_MSG& io_Msg);
	virtual int OnMsg(CCharacter* sender, unsigned short SKID, int MsgID, int skLevel,
	int targetID, int spCost, MSGpar::CVar par4);
};
