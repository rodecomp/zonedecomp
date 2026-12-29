// SK_KN_CHARGEATK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_CHARGEATK : public SK_KNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// OFFSET: 0x00617084
	// FUNCTION: fn_13913
	virtual short GetPreDelayTime(short level)
	{
		return level * 500;
	}
	// FOLDED: fn_13954
	virtual short GetSPCost(short level)
	{
		return 0x28;
	}
};
