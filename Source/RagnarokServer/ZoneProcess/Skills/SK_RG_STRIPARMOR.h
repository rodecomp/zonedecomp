// SK_RG_STRIPARMOR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ROGUE.h"

class SK_RG_STRIPARMOR : public SK_ROGUE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006178F3
	// FUNCTION: fn_14042
	virtual short GetSPCost(short level)
	{
		return level * 2 + 15;
	}
	// OFFSET: 0x006171CC
	// FUNCTION: fn_13928
	virtual short GetPreDelayTime(short level)
	{
		return level * 200 + 500;
	}
};
