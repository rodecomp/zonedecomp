// SK_ML_BRANDISH: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_KN_BRANDISHSPEAR.h"

class SK_ML_BRANDISH : public SK_KN_BRANDISHSPEAR
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
