// SK_HT_SPRINGTRAP: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_HUNTER.h"

class SK_HT_SPRINGTRAP : public SK_HUNTER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02905
	virtual short GetSPCost(short level)
	{
		return 10;
	}
	// FOLDED: fn_13867
	virtual short GetAttackRange(int level)
	{
		return m_attackRange + level;
	}
};
