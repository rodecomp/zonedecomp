// SK_AC_DOUBLE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ARCHER.h"

class SK_AC_DOUBLE : public SK_ARCHER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061BBC9
	// FUNCTION: fn_14097
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_ARCHER) || (job == JT_HUNTER)) || (job == JT_BARD)) ||
			 ((job == JT_DANCER || (job == JT_ROGUE))))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
	// OFFSET: 0x006172EE
	// FUNCTION: fn_13942
	virtual short GetSPCost(short level)
	{
		return 0xc;
	}
};
