// SK_SM_TWOHAND: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_SWORDMAN.h"

class SK_SM_TWOHAND : public SK_SWORDMAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// OFFSET: 0x0061BFF9
	// FUNCTION: fn_14137
	virtual int IsAvailableJob(short job)
	{
		if (job == JT_SWORDMAN || job == JT_KNIGHT || job == JT_CRUSADER)
			return 1;
		return 0;
	}
};
