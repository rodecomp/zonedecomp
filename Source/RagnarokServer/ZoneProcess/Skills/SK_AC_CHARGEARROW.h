// SK_AC_CHARGEARROW: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ARCHER.h"

class SK_AC_CHARGEARROW : public SK_ARCHER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x006172D8
	// FUNCTION: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
	// OFFSET: 0x00616F6D
	// FUNCTION: fn_13896
	virtual short GetPreDelayTime(short level)
	{
		return 0x5dc;
	}
	// FOLDED: fn_00180
	virtual int IsAvailableJob(short job)
	{
		return 0;
	}
};
