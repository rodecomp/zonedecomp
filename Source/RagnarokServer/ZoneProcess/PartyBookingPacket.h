// The party booking packets (client: ZC_*, inter server: ZI_*). Layouts from the base build's PDB; their header in
// Gravity's tree isn't identified.
#pragma once
#include "../../common/packet.h"
#include "PartyBookingSystem.h"

#pragma pack(push, 1)
struct PACKET_ZC_PARTY_BOOKING_ACK_REGISTER
{
	short PacketType;
	short Result;
};

struct PACKET_ZC_PARTY_BOOKING_ACK_SEARCH
{
	short PacketType;
	short PacketLength;
	bool IsExistMoreResult;
};

struct PACKET_ZC_PARTY_BOOKING_ACK_DELETE
{
	short PacketType;
	short Result;
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_INSERT
{
	short PacketType;
	PARTY_BOOKING_AD_INFO Info;
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_UPDATE
{
	short PacketType;
	unsigned long Index;
	short Job[6];
};

struct PACKET_ZC_PARTY_BOOKING_NOTIFY_DELETE
{
	short PacketType;
	unsigned long Index;
};

struct PACKET_ZI_PARTY_BOOKING_NOTIFY_INSERT
{
	short PacketType;
	unsigned long GID;
	PARTY_BOOKING_AD_INFO Info;
};

struct PACKET_ZI_PARTY_BOOKING_NOTIFY_UPDATE
{
	short PacketType;
	unsigned long Index;
	short Job[6];
};

struct PACKET_ZI_PARTY_BOOKING_NOTIFY_DELETE
{
	short PacketType;
	unsigned long Index;
};
#pragma pack(pop)
