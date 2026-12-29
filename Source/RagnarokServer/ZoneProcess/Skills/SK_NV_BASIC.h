// SK_NV_BASIC: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_NV_BASIC : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00616F40
	// FUNCTION: fn_13892
	virtual short GetMaxLevel()
	{
		return 9;
	}
	// OFFSET: 0x0061BF21
	// FUNCTION: fn_14129
	virtual int IsAvailableJob(short job)
	{
		return (job >= 0 && job <= 20) || job == JT_SUPERNOVICE;
	}
};
