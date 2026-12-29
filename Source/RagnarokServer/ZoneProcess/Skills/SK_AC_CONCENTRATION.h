// SK_AC_CONCENTRATION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ARCHER.h"

class SK_AC_CONCENTRATION : public SK_ARCHER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006172DE
	// FUNCTION: fn_13941
	virtual short GetSPCost(short level)
	{
		return (level + 4) * 5;
	}
};
