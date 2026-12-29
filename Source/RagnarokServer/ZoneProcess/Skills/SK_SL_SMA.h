// SK_SL_SMA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_SMA : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// OFFSET: 0x00617970
	// FUNCTION: fn_14050
	virtual short GetSPCost(short level)
	{
		return level * 8;
	}
	// FOLDED: fn_13893
	virtual short GetPreDelayTime(short level)
	{
		return 2000;
	}
};
