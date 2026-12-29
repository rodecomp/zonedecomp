// SK_NJ_HYOUSENSOU: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_HYOUSENSOU : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006177CA
	// FUNCTION: fn_14024
	virtual short GetSPCost(short level)
	{
		return (level + 4) * 3;
	}
	// FOLDED: fn_13919
	virtual short GetPreDelayTime(short level)
	{
		return level * 700;
	}
};
