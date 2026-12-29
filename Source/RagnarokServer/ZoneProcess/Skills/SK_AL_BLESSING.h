// SK_AL_BLESSING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ACOLYTE.h"

class SK_AL_BLESSING : public SK_ACOLYTE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061730E
	// FUNCTION: fn_13946
	virtual short GetSPCost(short level)
	{
		return level * 4 + 0x18;
	}
};
