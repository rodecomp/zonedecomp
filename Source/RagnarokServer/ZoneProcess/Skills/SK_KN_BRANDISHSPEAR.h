// SK_KN_BRANDISHSPEAR: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_BRANDISHSPEAR : public SK_KNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x00617688
	// FUNCTION: fn_14005
	virtual short GetSPCost(short level)
	{
		return 24;
	}
	// OFFSET: 0x0061707C
	// FUNCTION: fn_13912
	virtual short GetPreDelayTime(short level)
	{
		return 700;
	}
};
