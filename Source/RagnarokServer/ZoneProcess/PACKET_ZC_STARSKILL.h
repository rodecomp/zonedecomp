// PACKET_ZC_STARSKILL (base build PDB, 32 bytes, packet 0x20e): the Star Gladiator's feel/hate answer.
#pragma once

#pragma pack(push, 1)
struct PACKET_ZC_STARSKILL
{
	short PacketType;
	char mapName[24];
	int monsterID;
	unsigned char star;
	unsigned char result;
};
#pragma pack(pop)
