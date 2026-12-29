// SK_WZ_FIREPILLAR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_FIREPILLAR : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A1F
	// FUNCTION: fn_14060
	virtual short GetSPCost(short level)
	{
		return 0x4b;
	}
	// FOLDED: fn_02907
	virtual short GetPostDelayTM(short level)
	{
		return 1000;
	}
	// OFFSET: 0x00617270
	// FUNCTION: fn_13935
	virtual short GetPreDelayTime(short level)
	{
		return (0xb - level) * 300;
	}
};
