// SK_SL_SKA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_SKA : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// OFFSET: 0x00617950
	// FUNCTION: fn_14048
	virtual short GetSPCost(short level)
	{
		return (6 - level) * 20;
	}
	// OFFSET: 0x00617200
	// FUNCTION: fn_13930
	virtual short GetPreDelayTime(short level)
	{
		return (4 - level) * 1000;
	}
};
