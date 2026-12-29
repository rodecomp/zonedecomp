// SK_WZ_HEAVENDRIVE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_HEAVENDRIVE : public SK_WIZARD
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
	// FOLDED: fn_13946
	virtual short GetSPCost(short level)
	{
		return level * 4 + 0x18;
	}
	// FOLDED: fn_13924
	virtual short GetPreDelayTime(short level)
	{
		return level * 1000;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
