// SK_PF_HPCONVERSION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PROFESSOR.h"

class SK_PF_HPCONVERSION : public SK_PROFESSOR
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061785F
	// FUNCTION: fn_14033
	virtual short GetSPCost(short level)
	{
		return level;
	}
};
