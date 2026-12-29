// PACKET_ZC_NOTIFY_SKILL2 (base build PDB, 33 bytes): the skill notice with the damage and the motion times.
// ActorThirdJob.cpp and the Check_KAITE of the *Formula_SkillAttackSupport units fill it.
#pragma once

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_SKILL2
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	unsigned long targetID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	short level;
	short count;
	unsigned char action;
};
#pragma pack(pop)
