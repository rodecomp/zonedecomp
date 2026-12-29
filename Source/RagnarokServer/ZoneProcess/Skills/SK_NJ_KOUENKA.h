// SK_NJ_KOUENKA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_KOUENKA : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006177FA
	// FUNCTION: fn_14027
	virtual short GetSPCost(short level)
	{
		return level * 2 + 0x10;
	}
	// FOLDED: fn_13919
	virtual short GetPreDelayTime(short level)
	{
		return level * 700;
	}
};
