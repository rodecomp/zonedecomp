// SK_GD_GUILD_STORAGE: the guild storage skill's type information (ASB6 only, class name from its RTTI; ASB6 0x54bfa4).
#pragma once

#include "SkillTypeInfo.h"

class SK_GD_GUILD_STORAGE : public CSkillTypeInfo
{
public:
	// OFFSET: 0x006E6DA0
	// FUNCTION: fn_18771
	virtual void Init()
	{
		m_SKID = SKID_GD_GUILD_STORAGE;
		SetType(0);
	}
	// FOLDED: fn_13887
	virtual short GetMaxLevel()
	{
		return 5;
	}
	// 14: how many items the storage holds
	// OFFSET: 0x006E719F
	// FUNCTION: fn_18791
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3, MSGpar::CVar par4)
	{
		switch (MsgID)
		{
		case 14:
			return skLevel * 100;
		}
		return 0;
	}
	// FOLDED: fn_07693
	virtual int IsAvailableJob(short job)
	{
		return 1;
	}
};
