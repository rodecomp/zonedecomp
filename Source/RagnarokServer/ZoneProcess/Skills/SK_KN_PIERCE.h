// SK_KN_PIERCE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_PIERCE : public SK_KNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13870
	virtual short GetSPCost(short level)
	{
		return 7;
	}
};
