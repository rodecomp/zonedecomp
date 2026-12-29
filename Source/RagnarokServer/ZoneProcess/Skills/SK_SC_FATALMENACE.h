// SK_SC_FATALMENACE: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SC_FATALMENACE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetHitPercent2(int in_SKLevel);
	int GetPlusHitPercent(int in_SKLevel);  // 0x6713b9, name ours
	int GetSplashRange2(int in_SKLevel);  // 0x6714b1, name ours
};
