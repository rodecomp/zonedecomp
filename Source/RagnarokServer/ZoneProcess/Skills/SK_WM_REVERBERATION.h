// SK_WM_REVERBERATION: a skill's type information (base build PDB; inline functions from its copies in SkillTypeBaseInfo, generated
#pragma once

#include "SkillTypeInfo2.h"

class SK_WM_REVERBERATION : public CSkillTypeInfo2
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4);
	static void OperationWM_REVERBERATION(CPC* pc, unsigned int skillAID);
	int GetLifeTime(int in_SKLevel) const;
};
