// PACKET_ZC_MONSTER_INFO (base build PDB, 29 bytes, packet 0x18c): a monster's estimation (WZ_ESTIMATION).
#pragma once

#pragma pack(push, 1)
struct PACKET_ZC_MONSTER_INFO
{
	short PacketType;
	short job;
	short level;
	short size;
	int hp;
	short def;
	short raceType;
	short mdefPower;
	short property;
	unsigned char propertyTable[9];  // the PDB's unnamed struct: the bonus of each attack element
};
#pragma pack(pop)
