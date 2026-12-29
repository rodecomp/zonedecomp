// SK_RK_DRAGONTRAINING: a third job skill's type information (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_RK_DRAGONTRAINING : public CSkillTypeInfo2
{
private:
	friend struct Skills19DragonTraining;  // the stand-in caller
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
};
