// SK_SM_SWORD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SWORDMAN.h"

class SK_SM_SWORD : public SK_SWORDMAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061BFCA
	// FUNCTION: fn_14136
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_SWORDMAN) || (job == JT_KNIGHT)) || (job == JT_ROGUE)) ||
			 ((job == JT_CRUSADER || (job == JT_SUPERNOVICE))))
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
