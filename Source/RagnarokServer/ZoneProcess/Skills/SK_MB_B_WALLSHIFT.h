// SK_MB_B_WALLSHIFT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_GANGSI.h"

class SK_MB_B_WALLSHIFT : public SK_GANGSI
{
public:
	// OFFSET: 0x0060A462
	// FUNCTION: fn_12979
	SK_MB_B_WALLSHIFT() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617703
	// FUNCTION: fn_14014
	virtual short GetSPCost(short level)
	{
		return 15 - level * 2;
	}
	// OFFSET: 0x006170C5
	// FUNCTION: fn_13916
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 200;
	}
};
