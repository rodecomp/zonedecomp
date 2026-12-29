// SK_SN_WINDWALK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SNIPER.h"

class SK_SN_WINDWALK : public SK_SNIPER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006179D7
	// FUNCTION: fn_14056
	virtual short GetSPCost(short level)
	{
		return level * 6 + 40;
	}
	// OFFSET: 0x00617213
	// FUNCTION: fn_13931
	virtual short GetPreDelayTime(short level)
	{
		return (level + 4) * 400;
	}
};
