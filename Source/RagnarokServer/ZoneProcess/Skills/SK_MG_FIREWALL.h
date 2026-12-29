// SK_MG_FIREWALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_FIREWALL : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 0x28;
	}
	// OFFSET: 0x0061713D
	// FUNCTION: fn_13921
	virtual short GetPreDelayTime(short level)
	{
		return 0x8fc - (short)(((level + 1) * 300) / 2);
	}
};
