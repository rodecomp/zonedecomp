// SK_PR_LEXDIVINA: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_PRIEST.h"

class SK_PR_LEXDIVINA : public SK_PRIEST
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x006178A0
	// FUNCTION: fn_14037
	virtual short GetSPCost(short level)
	{
		if (level < 6) return 20;
		return (15 - level) * 2;
	}
};
