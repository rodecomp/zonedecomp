// SK_MA_SHOWER: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_AC_SHOWER.h"

class SK_MA_SHOWER : public SK_AC_SHOWER
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
