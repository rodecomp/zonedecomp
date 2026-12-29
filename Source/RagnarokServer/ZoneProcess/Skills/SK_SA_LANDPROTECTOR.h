// SK_SA_LANDPROTECTOR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SAGE.h"

class SK_SA_LANDPROTECTOR : public SK_SAGE
{
public:
	virtual void Init();
	// FOLDED: fn_00608
	virtual bool IsWarningPlane() { return true; }
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617913
	// FUNCTION: fn_14044
	virtual short GetSPCost(short level)
	{
		return 70 - level * 4;
	}
	// FOLDED: fn_02948
	virtual short GetPreDelayTime(short level)
	{
		return 5000;
	}
};
