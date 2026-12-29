// SK_BA_FROSTJOKER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_BARD.h"
#include "AegisBuilds.h"

class SK_BA_FROSTJOKER : public CSkillTypeInfo
{
public:
	// FOLDED: fn_14105
	virtual int IsAvailableJob(short job) { return job == JT_BARD; }
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13955
	virtual short GetSPCost(short level)
	{
		return level * 2 + 10;
	}
};
