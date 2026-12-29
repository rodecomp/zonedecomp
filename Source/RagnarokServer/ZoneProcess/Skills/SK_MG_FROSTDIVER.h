// SK_MG_FROSTDIVER: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_FROSTDIVER : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617747
	// FUNCTION: fn_14018
	virtual short GetSPCost(short level)
	{
		return 0x1a - level;
	}
	// OFFSET: 0x0061715D
	// FUNCTION: fn_13922
	virtual short GetPreDelayTime(short level)
	{
		return 800;
	}
};
