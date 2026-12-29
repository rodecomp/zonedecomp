// SK_WZ_FROSTNOVA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_FROSTNOVA : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A25
	// FUNCTION: fn_14061
	virtual short GetSPCost(short level)
	{
		return level * -2 + 0x2f;
	}
	// OFFSET: 0x00617283
	// FUNCTION: fn_13936
	virtual short GetPreDelayTime(short level)
	{
		return (0xd - (short)((level + 1) / 2)) * 500;
	}
};
