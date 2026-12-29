// SK_HLIF_CHANGE: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HLIF_CHANGE : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02598
	virtual short GetMaxLevel()
	{
		return 3;
	}
	// FOLDED: fn_02904
	virtual short GetSPCost(short level)
	{
		return 100;
	}
};
