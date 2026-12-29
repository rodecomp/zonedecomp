// SK_MA_CHARGEARROW: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_AC_CHARGEARROW.h"

class SK_MA_CHARGEARROW : public SK_AC_CHARGEARROW
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
