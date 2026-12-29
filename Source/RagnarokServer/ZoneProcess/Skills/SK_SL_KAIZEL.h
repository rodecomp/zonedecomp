// SK_SL_KAIZEL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_KAIZEL : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x00617940
	// FUNCTION: fn_14047
	virtual short GetSPCost(short level)
	{
		return (13 - level) * 10;
	}
	// OFFSET: 0x006171DF
	// FUNCTION: fn_13929
	virtual short GetPreDelayTime(short level)
	{
		if (level >= 5) return 2500;
		return (10 - level) * 500;
	}
};
