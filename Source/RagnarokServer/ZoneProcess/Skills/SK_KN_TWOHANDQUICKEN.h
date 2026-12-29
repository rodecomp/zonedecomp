// SK_KN_TWOHANDQUICKEN: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_TWOHANDQUICKEN : public SK_KNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617677
	// FUNCTION: fn_14004
	virtual short GetSPCost(short level)
	{
		return level * 4 + 10;
	}
};
