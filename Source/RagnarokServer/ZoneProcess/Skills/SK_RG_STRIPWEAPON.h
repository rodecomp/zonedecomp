// SK_RG_STRIPWEAPON: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ROGUE.h"

class SK_RG_STRIPWEAPON : public SK_ROGUE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14042
	virtual short GetSPCost(short level)
	{
		return level * 2 + 15;
	}
	// FOLDED: fn_13928
	virtual short GetPreDelayTime(short level)
	{
		return level * 200 + 500;
	}
};
