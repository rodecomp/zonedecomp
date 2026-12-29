// SK_AS_CLOAKING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ASSASSIN.h"

class SK_AS_CLOAKING : public SK_ASSASSIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13940
	virtual short GetSPCost(short level)
	{
		return 0xf;
	}
};
