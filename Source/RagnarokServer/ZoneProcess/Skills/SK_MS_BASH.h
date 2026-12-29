// SK_MS_BASH: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_SM_BASH.h"

class SK_MS_BASH : public SK_SM_BASH
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
