// SK_MG_FIREBALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_FIREBALL : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13953
	virtual short GetSPCost(short level)
	{
		return 0x19;
	}
	// OFFSET: 0x00617124
	// FUNCTION: fn_13920
	virtual short GetPreDelayTime(short level)
	{
		return level > 5 ? 1000 : 1500;
	}
};
