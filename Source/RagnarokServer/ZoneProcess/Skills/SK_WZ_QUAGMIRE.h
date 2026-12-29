// SK_WZ_QUAGMIRE: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_QUAGMIRE : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617A5F
	// FUNCTION: fn_14063
	virtual short GetSPCost(short level)
	{
		return level * 5;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
};
