// SK_SO_EL_SYMPATHY: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_SO_EL_SYMPATHY : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	int GetIncMaxHPPercent(int in_SKLevel) const;
	int GetIncMaxSPPercent(int in_SKLevel) const;
	int GetIncATKMATKAmount(int in_SKLevel) const;
	int GetELSummonDecReduceSPPercent(int in_SKLevel) const;
};
