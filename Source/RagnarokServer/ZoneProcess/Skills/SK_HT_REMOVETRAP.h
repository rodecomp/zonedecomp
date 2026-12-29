// SK_HT_REMOVETRAP: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HUNTER.h"

class SK_HT_REMOVETRAP : public SK_HUNTER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x0061BE06
	// FUNCTION: fn_14119
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((job == JT_HUNTER) || (job == JT_ROGUE))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
	// OFFSET: 0x00465A49
	// FUNCTION: fn_02941
	virtual short GetSPCost(short level)
	{
		return 5;
	}
};
