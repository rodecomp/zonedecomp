// SK_NC_RESEARCHFE: a skill's type information (base build PDB; SkillTypeInfo3rd1_Mechanic.cpp; the other inline functions are in
// SkillTypeBaseInfo).
#pragma once

#include "SkillTypeInfo2.h"

class SK_NC_RESEARCHFE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	static int GetPlusDEFamountByFIREorGROUND(CPC* in_cpPC);
	static int GetPlusATKamountByFIREorGROUND(int in_SKLevel);
};
