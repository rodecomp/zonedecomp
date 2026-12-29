// SK_MG_NAPALMBEAT: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_NAPALMBEAT : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617754
	// FUNCTION: fn_14019
	virtual short GetSPCost(short level)
	{
		return ((short)((level + -1) / 3) + 3) * 3;
	}
	// FOLDED: fn_13899
	virtual short GetPreDelayTime(short level)
	{
		return 500;
	}
};
