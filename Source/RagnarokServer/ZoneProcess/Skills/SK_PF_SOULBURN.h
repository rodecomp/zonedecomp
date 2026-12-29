// SK_PF_SOULBURN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PROFESSOR.h"

class SK_PF_SOULBURN : public SK_PROFESSOR
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061786A
	// FUNCTION: fn_14034
	virtual short GetSPCost(short level)
	{
		return (level + 7) * 10;
	}
};
