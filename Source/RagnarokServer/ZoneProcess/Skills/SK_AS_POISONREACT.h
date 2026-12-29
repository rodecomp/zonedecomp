// SK_AS_POISONREACT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ASSASSIN.h"

class SK_AS_POISONREACT : public SK_ASSASSIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006173C3
	// FUNCTION: fn_13959
	virtual short GetSPCost(short level)
	{
		return level < 9 ? (level + 4) * 5 : 45;
	}
};
