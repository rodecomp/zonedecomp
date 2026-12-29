// SK_KN_ONEHAND: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_ONEHAND : public SK_KNIGHT
{
public:
	// OFFSET: 0x00609208
	// FUNCTION: fn_12899
	SK_KN_ONEHAND() {}
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_02904
	virtual short GetSPCost(short level)
	{
		return 100;
	}
};
