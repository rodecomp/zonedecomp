// The packets of the H server's I/O handler (HSvrIOPacketHandler.cpp, base build PDB): the H server is the zone's
// link to the character server. Layouts read from the PDB.
#pragma once

#pragma pack(push, 1)
struct PACKET_XX_CONNECT
{
	short PacketType;
};

struct PACKET_XX_DISCONNECT
{
	short PacketType;
};

// the zone's live pings to the inter server (0x2a8e) and to the character server (0x2a91); our names, the PDB has none
struct PACKET_ZI_PING_LIVE
{
	short PacketType;
};

struct PACKET_ZH_PING_LIVE
{
	short PacketType;
};

// their answers (0x2a8f from the inter server, 0x2a92 from the character server)
struct PACKET_IZ_PING_LIVE
{
	short PacketType;
};

struct PACKET_HZ_PING_LIVE
{
	short PacketType;
};

struct PACKET_IZ_AUTH_ACK
{
	short PacketType;
};

// to every player: the inter server is gone (0x2d5)
struct PACKET_ZC_ISVR_DISCONNECT
{
	short PacketType;
};

// IZ_MEMORIALDUNGEON_COMMAND (0x29d9, 14 bytes): the inter server tells the zone to send a player back to the restart map.
struct PACKET_IZ_MEMORIALDUNGEON_COMMAND
{
	short PacketType;
	unsigned long GID;
	unsigned long AID;
	int Command;
};

struct PACKET_HZ_AUTH_ACK
{
	short PacketType;
};

// the character server restarts: the players are told (a name of ours)
struct PACKET_HZ_RESTART
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_HZ_USER_COUNT_REQ
{
	short PacketType;
};

struct PACKET_HZ_CHAR_NAME_CHANGED
{
	short sPacketType;
	unsigned long dwGID;
};

struct PACKET_HZ_ZSVR_INFO
{
	short PacketType;
	int ZSID;
	unsigned char bReady;
	unsigned char bOverPopulation;
};

struct PACKET_HZ_LOGON_TW
{
	short PacketType;
	bool bAuth;
	char ID[24];
	unsigned long AID;
	unsigned long GID;
	unsigned long TotalUsingTime;
	int selectedCharNum;
	bool bWorldEnterance;
};

struct PACKET_HZ_PERSONAL_INFORMATION_2ND
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long GID;
	int isPCBang;
	int PayType;
	int ConnectionArea;
	int ConnectionState;
	int EventNum;
	unsigned long ConnectionTime;
	short PremiumType;
	short PremiumType2;
	int SpareType4;
	int MaxStoreCnt;
	unsigned char flag;  // bit 0: world entrance, bit 1: the client is told
	int Exp;
	int Death;
	int Drop;
};
struct PACKET_HZ_LOGON_PERMIT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char ID[24];
	unsigned long TotalUsingTime;
	int selectedCharNum;
};

struct PACKET_HZ_AID_VALUE
{
	short PacketType;
	unsigned long AID;
	unsigned long Value;
};
#pragma pack(pop)
