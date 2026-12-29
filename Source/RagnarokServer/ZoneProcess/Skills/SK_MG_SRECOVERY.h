// SK_MG_SRECOVERY: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_MAGICIAN.h"

class SK_MG_SRECOVERY : public SK_MAGICIAN
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_14127
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((((job == JT_MAGICIAN) || (job == JT_WIZARD)) || (job == JT_PRIEST)) ||
			 ((job == JT_SAGE || (job == JT_SUPERNOVICE))))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
};
