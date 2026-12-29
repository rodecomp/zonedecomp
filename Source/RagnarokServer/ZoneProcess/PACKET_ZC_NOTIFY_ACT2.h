#pragma once

#pragma pack(push, 1)
// ZC_NOTIFY_ACT2 (0x2e1): an action (an attack or a hit) with an int damage, 33 bytes
struct PACKET_ZC_NOTIFY_ACT2
{
	short PacketType;
	unsigned long GID;
	unsigned long targetGID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	short count;
	unsigned char action;
	int leftDamage;
};
#pragma pack(pop)
