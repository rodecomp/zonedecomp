// SK_MG_SAFETYWALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_SAFETYWALL : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061BEE0
	// FUNCTION: fn_14127
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_MAGICIAN) || (job == JT_WIZARD)) || (job == JT_PRIEST)) ||
			 ((job == JT_SAGE || (job == JT_SUPERNOVICE))))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
	// OFFSET: 0x0061776B
	// FUNCTION: fn_14020
	virtual short GetSPCost(short level)
	{
		if (level <= 3) return 30;
		if (level <= 6) return 35;
		return 40;
	}
	// OFFSET: 0x00617165
	// FUNCTION: fn_13923
	virtual short GetPreDelayTime(short level)
	{
		if (level >= 7) return 1000;
		if (level >= 0) return (9 - level) * 500;
		return 0;
	}
};
