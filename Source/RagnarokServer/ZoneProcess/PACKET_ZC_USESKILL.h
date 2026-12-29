// PACKET_ZC_USESKILL (base build PDB, 15 bytes): a skill used on a target, without damage. PC.cpp (NotifyUseSkill) and
// CharSkill.cpp (BroadcastSkillEffect) fill it.
#pragma once
#include "AegisBuilds.h"

#pragma pack(push, 1)
struct PACKET_ZC_USESKILL
{
	short PacketType;
	unsigned short SKID;
	int level;  // packet 0x9cb
	unsigned long targetAID;
	unsigned long srcAID;
	bool result;
};
#pragma pack(pop)

