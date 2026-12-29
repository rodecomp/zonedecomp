// SK_WZ_VERMILION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_WIZARD.h"

class SK_WZ_VERMILION : public SK_WIZARD
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617A81
	// FUNCTION: fn_14066
	virtual short GetSPCost(short level)
	{
		return level * 4 + 0x38;
	}
	// OFFSET: 0x006172C5
	// FUNCTION: fn_13939
	virtual short GetPreDelayTime(short level)
	{
		return (0x1f - level) * 500;
	}
	// FOLDED: fn_02948
	virtual short GetPostDelayTM(short level)
	{
		return 5000;
	}
};
