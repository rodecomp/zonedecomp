// SK_ASC_EDP: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ASSASSINCROSS.h"

class SK_ASC_EDP : public SK_ASSASSINCROSS
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006173B3
	// FUNCTION: fn_13958
	virtual short GetSPCost(short level)
	{
		return (level + 5) * 10;
	}
};
