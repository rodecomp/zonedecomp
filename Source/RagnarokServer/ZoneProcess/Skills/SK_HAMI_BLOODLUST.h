// SK_HAMI_BLOODLUST: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HAMI_BLOODLUST : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// OFFSET: 0x00617619
	// FUNCTION: fn_13996
	virtual short GetSPCost(short level)
	{
		return 120;
	}
};
