// SK_SC_UNLUCKY: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SC_UNLUCKY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetLifeTM(int in_SKLevel) const;
	int GetCriticalDecPercent(int in_SKLevel) const;
	int GetPlusAvoidSucessValueDecPercent(int in_SKLevel) const;
	int GetDecZenyAmount(int in_SKLevel) const;
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
