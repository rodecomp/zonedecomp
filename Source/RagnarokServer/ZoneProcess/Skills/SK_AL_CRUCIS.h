// SK_AL_CRUCIS: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_CRUCIS : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061731F
	// FUNCTION: fn_13947
	virtual short GetSPCost(short level)
	{
		return 0x23;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
