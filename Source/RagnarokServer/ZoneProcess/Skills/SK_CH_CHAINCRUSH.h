// SK_CH_CHAINCRUSH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CHAMPION.h"

class SK_CH_CHAINCRUSH : public SK_CHAMPION
{
public:
	// OFFSET: 0x00604F17
	// FUNCTION: fn_12592
	SK_CH_CHAINCRUSH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617432
	// FUNCTION: fn_13966
	virtual short GetSPCost(short level)
	{
		return level * 2 + 2;
	}
};
