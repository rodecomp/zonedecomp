// SK_DE_PUNISH: a skill's type information (base build PDB; inline functions from its copies).
#pragma once

#include "Skills/SK_DEATHKNIGHT.h"

class SK_DE_PUNISH : public SK_DEATHKNIGHT
{
public:
	// OFFSET: 0x00606037
	// FUNCTION: fn_12686
	SK_DE_PUNISH() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
