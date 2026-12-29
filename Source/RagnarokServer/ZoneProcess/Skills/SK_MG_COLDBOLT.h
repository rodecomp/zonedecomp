// SK_MG_COLDBOLT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_COLDBOLT : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13955
	virtual short GetSPCost(short level)
	{
		return level * 2 + 10;
	}
	// OFFSET: 0x00617116
	// FUNCTION: fn_13919
	virtual short GetPreDelayTime(short level)
	{
		return level * 700;
	}
};
