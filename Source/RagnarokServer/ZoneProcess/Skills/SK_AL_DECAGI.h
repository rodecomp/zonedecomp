// SK_AL_DECAGI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_DECAGI : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617332
	// FUNCTION: fn_13949
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0xd;
	}
	// OFFSET: 0x00464B97
	// FUNCTION: fn_02907
	virtual short GetPreDelayTime(short level)
	{
		return 1000;
	}
};
