// SK_MG_STONECURSE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_STONECURSE : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14018
	virtual short GetSPCost(short level)
	{
		return 0x1a - level;
	}
	// FOLDED: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
