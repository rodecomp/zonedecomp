// SK_TK_HIGHJUMP: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_TAEKWON.h"

class SK_TK_HIGHJUMP : public SK_TAEKWON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_02939
	virtual short GetSPCost(short level)
	{
		return 0x32;
	}
	// FOLDED: fn_13903
	virtual short GetPreDelayTime(short level)
	{
		return (6 - level) * 1000;
	}
	// OFFSET: 0x00616ED1
	// FUNCTION: fn_13874
	virtual short GetAttackRange(int level)
	{
		return level * 2;
	}
};
