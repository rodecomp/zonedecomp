// SK_MG_SOULSTRIKE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_SOULSTRIKE : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061778B
	// FUNCTION: fn_14021
	virtual short GetSPCost(short level)
	{
		return level % 2 * 7 + 8 + level * 3;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
