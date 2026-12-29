// SK_RK_FIGHTINGSPIRIT: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "Skills/CSkillTypeInfo_ThirdJob_Operate.h"

class SK_RK_FIGHTINGSPIRIT : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);  // 0x46c756
	int GetLifeTM(int in_SKLevel) const;  // 0x66ab94, name ours
};
