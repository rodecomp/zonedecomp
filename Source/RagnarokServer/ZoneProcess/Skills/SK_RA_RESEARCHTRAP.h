// SK_RA_RESEARCHTRAP: a skill's type information (base build PDB; SkillTypeInfo3rd1_Ranger.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RA_RESEARCHTRAP : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetPlusATK(int in_SKLevel) const;
	int GetPlusINT(int in_SKLevel) const;
	int GetPlusMSP(int in_SKLevel) const;
	static int GetTrapPlusRange(int in_SKLevel);
};
