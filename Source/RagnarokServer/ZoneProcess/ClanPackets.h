// The clan packets (ASB6 only, AEGIS_ASB6). The struct names are the header names' (src/common/packet.h); the members' names are ours.
#pragma once
#pragma pack(push, 1)
struct PACKET_CZ_CLAN_CHAT
{
	short PacketType;
	short PacketLength;
	// char Msg[]
};

struct PACKET_ZC_NOTIFY_CLAN_CONNECTINFO
{
	short PacketType;
	unsigned short NumConnect;
	unsigned short NumTotal;
};

struct PACKET_ZC_ACK_CLAN_LEAVE
{
	short PacketType;
};

struct PACKET_ZC_CLANINFO
{
	short PacketType;
	short PacketLength;
	int EmblemID;
	char ClanName[24];
	char MasterName[24];
	char MapName[16];
	unsigned char NumAlly;
	unsigned char NumAntagonist;
	// char Name[NumAlly + NumAntagonist][24]
};

struct PACKET_ZC_NOTIFY_CLAN_CHAT
{
	short PacketType;
	short PacketLength;
	char CharName[24];
	// char Msg[]
};

struct PACKET_ZI_REQ_JOIN_CLAN
{
	short PacketType;
	int ClanID;
	unsigned long AID;
	unsigned long GID;
};

struct PACKET_ZI_REQ_LEAVE_CLAN
{
	short PacketType;
	unsigned long AID;
	int ClanID;
	unsigned long GID;
};

struct PACKET_IZ_CLAN_CONNECTINFO
{
	short PacketType;
	int ClanID;
	unsigned short NumConnect;
	unsigned short NumTotal;
};

struct PACKET_IZ_CLAN_CONNECTINFO_ALL
{
	short PacketType;
	short PacketLength;
	short Count;
	// CClanSystem::ConnectInfo List[Count]
};

struct PACKET_ZI_CLAN_CHAT
{
	short PacketType;
	short PacketLength;
	int ClanID;
	unsigned long AID;
	// char Msg[]
};

struct PACKET_IZ_CLAN_CHAT
{
	short PacketType;
	short PacketLength;
	int ClanID;
	// char Msg[]
};

struct PACKET_IZ_ACK_JOIN_CLAN
{
	short PacketType;
	int ClanID;
	unsigned long GID;
};

struct PACKET_IZ_ACK_LEAVE_CLAN
{
	short PacketType;
	int ClanID;
	unsigned long GID;
};

struct PACKET_ZI_REQ_USER_CLANINFO
{
	short PacketType;
	unsigned long GID;
};

struct PACKET_IZ_ACK_USER_CLANINFO
{
	short PacketType;
	int ClanID;
	unsigned long GID;
};
#pragma pack(pop)
