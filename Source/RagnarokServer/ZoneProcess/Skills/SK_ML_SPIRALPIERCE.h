// SK_ML_SPIRALPIERCE: a mercenary skill's type information (base build PDB; inline functions from its parent's copies).
#pragma once

#include "Skills/SK_LK_SPIRALPIERCE.h"

class SK_ML_SPIRALPIERCE : public SK_LK_SPIRALPIERCE
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
