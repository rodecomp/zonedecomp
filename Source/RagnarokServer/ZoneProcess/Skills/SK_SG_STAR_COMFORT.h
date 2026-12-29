// SK_SG_STAR_COMFORT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_STAR.h"

class SK_SG_STAR_COMFORT : public SK_STAR
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13889
	virtual short GetMaxLevel()
	{
		return 4;
	}
	// FOLDED: fn_13980
	virtual short GetSPCost(short level)
	{
		return (8 - level) * 10;
	}
};
