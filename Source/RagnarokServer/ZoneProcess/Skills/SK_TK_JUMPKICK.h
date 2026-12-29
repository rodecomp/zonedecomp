// SK_TK_JUMPKICK: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_TAEKWON.h"

class SK_TK_JUMPKICK : public SK_TAEKWON
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	virtual int IsSpellConditionGratify(CCharacter* ch, CCharacter* target, const int level, int& result) const;  // ASB6 0x5d2ec7
	// FOLDED: fn_13890
	virtual short GetMaxLevel()
	{
		return 7;
	}
	// FOLDED: fn_13980
	virtual short GetSPCost(short level)
	{
		return (8 - level) * 10;
	}
};
