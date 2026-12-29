// SK_NC_COLDSLOWER: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NC_COLDSLOWER : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
	int GetApplyRadiusRange(int in_SKLevel) const;
	int GetFREEZINGSuccessPercent(int in_SKLevel) const;
	int GetFROSTMISTYSuccessPercent(int in_SKLevel) const;
	static void OperationATKSuccess(CPC* in_cpPC, int in_SKLevel, CCharacter* in_cpTarget);
};
