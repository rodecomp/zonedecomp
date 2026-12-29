// SK_HT_DETECTING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HUNTER.h"

class SK_HT_DETECTING : public SK_HUNTER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13889
	virtual short GetMaxLevel()
	{
		return 4;
	}
	// OFFSET: 0x0061765A
	// FUNCTION: fn_14001
	virtual short GetSPCost(short level)
	{
		return 8;
	}
	// OFFSET: 0x00616EAB
	// FUNCTION: fn_13871
	virtual short GetAttackRange(int level)
	{
		return m_attackRange + level * 2;
	}
};
