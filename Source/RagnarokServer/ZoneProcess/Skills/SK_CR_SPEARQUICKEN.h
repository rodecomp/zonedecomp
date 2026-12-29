// SK_CR_SPEARQUICKEN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_CRUSADER.h"

class SK_CR_SPEARQUICKEN : public SK_CRUSADER
{
public:
	// OFFSET: 0x006052B3
	// FUNCTION: fn_12613
	SK_CR_SPEARQUICKEN() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061746E
	// FUNCTION: fn_13970
	virtual short GetSPCost(short level)
	{
		return level * 4 + 20;
	}
};
