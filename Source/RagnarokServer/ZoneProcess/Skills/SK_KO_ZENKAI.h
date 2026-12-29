// SK_KO_ZENKAI: a skill's type information (base build PDB; SkillTypeInfoUpperExt_Kagerou_Oboro.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_KO_ZENKAI : public CSkillTypeInfo2
{
public:
	virtual void Init();
	// OFFSET: 0x00616F10
	// FUNCTION: fn_13883
	virtual int GetGNDRange(short level)
	{
		return 2;
	}
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;
};
