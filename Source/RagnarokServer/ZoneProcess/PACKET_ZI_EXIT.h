// PACKET_ZI_EXIT (base build PDB): the zone tells the inter server a character left
#pragma once

#pragma pack(push, 1)
struct PACKET_ZI_EXIT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char charName[24];
};
#pragma pack(pop)
