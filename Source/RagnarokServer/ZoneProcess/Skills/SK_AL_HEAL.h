// SK_AL_HEAL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_HEAL : public SK_ACOLYTE
{
public:
	int GetHealPercent(const int level) const;
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617343
	// FUNCTION: fn_13950
	virtual short GetSPCost(short level)
	{
		return level * 3 + 10;
	}
	// FOLDED: fn_14101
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
