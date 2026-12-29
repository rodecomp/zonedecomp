// SK_TK_RUN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_TAEKWON.h"

class SK_TK_RUN : public SK_TAEKWON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13976
	virtual short GetSPCost(short level)
	{
		return (11 - level) * 10;
	}
	// OFFSET: 0x00617226
	// FUNCTION: fn_13932
	virtual short GetPreDelayTime(short level)
	{
		return level > 6 ? 0 : (7 - level) * 1000;
	}
};
