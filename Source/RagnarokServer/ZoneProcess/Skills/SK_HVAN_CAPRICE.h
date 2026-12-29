// SK_HVAN_CAPRICE: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HVAN_CAPRICE : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x00617666
	// FUNCTION: fn_14003
	virtual short GetSPCost(short level)
	{
		return level * 2 + 20;
	}
};
