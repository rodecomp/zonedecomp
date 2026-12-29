// SK_AS_GRIMTOOTH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_ASSASSIN.h"

class SK_AS_GRIMTOOTH : public SK_ASSASSIN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// FOLDED: fn_02942
	virtual short GetSPCost(short level)
	{
		return 3;
	}
	// OFFSET: 0x00616E75
	// FUNCTION: fn_13867
	virtual short GetAttackRange(int level)
	{
		return m_attackRange + level;
	}
};
