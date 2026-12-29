// SK_WS_CREATENUGGET: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WHITESMITH.h"

class SK_WS_CREATENUGGET : public SK_WHITESMITH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// FOLDED: fn_13933
	virtual short GetSPCost(short level)
	{
		return level * 10;
	}
	// FOLDED: fn_13933
	virtual short GetPreDelayTime(short level)
	{
		return level * 10;
	}
};
