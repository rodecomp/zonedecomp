// SK_WS_WEAPONREFINE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WHITESMITH.h"

class SK_WS_WEAPONREFINE : public SK_WHITESMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_12171
	virtual short GetMaxLevel()
	{
		return 10;
	}
	// FOLDED: fn_13943
	virtual short GetSPCost(short level)
	{
		return 30;
	}
};
