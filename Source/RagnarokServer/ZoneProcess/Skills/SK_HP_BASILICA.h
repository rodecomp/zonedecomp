// SK_HP_BASILICA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HIGHPRIEST.h"

class SK_HP_BASILICA : public SK_HIGHPRIEST
{
public:
	// OFFSET: 0x006089FC
	// FUNCTION: fn_12855
	SK_HP_BASILICA() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061763C
	// FUNCTION: fn_13999
	virtual short GetSPCost(short level)
	{
		return (level + 3) * 10;
	}
	// OFFSET: 0x00617069
	// FUNCTION: fn_13911
	virtual short GetPreDelayTime(short level)
	{
		return (level + 4) * 1000;
	}
};
