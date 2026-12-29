// SK_MG_THUNDERSTORM: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_THUNDERSTORM : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006177AF
	// FUNCTION: fn_14022
	virtual short GetSPCost(short level)
	{
		return level * 5 + 0x18;
	}
	// OFFSET: 0x00617190
	// FUNCTION: fn_13924
	virtual short GetPreDelayTime(short level)
	{
		return level * 1000;
	}
	// FOLDED: fn_13893
	virtual short GetPostDelayTM(short level)
	{
		return 2000;
	}
};
