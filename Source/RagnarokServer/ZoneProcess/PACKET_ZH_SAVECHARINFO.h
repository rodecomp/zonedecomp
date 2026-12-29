// PACKET_ZH_SAVECHARINFO (base build PDB): the zone tells the character server a character is saved
#pragma once

#pragma pack(push, 1)
struct PACKET_ZH_SAVECHARINFO
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	unsigned long AuthCode;
};
#pragma pack(pop)
