// SK_HFLI_MOON: a homunculus skill's type information (base build PDB; HomunSKTypeInfo.obj).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_HFLI_MOON : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// OFFSET: 0x0061762F
	// FUNCTION: fn_13998
	virtual short GetSPCost(short level)
	{
		return level * 4;
	}
};
