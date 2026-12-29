// SK_WZ_EARTHSPIKE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_EARTHSPIKE : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_14145
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((job == JT_WIZARD) || (job == JT_SAGE))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
	// FOLDED: fn_14004
	virtual short GetSPCost(short level)
	{
		return level * 4 + 10;
	}
	// FOLDED: fn_13919
	virtual short GetPreDelayTime(short level)
	{
		return level * 700;
	}
};
