// SK_KN_RIDING: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "Skills/SK_KNIGHT.h"

class SK_KN_RIDING : public SK_KNIGHT
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_07692
	virtual short GetMaxLevel()
	{
		return 1;
	}
	// FOLDED: fn_14122
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((job == JT_KNIGHT) || (job == JT_CRUSADER))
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
