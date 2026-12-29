// The crafters' ranking packets (base build PDB): a player's points to the client, the ranking's update to the inter
// server and its top ten back.
#pragma once

#pragma pack(push, 1)
struct PACKET_ZC_BLACKSMITH_POINT
{
	short PacketType;
	int Point;
	int TotalPoint;
};

// ASB6: one packet for every ranking (fields' names ours)
struct PACKET_ZC_UPDATE_RANKING_POINT
{
	short PacketType;
	short type;
	int Point;
	int TotalPoint;
};

struct PACKET_ZC_ACK_RANKING
{
	short PacketType;
	short type;
	char charname[10][24];
	int point[10];
	int myPoint;
};

struct PACKET_ZI_UPDATE_MAKERRANK
{
	short PacketType;
	short type;
	unsigned long GID;
	int point;
	char charname[24];
};

struct PACKET_IZ_NOTIFY_MAKERRANK
{
	short PacketType;
	short type;
	unsigned long GID[10];
	char charname[10][24];
	int point[10];
};
#pragma pack(pop)
