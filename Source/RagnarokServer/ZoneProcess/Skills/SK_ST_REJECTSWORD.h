// SK_ST_REJECTSWORD: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_STALKER.h"

class SK_ST_REJECTSWORD : public SK_STALKER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006179E5
	// FUNCTION: fn_14057
	virtual short GetSPCost(short level)
	{
		return (level + 1) * 5;
	}
};
