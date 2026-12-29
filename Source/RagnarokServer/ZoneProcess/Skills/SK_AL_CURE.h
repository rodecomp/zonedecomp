// SK_AL_CURE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_CURE : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x00617325
	// FUNCTION: fn_13948
	virtual short GetSPCost(short level)
	{
		return 0x10 - level;
	}
	// OFFSET: 0x0061BC5C
	// FUNCTION: fn_14101
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_ACOLYTE) || (job == JT_PRIEST)) || (job == JT_CRUSADER)) ||
			 ((job == JT_MONK || (job == JT_SUPERNOVICE))))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
};
