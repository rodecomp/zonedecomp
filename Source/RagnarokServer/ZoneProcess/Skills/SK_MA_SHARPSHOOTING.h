// SK_MA_SHARPSHOOTING: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_SN_SHARPSHOOTING.h"

class SK_MA_SHARPSHOOTING : public SK_SN_SHARPSHOOTING
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
