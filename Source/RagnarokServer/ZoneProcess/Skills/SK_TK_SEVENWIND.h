// SK_TK_SEVENWIND: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_TAEKWON.h"

class SK_TK_SEVENWIND : public SK_TAEKWON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// OFFSET: 0x006179F3
	// FUNCTION: fn_14058
	virtual short GetSPCost(short level)
	{
		return level > 4 ? 50 : 20;
	}
};
