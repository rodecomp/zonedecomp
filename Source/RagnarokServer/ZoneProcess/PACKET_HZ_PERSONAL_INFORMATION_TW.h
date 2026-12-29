// PACKET_HZ_PERSONAL_INFORMATION_TW (base build PDB): the H server's personal information of a player (Taiwan): the
// factors, then DETAIL_EXP_INFO entries to the end of the packet.
#pragma once

#pragma pack(push, 1)
struct PACKET_HZ_PERSONAL_INFORMATION_TW
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned char flag;  // bit 0: world entrance, bit 1: the client is told
	int Exp;
	int Death;
	int Drop;
	int MaxStoreCnt;
};
#pragma pack(pop)
