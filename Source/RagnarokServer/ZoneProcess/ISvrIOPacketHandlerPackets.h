// The inter server's packets that CISvrIOPacketHandler parses (ISvrIOPacketHandler.cpp, base build PDB layouts,
// packed). XX_CONNECT, XX_DISCONNECT, IZ_AUTH_ACK and IZ_MEMORIALDUNGEON_COMMAND are in HSvrIOPacketHandlerPackets.h;
// IZ_NOTIFY_MAKERRANK is in MakerRankPacket.h.
#pragma once
#include "AegisBuilds.h"

#include "HSvrIOPacketHandlerPackets.h"
#include "PartyJoinReqAckPacket.h"
#include "PartyBookingPacket.h"
#include "../shared/Guild.h"
#include "EQUIPSLOTINFO.h"

#pragma pack(push, 1)

// The head of the guild packets the zone passes on to CZGuildMgr: fixed (6 bytes) and variable (8 bytes) ones.
struct GUILD_PACKET_HEAD6
{
	short PacketType;
	unsigned long GDID;
};

struct GUILD_PACKET_HEAD8
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
};

struct PACKET_PING
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_IZ_ACK_WHISPER
{
	short PacketType;
	unsigned long senderAID;
	unsigned char result;
};

struct PACKET_IZ_USER_COUNT
{
	short PacketType;
	unsigned long AID;
	int count;
};

struct PACKET_IZ_ADD_MEMBER_TO_GROUP2
{
	short PacketType;
	unsigned long receiverAID;
	unsigned long AID;
	unsigned long Role;
	unsigned char state;
	char groupName[24];
	char characterName[24];
	char mapName[16];
	unsigned char ItemPickupRule;
	unsigned char ItemDivisionRule;
};

struct PACKET_IZ_DELETE_MEMBER_FROM_GROUP
{
	short PacketType;
	unsigned long receiverAID;
	unsigned long AID;
	char characterName[24];
	unsigned char result;
};

struct PACKET_IZ_ACK_MAKE_GROUP
{
	short PacketType;
	unsigned long AID;
	unsigned long GRID;
	char groupName[24];
	unsigned char result;
};

struct PACKET_IZ_ACK_REQ_JOIN_GROUP
{
	short PacketType;
	unsigned long AID;
	char characterName[24];
	unsigned char answer;
};

struct PACKET_IZ_REQ_JOIN_GROUP
{
	short PacketType;
	unsigned long AID;
	unsigned long GRID;
	char groupName[24];
};

struct PACKET_ZI_GRID_UPDATE
{
	short PacketType;
	unsigned long AID;
	unsigned long GRID;
	unsigned long expOption;
};

struct PACKET_IZ_BROADCAST
{
	short PacketType;
	unsigned short PacketLen;
};

struct PACKET_ZC_BROADCAST
{
	short PacketType;
	unsigned short PacketLength;
};

struct PACKET_IZ_PARTY_BROADCAST
{
	short PacketType;
	unsigned long GID;
	unsigned long AID;
};

struct PACKET_IZ_INSTANTMAP_CREATE_REQ
{
	short PacketType;
	unsigned int hRequestN2Obj;
	char mapName[16];
	int mapID;
	int mapType;
	int PartyID;  // +0x1e, name ours
};

struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER
{
	short PacketType;
	unsigned int hRequestN2Obj;
	int ZSID;
	char mapName[16];
	int mapID;
	int mapType;
	bool bPlayerEnter;
};

struct PACKET_IZ_INSTNATMAP_DESTROY
{
	short PacketType;
	char mapName[16];
	int mapID;
};

struct PACKET_IZ_MEMORIALDUNGEON_MSG : PACKET_IZ_PARTY_BROADCAST
{
	enum enumNotify
	{
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN = 0,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE = 1,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_RIGHT = 2,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_EXIST = 3,
		MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_FAIL = 4,
		MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS = 5,
		MEMORIALDUNGEON_CREATE_FAIL = 6,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_CLOSE = 7,
	};
	enumNotify Notify;
	char MemorialDungeonName[61];
};

struct PACKET_IZ_PARTY_JOIN_REQ
{
	short PacketType;
	unsigned long targetAID;
	unsigned long GRID;
	char groupName[24];
};


struct PACKET_ZC_PARTY_JOIN_REQ
{
	short PacketType;
	unsigned long GRID;
	char groupName[24];
};

struct PACKET_IZ_PARTY_JOIN_REQ_ACK
{
	short PacketType;
	unsigned long requestAID;
	char characterName[24];
	PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer answer;
};

// ZI_PARTY_JOIN_REQ_ACK (0x29cf, 14 bytes): a party's answer to an invitation, to the inter server
struct PACKET_ZI_PARTY_JOIN_REQ_ACK
{
	short PacketType;
	unsigned long targetAID;
	unsigned long GRID;
	PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer answer;
};

struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO : PACKET_IZ_PARTY_BROADCAST
{
	char MemorialDungeonName[61];
	short PriorityOrderNum;
};

struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY : PACKET_IZ_PARTY_BROADCAST
{
	short PriorityOrderNum;
};

struct PACKET_IZ_MEMORIALDUNGEON_INFO : PACKET_IZ_PARTY_BROADCAST
{
	char MemorialDungeonName[61];
	unsigned long DestroyDate;
	unsigned long EnterTimeOutDate;
};

struct PACKET_IZ_MEMORIALDUNGEON_NOTIFY : PACKET_IZ_PARTY_BROADCAST
{
	int Type;  // PACKET_ZC_MEMORIALDUNGEON_NOTIFY::enumTYPE
	unsigned long EnterLimitDate;
};

struct PACKET_IZ_MEMORIALDUNGEON_SYNC
{
	enum enumEVENT
	{
		EVENT_CREATE = 0,
		EVENT_DESTROY = 1,
	};
	short PacketType;
	char MemorialDungeonName[61];
	unsigned long hPartyID;
	char partyName[24];
	unsigned long ExistZSID;
	unsigned long hMemorialDungeonID;
	int Factor;
	enumEVENT Event;
};

struct PACKET_IZ_MEMORIALDUNGEON_VISA
{
	short PacketType;
	unsigned long GID;
	unsigned long AID;
	unsigned long ZSID;
	char mapName[16];
	int x;
	int y;
};

struct PACKET_IZ_MEMORIALDUNGEON_OPENSTATE
{
	short PacketType;
	bool bOpen;
	unsigned long ToGID;
	unsigned long ToAID;
};

struct PACKET_IZ_REQ_EDIT_EXP
{
	short PacketType;
	int monitornum;
	int Exp;
	int Death;
	int Drop;
};

struct PACKET_IZ_LEAVE_GROUP
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
};

struct PACKET_IZ_GPK_DYNCODE_RELOAD
{
	short PacketType;
};

// IRMAILID (5 bytes): its constructor clears it
struct IRMAILID
{
	unsigned char office;
	unsigned int id;
	IRMAILID() : office(0), id(0) {}
};

struct PACKET_IZ_IRMAIL_NOTIFY
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	IRMAILID MailID;
	PACKET_IZ_IRMAIL_NOTIFY() {}
};

struct PACKET_IZ_REQ_JOIN_GUILD2
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long ReqAID;
	char guildName[24];
};

// The members' names are ours
struct PACKET_ZI_LIST_JOIN_GUILD_INSERT_GID
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	unsigned long GID;
};

// The party booking's changes, as the inter server passes them back to every zone
struct PACKET_IZ_PARTY_BOOKING_NOTIFY_INSERT : PACKET_ZI_PARTY_BOOKING_NOTIFY_INSERT {};
struct PACKET_IZ_PARTY_BOOKING_NOTIFY_UPDATE : PACKET_ZI_PARTY_BOOKING_NOTIFY_UPDATE {};
struct PACKET_IZ_PARTY_BOOKING_NOTIFY_DELETE : PACKET_ZI_PARTY_BOOKING_NOTIFY_DELETE {};

// The battleground queue's and lobby's packets: this zone reads them and does nothing with them.
struct PACKET_IZ_INFO_ENTRY_QUEUE_APPLY { short PacketType; unsigned long GID; char EntryQueueName[24]; int Ranking; };
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	short ApplyType;
};
struct PACKET_IZ_RESULT_ENTRY_QUEUE_APPLY { short PacketType; unsigned long GID; unsigned char Result; char EntryQueueName[24]; };
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_CANCEL { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; };
struct PACKET_IZ_RESULT_ENTRY_QUEUE_CANCEL { short PacketType; unsigned long GID; unsigned char Result; char EntryQueueName[24]; };
struct PACKET_IZ_ENTRY_QUEUE_ADMISSION { short PacketType; unsigned long GID; char EntryQueueName[24]; };
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char mapName[16];
	int xPos;
	int yPos;
};
struct PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT { short PacketType; unsigned long GID; unsigned char Result; char EntryQueueName[24]; };
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; };
struct PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE { short PacketType; unsigned long GID; unsigned char Result; char EntryQueueName[24]; };
struct PACKET_IZ_LOBBY_ADMISSION { short PacketType; unsigned long GID; char EntryQueueName[24]; char LobbyName[24]; };
struct PACKET_IZ_LOBBY_ADMISSION_V2
{
	short PacketType;
	unsigned long GID;
	char EntryQueueName[24];
	char LobbyName[24];
	char CampCode;
	short xPos;
	short yPos;
};
struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char LobbyName[24];
	char mapName[16];
	int xPos;
	int yPos;
};
struct PACKET_IZ_RESULT_LOBBY_ADMISSION_ACCEPT
{
	short PacketType;
	unsigned long GID;
	unsigned char Result;
	char EntryQueueName[24];
	char LobbyName[24];
};
struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	char EntryQueueName[24];
	char LobbyName[24];
};
struct PACKET_IZ_RESULT_LOBBY_ADMISSION_REFUSE
{
	short PacketType;
	unsigned long GID;
	unsigned char Result;
	char EntryQueueName[24];
	char LobbyName[24];
};
struct PACKET_IZ_ENTRY_QUEUE_LOGOUT { short PacketType; char EntryQueueName[24]; unsigned long GID; };
struct PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM { short PacketType; unsigned long GID; char mapName[16]; int xPos; int yPos; };
struct PACKET_IZ_LOBBY_MOVE_ROOM { short PacketType; unsigned long GID; char mapName[16]; int xPos; int yPos; };
struct PACKET_IZ_ENTRY_QUEUE_RANKING { short PacketType; unsigned long AID; unsigned long GID; char EntryQueueName[24]; };
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING { short PacketType; unsigned long GID; char EntryQueueName[24]; int Ranking; };
struct PACKET_IZ_SET_EFFECT_HIGH_RANKER { short PacketType; unsigned long GID; int RankingType; };
struct PACKET_IZ_RESET_EFFECT_HIGH_RANKER { short PacketType; unsigned long GID; };

struct PACKET_SC_NOTIFY_BAN
{
	short PacketType;
	unsigned char ErrorCode;
};

struct PACKET_IZ_GUILDINFO_TOD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	GUILDINFO Data;
};

struct PACKET_IZ_GUILD_CHANGEOWNER_AGIT
{
	short PacketType;
	unsigned long oldGDID;
	unsigned long newGDID;
	char mapName[16];
};

struct PACKET_IZ_REQ_SERVERSTATE
{
	short PacketType;
	int packetNumber;
	int monitorNum;
};

struct IM_SERVER_STATE
{
	int serverID;
	int packetNumber;
	int userCounter;
	int loopcountPerSec;
};

struct PACKET_ZI_SERVERSTATE
{
	short PacketType;
	int monitorNum;
	IM_SERVER_STATE state;
};

struct PACKET_IZ_CHK_PROCESSTIME
{
	short PacketType;
	unsigned long InterProcessTime;
};

struct PACKET_ZI_ACK_CHK_PROCESSTIME
{
	short PacketType;
	long InterProcessTime;
	long ZoneProcessTime;
};

struct PACKET_IZ_REQ_GROUPINFO_CHANGE_V2
{
	short PacketType;
	unsigned long AID;
	unsigned long GRID;
	unsigned long expOption;
	unsigned char ItemPickupRule;
	unsigned char ItemDivisionRule;
};

struct PACKET_IZ_CHANGE_GROUP_MASTER
{
	short PacketType;
	unsigned long receiverAID;
	unsigned long OldMasterAID;
	unsigned long NewMasterAID;
};

struct PACKET_IZ_FRIENDS_STATE
{
	short PacketType;
	unsigned long AID;
	unsigned long FriendAID;
	unsigned long FriendGID;
	bool State;
	char Name[24];
};

struct PACKET_ZC_FRIENDS_STATE
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	bool State;
	char Name[24];
};

struct PACKET_IZ_ADD_FRIENDS_COUNT  // 0x2eed: 0x299c with the number of friends
{
	short PacketType;
	short Result;
	unsigned long AID;
	unsigned long FriendAID;
	unsigned long FriendGID;
	char Name[24];
	int Count;
};

struct PACKET_IZ_REQ_ADD_FRIENDS  // 0x2f10: a player on another zone asks for a friend here
{
	short PacketType;
	unsigned long GID;
	unsigned long ReqAID;
	unsigned long ReqGID;
	char ReqName[24];
};

struct PACKET_ZC_REQ_ADD_FRIENDS_NAME  // 0x207
{
	short PacketType;
	unsigned long ReqAID;
	unsigned long ReqGID;
	char ReqName[24];
};

struct PACKET_ZI_ACK_REQ_ADD_FRIENDS2  // 0x299b with the kind of answer
{
	short PacketType;
	unsigned long ReqAID;
	unsigned long ReqGID;
	unsigned long AID;
	unsigned long GID;
	short Answer;  // 5 yes, 1 no, 7 not found, 8 has another request open
};

struct PACKET_IZ_ADD_MEMBER_TO_GROUP3  // 0x2ef2: with level and job; read again in CPC::OnCM_ADD_MEMBER_TO_GROUP
{
	short PacketType;
	unsigned long receiverAID;
	unsigned long AID;
	unsigned long Role;
	unsigned char state;
	short level;
	short job;
	char groupName[24];
	char characterName[24];
	char mapName[16];
	unsigned char ItemPickupRule;
	unsigned char ItemDivisionRule;
};

struct PACKET_IZ_GROUP_LIST2  // 0x2ef3
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long expOption;
	char groupName[24];
};

struct PACKET_IZ_GROUP_LIST3  // 0x2f0c, name ours
{
	struct lcMember  // read by nobody here
	{
		char data[0x36];
	};
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long expOption;
	char groupName[24];
};

struct PACKET_ZI_CALL_REFUSED  // 0x2efc
{
	short PacketType;
	unsigned long AID;
	char Name[24];
};

struct PACKET_IZ_DELETE_FRIENDS
{
	short PacketType;
	unsigned long AID;
	unsigned long FriendAID;
	unsigned long FriendGID;
};

struct PACKET_ZC_DELETE_FRIENDS
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
};

struct PACKET_IZ_MAIL_REQ_SEND
{
	short PacketType;
	unsigned long AID;
	char Result;
};

struct PACKET_ZC_MAIL_REQ_SEND
{
	short PacketType;
	char Result;
};

struct PACKET_IZ_ACK_LOGON
{
	short PacketType;
	unsigned long Type;
	unsigned long AID;
	unsigned long GID;
};

struct PACKET_IZ_DISCONNECT_CHARACTER
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_IZ_DIVORCE
{
	short PacketType;
	unsigned long GID;
	char name[24];
};

struct PACKET_IZ_ADD_FRIENDS
{
	short PacketType;
	short Result;
	unsigned long AID;
	unsigned long FriendAID;
	unsigned long FriendGID;
	char Name[24];
};

struct PACKET_ZC_ADD_FRIENDS_LIST
{
	short PacketType;
	short Result;
	unsigned long AID;
	unsigned long GID;
	char Name[24];
};

struct PACKET_IZ_ACK_MAIL_DELETE
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	int MailID;
	unsigned short Result;
};

struct PACKET_ZC_ACK_MAIL_DELETE
{
	short PacketType;
	int MailID;
	unsigned short Result;
};

struct PACKET_IZ_SEEK_PARTY
{
	short PacketType;
	char Name[24];
	unsigned long Job;
	unsigned long Level;
	char mapName[16];
	unsigned long Option;
};
struct PACKET_ZC_SEEK_PARTY : PACKET_IZ_SEEK_PARTY {};
struct PACKET_IZ_SEEK_PARTY_MEMBER : PACKET_IZ_SEEK_PARTY {};
struct PACKET_ZC_SEEK_PARTY_MEMBER : PACKET_IZ_SEEK_PARTY {};

struct PACKET_ZC_MSG
{
	short PacketType;
	unsigned short msg;
};

struct PACKET_ZC_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY
{
	short PacketType;
	short PriorityOrderNum;
};

struct PACKET_ZC_MEMORIALDUNGEON_NOTIFY
{
	short PacketType;
	int Type;  // enumTYPE
	unsigned long EnterLimitDate;
};

struct PACKET_IZ_WHISPER
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long receiverAID;
	unsigned long senderAID;
	char sender[24];
	char senderAccountName[24];
};

struct PACKET_IZ_WHISPER_2
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long receiverAID;
	unsigned long senderAID;
	char sender[24];
};

struct PACKET_IZ_GROUP_LIST
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long expOption;
	char groupName[24];
};

struct PACKET_IZ_CHAT_PARTY
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long receiverAID;
	unsigned long senderAID;
};

struct PACKET_IZ_RESULT_MAKE_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long GID;
	unsigned char result;
};

struct PACKET_ZC_RESULT_MAKE_GUILD
{
	short PacketType;
	unsigned char result;
};

struct PACKET_IZ_ACK_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long ReqAID;
	unsigned long GDID;
	unsigned char answer;
};

struct PACKET_ZC_ACK_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned char answer;
};

struct PACKET_IZ_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	char guildName[24];
};

struct PACKET_ZC_REQ_JOIN_GUILD
{
	short PacketType;
	unsigned long GDID;
	char guildName[24];
};

struct PACKET_IZ_UPDATE_CHARGDID
{
	short PacketType;
	unsigned char Type;
	unsigned long GDID;
	int emblemVer;
	int InterSID;
	unsigned long GID;
	unsigned long AID;
	int right;
	bool isMaster;
	char GuildName[24];
};

struct PACKET_ZC_UPDATE_GDID
{
	short PacketType;
	unsigned long GDID;
	int emblemVersion;
	int right;
	bool isMaster;
	int InterSID;
	char GName[24];
};

struct PACKET_IZ_FRIENDS_LIST
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
};

struct PACKET_ZC_FRIENDS_LIST
{
	short PacketType;
	short PacketLength;
};

struct PACKET_IZ_MAIL_RECEIVE
{
	short PacketType;
	unsigned long AID;
	unsigned long MailID;
	char Header[40];
	char FromName[24];
};

struct PACKET_ZC_MAIL_RECEIVE
{
	short PacketType;
	unsigned long MailID;
	char Header[40];
	char FromName[24];
};

struct PACKET_IZ_ACK_MAIL_RETURN
{
	short PacketType;
	unsigned long MailID;
	unsigned long AID;
	unsigned long GID;
	short Result;
	char ItemInfo[40];
	char ItemLen;
	unsigned long Money;
	char FromName[24];
};

struct PACKET_ZC_ACK_MAIL_RETURN
{
	short PacketType;
	int MailID;
	short Result;
};

struct PACKET_IZ_MAIL_REQ_GET_LIST
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
	int MailNumber;
};

struct PACKET_ZC_MAIL_REQ_GET_LIST
{
	short PacketType;
	unsigned short PacketLength;
	int MailNumber;
};

struct PACKET_IZ_MAIL_REQ_GET_ITEM
{
	short PacketType;
	unsigned long AID;
	int MailID;
	char ItemInfo[40];
	char ItemLen;
	unsigned long Money;
	char FromName[24];
};

struct PACKET_ZC_MAIL_REQ_GET_ITEM
{
	enum
	{
		RESULT_TRUE = 0,
		RESULT_FALSE = 1,
		RESULT_ITEM_OVER_FALSE = 2,
	};
	short PacketType;
	char Result;
};

struct PACKET_ZI_MAIL_SEND
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
	unsigned long GID;
	char Header[40];
	char ItemInfo[40];
	char ItemLen;
	unsigned long Money;
	char SendName[24];
	unsigned long SendAID;
};

struct PACKET_IZ_MAIL_REQ_OPEN
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
	int MailID;
	char Header[40];
	char ItemInfo[40];
	char ItemLen;
	unsigned long Money;
	char FromName[24];
	unsigned long DeleteTime;
};

struct PACKET_ZC_MAIL_REQ_OPEN
{
	short PacketType;
	unsigned short PacketLength;
	int MailID;
	char Header[40];
	char FromName[24];
	long DeleteTime;
	unsigned long Money;
	int count;
	ITEMID ITID;
	unsigned short Type;
	bool IsIdentified;
	bool IsDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
};

struct PACKET_IZ_MOVE
{
	short PacketType;
	int MoveType;
	unsigned long SrcID;
	unsigned long DestID;
	int DestX;
	int DestY;
	char MapName[16];
	char CharName[24];
};

struct PACKET_ZI_MOVE
{
	short PacketType;
	int MoveType;
	unsigned long SrcID;
	int DestX;
	int DestY;
	char DestName[24];
};

struct PACKET_IZ_PARTY_BROADCAST_VAR
{
	short PacketType;
	short PacketLength;
	unsigned long GID;
	unsigned long AID;
};

struct PACKET_IZ_MEMORIALDUNGEON_MSG2 : public PACKET_IZ_PARTY_BROADCAST_VAR
{
	enum enumNotify
	{
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN = 0,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE = 1,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_RIGHT = 2,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_EXIST = 3,
		MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_FAIL = 4,
		MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS = 5,
		MEMORIALDUNGEON_CREATE_FAIL = 6,
		MEMORIALDUNGEON_SUBSCRIPTION_ERROR_CLOSE = 7,
	};
	enumNotify Notify;
};

struct PACKET_ZC_FORMATSTRING_MSG
{
	short PacketType;
	unsigned short PacketLength;
	unsigned short msg;
};

struct PACKET_IZ_MEMORIALDUNGEON_SYNC2
{
	enum enumEVENT
	{
		EVENT_CREATE = 0,
		EVENT_DESTROY = 1,
	};
	short PacketType;
	short PacketLength;
	unsigned long hPartyID;
	char partyName[24];
	unsigned long ExistZSID;
	unsigned long hMemorialDungeonID;
	int Factor;
	enumEVENT Event;
};

struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2 : public PACKET_IZ_PARTY_BROADCAST_VAR
{
	short PriorityOrderNum;
};

struct PACKET_ZC_MEMORIALDUNGEON_SUBSCRIPTION_INFO
{
	short PacketType;
	char MemorialDungeonName[61];
	short PriorityOrderNum;
};

struct PACKET_IZ_MEMORIALDUNGEON_INFO2 : public PACKET_IZ_PARTY_BROADCAST_VAR
{
	unsigned long DestroyDate;
	unsigned long EnterTimeOutDate;
};

struct PACKET_ZC_MEMORIALDUNGEON_INFO
{
	short PacketType;
	char MemorialDungeonName[61];
	unsigned long DestroyDate;
	unsigned long EnterTimeOutDate;
};

#pragma pack(pop)
