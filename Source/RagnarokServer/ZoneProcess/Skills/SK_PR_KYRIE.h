// SK_PR_KYRIE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_KYRIE : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617888
	// FUNCTION: fn_14036
	virtual short GetSPCost(short level)
	{
		return ((short)((level + -1) / 3) + 4) * 5;
	}
	// OFFSET: 0x00616F44
	// FUNCTION: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
};
