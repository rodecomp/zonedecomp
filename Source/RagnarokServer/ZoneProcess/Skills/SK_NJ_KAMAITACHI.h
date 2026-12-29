// SK_NJ_KAMAITACHI: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_NINJA.h"

class SK_NJ_KAMAITACHI : public SK_NINJA
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_13970
	virtual short GetSPCost(short level)
	{
		return level * 4 + 0x14;
	}
	// FOLDED: fn_13894
	virtual short GetPreDelayTime(short level)
	{
		return 4000;
	}
	// OFFSET: 0x00616EBE
	// FUNCTION: fn_13872
	virtual short GetAttackRange(int level)
	{
		return (short)level + 4;
	}
};
