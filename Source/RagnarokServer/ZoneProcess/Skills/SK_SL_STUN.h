// SK_SL_STUN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_STUN : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_14027
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x10;
	}
	// FOLDED: fn_02904
	virtual short GetPreDelayTime(short level)
	{
		return 100;
	}
};
