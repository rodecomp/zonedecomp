// SK_DC_SCREAM: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_DANCER.h"
#include "AegisBuilds.h"

class SK_DC_SCREAM : public CSkillTypeInfo
{
public:
	// FOLDED: fn_14113
	virtual int IsAvailableJob(short job) { return job == JT_DANCER; }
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
