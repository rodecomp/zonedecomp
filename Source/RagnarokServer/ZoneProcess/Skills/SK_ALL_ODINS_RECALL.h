// SK_ALL_ODINS_RECALL: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "SkillTypeInfo2.h"

class SK_ALL_ODINS_RECALL : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel() { return 1; }
	// FOLDED: fn_07693
	virtual short GetSPCost(short level) { return 1; }
	// OFFSET: 0x00616F75
	// FUNCTION: fn_13897
	virtual short GetPreDelayTime(short level) { return 10000; }
};
