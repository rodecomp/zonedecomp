// PACKET_ZH_CHAR_EXIT2 (base build PDB): the zone tells the character server an account left, and how many remain
#pragma once

#pragma pack(push, 1)
struct PACKET_ZH_CHAR_EXIT2
{
	short PacketType;
	unsigned long AID;
	unsigned char disconnetedType;
	int curUser;
};
#pragma pack(pop)
