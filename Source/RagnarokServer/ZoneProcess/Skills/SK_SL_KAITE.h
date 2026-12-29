// SK_SL_KAITE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_LINKER.h"

class SK_SL_KAITE : public SK_LINKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x0061793A
	// FUNCTION: fn_14046
	virtual short GetSPCost(short level)
	{
		return 70;
	}
	// FOLDED: fn_13926
	virtual short GetPreDelayTime(short level)
	{
		return (0xd - level) * 500;
	}
};
