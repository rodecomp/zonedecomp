// SK_WZ_ESTIMATION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_ESTIMATION : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x0061C0BD
	// FUNCTION: fn_14145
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
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
};
