// SK_NJ_HYOUSYOURAKU: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_HYOUSYOURAKU : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x006177DA
	// FUNCTION: fn_14025
	virtual short GetSPCost(short level)
	{
		return (level + 7) * 5;
	}
	// OFFSET: 0x0061719E
	// FUNCTION: fn_13925
	virtual short GetPreDelayTime(short level)
	{
		return (level + 3) * 500;
	}
	// FOLDED: fn_13893
	virtual short GetPostDelayTM(short level)
	{
		return 2000;
	}
};
