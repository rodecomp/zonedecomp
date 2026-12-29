// SK_ALL_RESURRECTION: a skill's type information (base build PDB; inline functions from its copies).
#pragma once
#include "AegisChanges.h"

#include "SkillTypeInfo.h"

class SK_ALL_RESURRECTION : public CSkillTypeInfo
{
public:
	virtual void Init();
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3 , MSGpar::CVar par4);
	// FOLDED: fn_13889
	virtual short GetMaxLevel()
	{
		return 4;
	}
	// OFFSET: 0x0061BC40
	// FUNCTION: fn_14100
	virtual int IsAvailableJob(short job)
	{
		int result;
		if ((job == JT_ACOLYTE) || (job == JT_PRIEST))
		{
			result = 1;
		}
		else
		{
			result = 0;
		}
		return result;
	}
	// OFFSET: 0x006172FA
	// FUNCTION: fn_13944
	virtual short GetSPCost(short level)
	{
		return 0x3c;
	}
	// OFFSET: 0x00616F7D
	// FUNCTION: fn_13898
	virtual short GetPreDelayTime(short level)
	{
		return (4 - level) * 2000;
	}
};
