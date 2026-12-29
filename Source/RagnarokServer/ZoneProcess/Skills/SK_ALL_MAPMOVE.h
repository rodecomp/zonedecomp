// SK_ALL_MAPMOVE: a skill that moves its user to a map position from the skill script (base build PDB).
#pragma once

#include "SkillTypeInfo2.h"

class SK_ALL_MAPMOVE : public CSkillTypeInfo2
{
public:
	virtual int OnMsg(CCharacter* sender, unsigned short receiver, int MsgID, int skLevel, int targetID, int par3,
		MSGpar::CVar par4);
	// OFFSET: 0x00617AB2
	// FUNCTION: fn_14068
	virtual void Init() { SetMaxLevel(1); }  // 0x617ab2
	std::string GetMapName(const int in_Level);  // 0x71e770
	void GetPos(short& x, short& y, const int in_Level);  // 0x71e871
};
