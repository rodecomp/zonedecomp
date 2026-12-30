// CISvrIOPacketHandler (ISvrIOPacketHandler.cpp, base build PDB; line numbers from the base build's log calls).
#include "AegisChanges.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "stdafx.h"
#include "ISvrIOPacketHandler.h"
#include "../../common/PacketLengthExMgr.h"
#include "../NetLib/PacketQueue.h"
#include "NCriticalErrorLog.h"
#include "HSvrIOPacketHandlerPackets.h"
#include "ISvrIOPacketHandlerPackets.h"
#include "MakerRankPacket.h"
#include "MakerRankMgr.h"
#include "ZGuildMgr.h"
#include "PartyBookingSystemMgr.h"
#include <malloc.h>
#include <time.h>
#include "ZoneEnums.h"
#include "AgitMapRes.h"
#include "SiegeTimeAsb6.h"
#include "ZoneProcessStuff.h"
#include "CharacterMgr.h"
#include "PC.h"
#include "C2CharacterServerClient.h"
#include "C2InterServerClient.h"
#include "CZSAcceptHandler.h"
#include "Instant_Map/InstantMapMgr.h"
#include "Instant_Map/InstantMapConfiguration.h"
#include "Memorial_Dungeon/MemorialDungeonMgr.h"
#include "CDumpAnalysisHelper.h"
#include "../shared/NOutputTextMgr.h"
#include "../shared/ServerInfo.h"
#include "../shared/CMapInfoMgr.h"
#include "CommonItemInfo.h"
#include "PCItemInventoryMgr.h"
#include "ItemLog.h"
#include "CharInfoDB.h"
#include "MAPMOVE_MSG.h"
#include "MapTypeProperty.h"
#include "GVar.h"
#include "PCStuff.h"
#include "CClanSystem.h"
#include "MacroDetector/CMacroDetectorMgr.h"
#include "MacroDetector/MacroDetectorPackets.h"
#include "ClanPackets.h"
#include "CEntryQueueMgr.h"
#include "CVarLenPacketPtr.h"
#include "CEntryQueueMgrAsb6.inl"



// OFFSET: 0x0067E594
// FUNCTION: fn_15970
CISvrIOPacketHandler::CISvrIOPacketHandler()
{
	m_lastError = 0;
}

// OFFSET: 0x0067E6DA
// FUNCTION: fn_15976
CISvrIOPacketHandler::~CISvrIOPacketHandler()
{
}

// OFFSET: 0x0043720B
// FUNCTION: fn_01718
void CISvrIOPacketHandler::SetLastError(DWORD error)
{
	m_lastError = error;
}


// OFFSET: 0x00682A6C
// FUNCTION: fn_16066
void InstantMap::Send_PACKET_ZI_INSTANTMAP_ALLOW(bool in_bAllow, PACKET_ZI_INSTANTMAP_ALLOW::enumWhy in_why)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		int why;
		bool bAllow;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = HEADER_ZI_INSTANTMAP_ALLOW;
	packet.bAllow = in_bAllow;
	packet.why = in_why;
	C2InterServerClient::GetObj()->Send(7, (const char*)&packet);
}

// OFFSET: 0x006828EE
// FUNCTION: fn_16063
void CISvrIOPacketHandler::OnXX_CONNECT(const PACKET_XX_CONNECT& in_Packet)
{
	const bool acceptable = C2CharacterServerClient::GetObj()->m_bAuthenticated && C2InterServerClient::GetObj()->m_bAuthenticated;
	g_zsAcceptHandler.m_acceptable = acceptable;

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		DWORD ip;
		short port;
		int SID;
	} authPacket = { 0 };
#pragma pack(pop)
	authPacket.PacketType = HEADER_ZI_AUTH_REQ;
	authPacket.ip = g_serverInfo.m_localServerInfo.ip;
	authPacket.port = (short)g_serverInfo.m_localServerInfo.Port;
	authPacket.SID = g_serverInfo.m_localServerInfo.SID;
	C2InterServerClient::GetObj()->Send(12, (const char*)&authPacket);
	NOutputTextMgr::GetObj()->InsertFmt("inter server auth... try(send)");

#pragma pack(push, 1)
	struct
	{
		short PacketType;
		int version;
	} versionPacket = { 0 };
#pragma pack(pop)
	versionPacket.PacketType = HEADER_ZI_VERSION;
	versionPacket.version = 4;
	C2InterServerClient::GetObj()->Send(6, (const char*)&versionPacket);


	if (CInstantMapConfiguration::GetObj()->m_Allow == true)
		InstantMap::Send_PACKET_ZI_INSTANTMAP_ALLOW(true, PACKET_ZI_INSTANTMAP_ALLOW::WHY_NONE);
}

// OFFSET: 0x006829B6
// FUNCTION: fn_16064
void CISvrIOPacketHandler::OnXX_DISCONNECT(const PACKET_XX_DISCONNECT& in_Packet)
{
	const bool acceptable = C2CharacterServerClient::GetObj()->m_bAuthenticated && C2InterServerClient::GetObj()->m_bAuthenticated;
	g_zsAcceptHandler.m_acceptable = acceptable;
	CMemorialDungeonMgr::GetObj()->DisconnectISVR();
	CInstantMapMgr::GetObj()->DisconnectISVR();
	PACKET_ZC_ISVR_DISCONNECT packet;
	packet.PacketType = HEADER_ZC_ISVR_DISCONNECT;
	CCharacterMgr::GetObj()->BroadCast(2, (char*)&packet);
}

extern HWND g_hWnd;


#pragma pack(push, 1)
struct PACKET_ZI_ENTRY_QUEUE_NAME  // the names follow, 24 bytes each
{
	short PacketType;
	short PacketLength;
};
#pragma pack(pop)

// OFFSET: 0x0068050B
// FUNCTION: fn_16007
void CISvrIOPacketHandler::OnIZ_AUTH_ACK(const PACKET_IZ_AUTH_ACK& in_Packet)
{
	C2InterServerClient::GetObj()->m_bAuthenticated = true;
	g_zsAcceptHandler.SetAccpetable(C2CharacterServerClient::GetObj()->isAuth() && C2InterServerClient::GetObj()->isAuth());
	NOutputTextMgr::GetObj()->InsertFmt("inter server auth... ok(i:%d,h:%d)", C2InterServerClient::GetObj()->isAuth(),
		C2InterServerClient::GetObj()->isAuth());
	InvalidateRect(g_hWnd, 0, 0);
	// the queues and lobbies of this zone
	CVarLenPacketPtr<PACKET_ZI_ENTRY_QUEUE_NAME, 24 * 10> packet;
	packet->PacketType = HEADER_ZI_ENTRY_QUEUE_NAME;
	std::list<std::string> names;
	CEntryQueueMgr::GetObj()->GetNames(names);
	CEntryLobbyMgr::GetObj()->GetNames(names);
	for (std::list<std::string>::iterator it = names.begin(); it != names.end(); ++it)
		packet.add((unsigned char*)it->c_str(), 24);  // 24 bytes whatever the length: what follows the zero is garbage
	const size_t size = packet.size();
	if (size > 4)
	{
		packet->PacketLength = (short)size;
		C2InterServerClient::GetObj()->Send(packet->PacketLength, packet);
	}
}

// OFFSET: 0x00680C2F
// FUNCTION: fn_16023
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_COMMAND(const PACKET_IZ_MEMORIALDUNGEON_COMMAND& in_Packet)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_Packet.AID, 0));
	if (pc != NULL && in_Packet.GID == pc->GetCharacterID())
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			short msgID;
			unsigned long color;
		} packet;
#pragma pack(pop)
		switch (in_Packet.Command)
		{
		case 0:
			pc->ForceMapMove_To_RestartMap();
			break;
		case 1:  // the leader's request to end the dungeon was done
			packet.PacketType = 0x9cd;
			packet.msgID = 0xaef;
			packet.color = 0xff;
			pc->Send(sizeof(packet), (const char*)&packet);
			break;
		case 2:  // or not
			packet.PacketType = 0x9cd;
			packet.msgID = 0xaf0;
			packet.color = 0xff;
			pc->Send(sizeof(packet), (const char*)&packet);
			pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 0x388, 4, timeGetTime());
			break;
		}
	}
}

// IZ_BROADCASTING_SPECIAL_ITEM_OBTAIN: the inter server's packet is passed on to every player of this zone as ZC_ (0x7fd)
// OFFSET: 0x006806E0
// FUNCTION: fn_16009
void CISvrIOPacketHandler::OnIZ_BROADCASTING_SPECIAL_ITEM_OBTAIN(const std::vector<unsigned char>& in_Packet)
{
	char* buf = (char*)&in_Packet[0];
	*(short*)buf = 0x7fd;
	CCharacterMgr::GetObj()->BroadCast(*(short*)(buf + 2), buf);
}

// Send_PACKET_ZI_PARTY_JOIN_REQ_ACK: a player's answer to a party invitation goes to the inter server
// OFFSET: 0x00682A99
// FUNCTION: fn_16067
void Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(unsigned long in_AID, unsigned long in_requesterAID, PACKET_ZC_PARTY_JOIN_REQ_ACK::enumAnswer in_Answer)
{
	PACKET_ZI_PARTY_JOIN_REQ_ACK packet = { 0 };
	packet.PacketType = HEADER_ZI_PARTY_JOIN_REQ_ACK;
	packet.targetAID = in_AID;
	packet.GRID = in_requesterAID;
	packet.answer = in_Answer;
	C2InterServerClient::GetObj()->Send(sizeof(packet), (const char*)&packet);
}

// IZ_PARTY_JOIN_REQ_ACK: the invited player's answer, passed on to the one who invited
// OFFSET: 0x00681E05
// FUNCTION: fn_16045
void CISvrIOPacketHandler::OnIZ_PARTY_JOIN_REQ_ACK(const PACKET_IZ_PARTY_JOIN_REQ_ACK& in_packet)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.requestAID, 0));
	if (pc != NULL)
		Sned_PACKET_ZC_PARTY_JOIN_REQ_ACK(pc, in_packet.characterName, in_packet.answer);
}

// The party's and whisper's answers: passed on to the player as a message

// OFFSET: 0x006828A9
// FUNCTION: fn_16062
void CISvrIOPacketHandler::OnUserCount(int len)
{
	PACKET_IZ_USER_COUNT packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_USER_COUNT, packet.count, 0, 0, MSGpar::CVar());
}

void CISvrIOPacketHandler::OnAddMemberToGroup(int len)
{
	PACKET_IZ_ADD_MEMBER_TO_GROUP2 packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.receiverAID, CM_ADD_MEMBER_TO_GROUP, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x0068006E
// FUNCTION: fn_15995
void CISvrIOPacketHandler::OnDeleteMemberFromGroup(int len)
{
	PACKET_IZ_DELETE_MEMBER_FROM_GROUP packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.receiverAID, CM_DELETE_MEMBER_FROM_GROUP, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x0067FC75
// FUNCTION: fn_15985
void CISvrIOPacketHandler::OnAckMakeGroup(int len)
{
	PACKET_IZ_ACK_MAKE_GROUP packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_ACK_MAKE_GROUP, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x0067FCBC
// FUNCTION: fn_15986
void CISvrIOPacketHandler::OnAckReqJoinGroup(int len)
{
	PACKET_IZ_ACK_REQ_JOIN_GROUP packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_ACK_REQ_JOIN_GROUP, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x0068217C
// FUNCTION: fn_16053
void CISvrIOPacketHandler::OnReqJoinGroup(int len)
{
	PACKET_IZ_REQ_JOIN_GROUP packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_REQ_JOIN_GROUP, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x006802C7
// FUNCTION: fn_16001
void CISvrIOPacketHandler::OnGRIDUpdate(int len)
{
	PACKET_ZI_GRID_UPDATE packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_GRID_UPDATE, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// The handlers the base build inlined into DispatchPacket. Most are empty: this zone reads the battleground queue's,
// lobby's and ranker effect's packets and does nothing with them.
__forceinline void CISvrIOPacketHandler::OnAckGuildZeny(int len)
{
}

// ASB6 0x5f754c: the invitation of CZ_REQ_JOIN_GUILD2 arrives at the invited player's zone
// OFFSET: 0x006821C3
// FUNCTION: fn_16054
void CISvrIOPacketHandler::OnReqJoinGuild2(const PACKET_IZ_REQ_JOIN_GUILD2& in_packet)
{
	if (in_packet.AID == 0 || in_packet.ReqAID == 0)
		return;
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	CMapRes* mapRes = pc->m_mapRes;
	if (mapRes == NULL)
		return;
	if (mapRes->IsAgit() && CSiegeMgr::GetObj()->IsSiege(pc->IsItPossible(0x20)) == true)
		pc->SendZCMsgToOtherZone(in_packet.ReqAID, 0x82d);
	else if (pc->IsItPossible(45) != 0)  // MAPPROPERTY_PREVENT_GUILD_JOIN
		pc->SendZCMsgToOtherZone(in_packet.ReqAID, 0xa81);
	else
	{
	PACKET_ZC_REQ_JOIN_GUILD request = { 0 };
	request.GDID = in_packet.GDID;
	memcpy_s(request.guildName, 24, in_packet.guildName, 24);
	request.PacketType = HEADER_ZC_REQ_JOIN_GUILD;
	CCharacter* invited = CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (invited == NULL)
		return;
	int GID = 0;
	invited->GetParameterValue(VAR_CHARACTERID, GID);
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)NULL, in_packet.AID, CM_SEND_PACKET, sizeof(request), (int)&request, 0,
		MSGpar::CVar());
	PACKET_ZI_LIST_JOIN_GUILD_INSERT_GID insert = { 0 };
	insert.PacketType = HEADER_ZI_LIST_JOIN_GUILD_INSERT_GID;
	insert.GDID = in_packet.GDID;
	insert.AID = in_packet.AID;
	insert.GID = GID;
	CCharacterMgr::GetObj()->SendToIServer(sizeof(insert), (char*)&insert);
	}
}

__forceinline void CISvrIOPacketHandler::OnINSTANTMAP_PLAYER_ENTER(const PACKET_IZ_INSTANTMAP_PLAYER_ENTER& in_packet)
{
}

 // OFFSET: 0x00680B0B
 // FUNCTION: fn_16020
 void CISvrIOPacketHandler::OnIZ_LEAVE_GROUP(const PACKET_IZ_LEAVE_GROUP& in_packet)
{
	CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	memset(pc->m_characterInfo.partyID, 0, sizeof(pc->m_characterInfo.partyID));
	pc->ResetGroupMember();
}

__forceinline void CISvrIOPacketHandler::OnIZ_GPK_DYNCODE_RELOAD(const PACKET_IZ_GPK_DYNCODE_RELOAD& in_packet)
{
}

__forceinline void CISvrIOPacketHandler::OnIZ_IRMAIL_NOTIFY(const PACKET_IZ_IRMAIL_NOTIFY& in_packet)
{
}

// The battleground's queues and lobbies: ASB6 passes the inter server's answers on to the player. The five NOTIFY_*
// requests, ENTRY_QUEUE_LOGOUT and ENTRY_QUEUE_RANKING go to the zone that has the queue or lobby (CEntryQueueMgr.h).
 // OFFSET: 0x00680ABB
 // FUNCTION: fn_16019
 void CISvrIOPacketHandler::OnIZ_INFO_ENTRY_QUEUE_APPLY(const PACKET_IZ_INFO_ENTRY_QUEUE_APPLY& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->NotifyEntryQueueApply(in_packet.EntryQueueName, in_packet.Ranking);
}


 // OFFSET: 0x00682027
 // FUNCTION: fn_16049
 void CISvrIOPacketHandler::OnIZ_RESULT_ENTRY_QUEUE_APPLY(const PACKET_IZ_RESULT_ENTRY_QUEUE_APPLY& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->AckEntryQueueApply(in_packet.Result, in_packet.EntryQueueName);
}


 // OFFSET: 0x00682079
 // FUNCTION: fn_16050
 void CISvrIOPacketHandler::OnIZ_RESULT_ENTRY_QUEUE_CANCEL(const PACKET_IZ_RESULT_ENTRY_QUEUE_CANCEL& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->AckEntryQueueCancel(in_packet.Result, in_packet.EntryQueueName);
}

 // OFFSET: 0x006808B3
 // FUNCTION: fn_16014
 void CISvrIOPacketHandler::OnIZ_ENTRY_QUEUE_ADMISSION(const PACKET_IZ_ENTRY_QUEUE_ADMISSION& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->NotifyEntryQueueAdmission(in_packet.EntryQueueName);
}


 // OFFSET: 0x00681FD5
 // FUNCTION: fn_16048
 void CISvrIOPacketHandler::OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT(
	const PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->AckEntryQueueAdmission(in_packet.Result, in_packet.EntryQueueName);
}


 // FOLDED: fn_16048
 void CISvrIOPacketHandler::OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE(
	const PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->AckEntryQueueAdmission(in_packet.Result, in_packet.EntryQueueName);
}

// OFFSET: 0x00680B55
// FUNCTION: fn_16021
void CISvrIOPacketHandler::OnIZ_LOBBY_ADMISSION(const PACKET_IZ_LOBBY_ADMISSION& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc == NULL)
		return;
	pc->NotifyLobbyAdmission(in_packet.EntryQueueName, in_packet.LobbyName);
}

// OFFSET: 0x00680BB7
// FUNCTION: fn_16022
void CISvrIOPacketHandler::OnIZ_LOBBY_ADMISSION_V2(const PACKET_IZ_LOBBY_ADMISSION_V2& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc == NULL)
		return;
	pc->SetBattleFieldInfo(in_packet.CampCode, in_packet.xPos, in_packet.yPos, true);
	pc->NotifyLobbyAdmission(in_packet.EntryQueueName, in_packet.LobbyName);
}


// OFFSET: 0x006820CB
// FUNCTION: fn_16051
void CISvrIOPacketHandler::OnIZ_RESULT_LOBBY_ADMISSION_ACCEPT(const PACKET_IZ_RESULT_LOBBY_ADMISSION_ACCEPT& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc == NULL)
		return;
	pc->AckLobbyAdmission(in_packet.Result, in_packet.EntryQueueName, in_packet.LobbyName);
}


// FOLDED: fn_16051
void CISvrIOPacketHandler::OnIZ_RESULT_LOBBY_ADMISSION_REFUSE(const PACKET_IZ_RESULT_LOBBY_ADMISSION_REFUSE& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc == NULL)
		return;
	pc->AckLobbyAdmission(in_packet.Result, in_packet.EntryQueueName, in_packet.LobbyName);
}


// OFFSET: 0x0068094C
// FUNCTION: fn_16016
void CISvrIOPacketHandler::OnIZ_ENTRY_QUEUE_MOVE_ROOM(const PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc != NULL)
	{
		MAPMOVE_MSG msg = {0};
		msg.Set(in_packet.mapName, (unsigned short)in_packet.xPos, (unsigned short)in_packet.yPos, pc->GetAccountID());
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
}

// FOLDED: fn_16016
void CISvrIOPacketHandler::OnIZ_LOBBY_MOVE_ROOM(const PACKET_IZ_LOBBY_MOVE_ROOM& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc != NULL)
	{
		MAPMOVE_MSG msg = {0};
		msg.Set(in_packet.mapName, (unsigned short)in_packet.xPos, (unsigned short)in_packet.yPos, pc->GetAccountID());
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
}


 // FOLDED: fn_16019
 void CISvrIOPacketHandler::OnIZ_NOTIFY_ENTRY_QUEUE_RANKING(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING& in_packet)
{
	if (CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID))
		pc->NotifyEntryQueueApply(in_packet.EntryQueueName, in_packet.Ranking);
}

 // OFFSET: 0x00681C8F
 // FUNCTION: fn_16042
 void CISvrIOPacketHandler::OnIZ_NOTIFY_MAKERRANK(const PACKET_IZ_NOTIFY_MAKERRANK& in_packet)
{
	(*CMakerRankMgr::GetObj()).SetMakerRankList(in_packet);
}

__forceinline void CISvrIOPacketHandler::OnIZ_SET_EFFECT_HIGH_RANKER(const PACKET_IZ_SET_EFFECT_HIGH_RANKER& in_packet)
{
}

__forceinline void CISvrIOPacketHandler::OnIZ_RESET_EFFECT_HIGH_RANKER(const PACKET_IZ_RESET_EFFECT_HIGH_RANKER& in_packet)
{
}

// ASB6 0x5f9568: the member counts of all clans; dropped when the number of entries doesn't fit the length
// OFFSET: 0x006807F4
// FUNCTION: fn_16013
void CISvrIOPacketHandler::OnClanConnectInfoAll(int in_Length)
{
	char* buf = (char*)_malloca(in_Length);
	m_recvQueue->GetData(in_Length, buf);
	const PACKET_IZ_CLAN_CONNECTINFO_ALL* packet = (const PACKET_IZ_CLAN_CONNECTINFO_ALL*)buf;
	std::vector<CClanSystem::ConnectInfo> list;
	const int count = (packet->PacketLength - sizeof(PACKET_IZ_CLAN_CONNECTINFO_ALL)) / sizeof(CClanSystem::ConnectInfo);
	if (count != packet->Count)
	{
		_freea(buf);
		return;
	}
	const CClanSystem::ConnectInfo* info = (const CClanSystem::ConnectInfo*)(packet + 1);
	for (int i = 0; i < count; ++i)
		list.push_back(info[i]);
	CClanSystem::GetObj()->UpdateConnectInfo(list);
	_freea(buf);
}

// ASB6 0x5f9688
// OFFSET: 0x00680732
// FUNCTION: fn_16011
void CISvrIOPacketHandler::OnClanChat(int in_Length)
{
	char* buf = (char*)_malloca(in_Length);
	m_recvQueue->GetData(in_Length, buf);
	const PACKET_IZ_CLAN_CHAT* packet = (const PACKET_IZ_CLAN_CHAT*)buf;
	if (packet->PacketLength == in_Length)
	{
		const int length = in_Length - (int)sizeof(PACKET_IZ_CLAN_CHAT);
		if (length <= 220)
			CClanSystem::GetObj()->BroadCastChat(packet->ClanID, buf + sizeof(PACKET_IZ_CLAN_CHAT), length);
	}
	_freea(buf);
}

// A packet of fixed size, read from the queue into a cleared packet and passed to its handler
#define ISVR_FIXED_PACKET(header, type, handler) \
	case header: \
	{ \
		type packet = { 0 }; \
		m_recvQueue->GetData(sizeof(packet), (char*)&packet); \
		handler(packet); \
	} \
	break;

// The same, into a packet that isn't cleared first
#define ISVR_RAW_PACKET(header, type, handler) \
	case header: \
	{ \
		type packet; \
		m_recvQueue->GetData(sizeof(packet), (char*)&packet); \
		handler(packet); \
	} \
	break;

// OFFSET: 0x0067E82D
// FUNCTION: fn_15983
int CISvrIOPacketHandler::DispatchPacket(short in_Header, int in_Length)
{
	switch (in_Header)
	{
	ISVR_FIXED_PACKET(HEADER_IZ_INFO_ENTRY_QUEUE_APPLY, PACKET_IZ_INFO_ENTRY_QUEUE_APPLY, OnIZ_INFO_ENTRY_QUEUE_APPLY)
	case HEADER_IZ_NOTIFY_ENTRY_QUEUE_APPLY:
	{
		char* buf = (char*)_malloca(in_Length);
		m_recvQueue->GetData(in_Length, buf);
		OnIZ_NOTIFY_ENTRY_QUEUE_APPLY(*reinterpret_cast<PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY*>(buf));
		_freea(buf);
	}
	break;
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_ENTRY_QUEUE_APPLY, PACKET_IZ_RESULT_ENTRY_QUEUE_APPLY, OnIZ_RESULT_ENTRY_QUEUE_APPLY)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_ENTRY_QUEUE_CANCEL, PACKET_IZ_NOTIFY_ENTRY_QUEUE_CANCEL, OnIZ_NOTIFY_ENTRY_QUEUE_CANCEL)
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_ENTRY_QUEUE_CANCEL, PACKET_IZ_RESULT_ENTRY_QUEUE_CANCEL, OnIZ_RESULT_ENTRY_QUEUE_CANCEL)
	ISVR_FIXED_PACKET(HEADER_IZ_ENTRY_QUEUE_ADMISSION, PACKET_IZ_ENTRY_QUEUE_ADMISSION, OnIZ_ENTRY_QUEUE_ADMISSION)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT, PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT,
		OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT)
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT, PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT,
		OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE, PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE,
		OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE)
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE, PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE,
		OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE)
	ISVR_FIXED_PACKET(HEADER_IZ_LOBBY_ADMISSION, PACKET_IZ_LOBBY_ADMISSION, OnIZ_LOBBY_ADMISSION)
	ISVR_FIXED_PACKET(HEADER_IZ_LOBBY_ADMISSION_V2, PACKET_IZ_LOBBY_ADMISSION_V2, OnIZ_LOBBY_ADMISSION_V2)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT, PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT,
		OnIZ_NOTIFY_LOBBY_ADMISSION_ACCEPT)
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_LOBBY_ADMISSION_ACCEPT, PACKET_IZ_RESULT_LOBBY_ADMISSION_ACCEPT,
		OnIZ_RESULT_LOBBY_ADMISSION_ACCEPT)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE, PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE,
		OnIZ_NOTIFY_LOBBY_ADMISSION_REFUSE)
	ISVR_FIXED_PACKET(HEADER_IZ_RESULT_LOBBY_ADMISSION_REFUSE, PACKET_IZ_RESULT_LOBBY_ADMISSION_REFUSE,
		OnIZ_RESULT_LOBBY_ADMISSION_REFUSE)
	ISVR_FIXED_PACKET(HEADER_IZ_ENTRY_QUEUE_LOGOUT, PACKET_IZ_ENTRY_QUEUE_LOGOUT, OnIZ_ENTRY_QUEUE_LOGOUT)
	ISVR_FIXED_PACKET(HEADER_IZ_ENTRY_QUEUE_MOVE_ROOM, PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM, OnIZ_ENTRY_QUEUE_MOVE_ROOM)
	ISVR_FIXED_PACKET(HEADER_IZ_LOBBY_MOVE_ROOM, PACKET_IZ_LOBBY_MOVE_ROOM, OnIZ_LOBBY_MOVE_ROOM)
	ISVR_FIXED_PACKET(HEADER_IZ_ENTRY_QUEUE_RANKING, PACKET_IZ_ENTRY_QUEUE_RANKING, OnIZ_ENTRY_QUEUE_RANKING)
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_ENTRY_QUEUE_RANKING, PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING, OnIZ_NOTIFY_ENTRY_QUEUE_RANKING)
	ISVR_FIXED_PACKET(HEADER_IZ_SET_EFFECT_HIGH_RANKER, PACKET_IZ_SET_EFFECT_HIGH_RANKER, OnIZ_SET_EFFECT_HIGH_RANKER)
	ISVR_FIXED_PACKET(HEADER_IZ_RESET_EFFECT_HIGH_RANKER, PACKET_IZ_RESET_EFFECT_HIGH_RANKER, OnIZ_RESET_EFFECT_HIGH_RANKER)
	ISVR_FIXED_PACKET(HEADER_IZ_AUTH_ACK, PACKET_IZ_AUTH_ACK, OnIZ_AUTH_ACK)
	ISVR_RAW_PACKET(HEADER_IZ_IRMAIL_NOTIFY, PACKET_IZ_IRMAIL_NOTIFY, OnIZ_IRMAIL_NOTIFY)
	case HEADER_IZ_BROADCASTING_SPECIAL_ITEM_OBTAIN:
	{
		std::vector<unsigned char> packet(in_Length, 0);
		m_recvQueue->GetData(in_Length, (char*)&packet[0]);
		OnIZ_BROADCASTING_SPECIAL_ITEM_OBTAIN(packet);
	}
	break;
	ISVR_FIXED_PACKET(HEADER_IZ_MEMORIALDUNGEON_OPENSTATE, PACKET_IZ_MEMORIALDUNGEON_OPENSTATE, OnIZ_MEMORIALDUNGEON_OPENSTATE)
	ISVR_FIXED_PACKET(HEADER_IZ_LEAVE_GROUP, PACKET_IZ_LEAVE_GROUP, OnIZ_LEAVE_GROUP)
	ISVR_FIXED_PACKET(HEADER_IZ_MEMORIALDUNGEON_COMMAND, PACKET_IZ_MEMORIALDUNGEON_COMMAND, OnIZ_MEMORIALDUNGEON_COMMAND)
	ISVR_FIXED_PACKET(HEADER_IZ_MEMORIALDUNGEON_VISA, PACKET_IZ_MEMORIALDUNGEON_VISA, OnIZ_MEMORIALDUNGEON_VISA)
	ISVR_FIXED_PACKET(HEADER_IZ_MEMORIALDUNGEON_SYNC, PACKET_IZ_MEMORIALDUNGEON_SYNC, OnIZ_MEMORIALDUNGEON_SYNC)
	case HEADER_IZ_MEMORIALDUNGEON_SYNC2: OnIZ_MEMORIALDUNGEON_SYNC2(in_Length); break;
	ISVR_RAW_PACKET(HEADER_IZ_MEMORIALDUNGEON_NOTIFY, PACKET_IZ_MEMORIALDUNGEON_NOTIFY, OnIZ_MEMORIALDUNGEON_NOTIFY)
	ISVR_RAW_PACKET(HEADER_IZ_MEMORIALDUNGEON_INFO, PACKET_IZ_MEMORIALDUNGEON_INFO, OnIZ_MEMORIALDUNGEON_INFO)
	case HEADER_IZ_MEMORIALDUNGEON_INFO2: OnIZ_MEMORIALDUNGEON_INFO2(in_Length); break;
	ISVR_RAW_PACKET(HEADER_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY, PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY,
		OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY)
	ISVR_RAW_PACKET(HEADER_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO, PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO,
		OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO)
	case HEADER_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2: OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(in_Length); break;
	ISVR_FIXED_PACKET(HEADER_IZ_PARTY_JOIN_REQ_ACK, PACKET_IZ_PARTY_JOIN_REQ_ACK, OnIZ_PARTY_JOIN_REQ_ACK)
	ISVR_FIXED_PACKET(HEADER_IZ_PARTY_JOIN_REQ, PACKET_IZ_PARTY_JOIN_REQ, OnIZ_PARTY_JOIN_REQ)
	ISVR_RAW_PACKET(HEADER_IZ_MEMORIALDUNGEON_MSG, PACKET_IZ_MEMORIALDUNGEON_MSG, OnIZ_MEMORIALDUNGEON_MSG)
	case HEADER_IZ_MEMORIALDUNGEON_MSG2: OnIZ_MEMORIALDUNGEON_MSG2(in_Length); break;
	ISVR_FIXED_PACKET(HEADER_XX_CONNECT, PACKET_XX_CONNECT, OnXX_CONNECT)
	ISVR_FIXED_PACKET(HEADER_XX_DISCONNECT, PACKET_XX_DISCONNECT, OnXX_DISCONNECT)
	ISVR_RAW_PACKET(HEADER_IZ_INSTNATMAP_DESTROY, PACKET_IZ_INSTNATMAP_DESTROY, OnINSTNATMAP_DESTROY)
	ISVR_RAW_PACKET(HEADER_IZ_INSTANTMAP_PLAYER_ENTER, PACKET_IZ_INSTANTMAP_PLAYER_ENTER, OnINSTANTMAP_PLAYER_ENTER)
	ISVR_RAW_PACKET(0x2eff, PACKET_IZ_INSTANTMAP_CREATE_REQ, OnINSTANTMAP_CREATE_REQ)  // 0x29be with the party
	case HEADER_PING:
	{
		PACKET_PING packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	}
	break;
	case HEADER_IZ_USER_COUNT: OnUserCount(in_Length); break;
	case HEADER_IZ_BROADCAST:
	{
		char* packet = (char*)_malloca(in_Length);
		if (packet != NULL)
		{
			m_recvQueue->GetData(in_Length, packet);
			OnIZ_BROADCAST((const PACKET_IZ_BROADCAST*)packet);
			_freea(packet);
		}
	}
	break;
	case HEADER_IZ_ADD_MEMBER_TO_GROUP:
	case HEADER_IZ_ADD_MEMBER_TO_GROUP2: OnAddMemberToGroup3(in_Length); break;  // of 0x2ef2's form too
	case HEADER_IZ_DELETE_MEMBER_FROM_GROUP: OnDeleteMemberFromGroup(in_Length); break;
	case HEADER_IZ_ACK_MAKE_GROUP: OnAckMakeGroup(in_Length); break;
	case HEADER_IZ_GROUP_LIST:
	case 0x2ef3: OnGroupList(in_Length); break;
	case HEADER_IZ_ACK_REQ_JOIN_GROUP: OnAckReqJoinGroup(in_Length); break;
	case HEADER_IZ_REQ_JOIN_GROUP: OnReqJoinGroup(in_Length); break;
	case HEADER_ZI_GRID_UPDATE: OnGRIDUpdate(in_Length); break;
	case HEADER_IZ_CHAT_PARTY:
	{
		char* packet = (char*)_malloca(in_Length);
		if (packet != NULL)
		{
			m_recvQueue->GetData(in_Length, packet);
			OnChatParty(*reinterpret_cast<const PACKET_IZ_CHAT_PARTY*>(packet));
			_freea(packet);
		}
	}
	break;
	case HEADER_IZ_DISCONNECT_ALL: OnDisconnectAll(in_Length); break;
	case HEADER_IZ_REQ_SERVERSTATE: OnReqServerState(in_Length); break;
	case HEADER_IZ_RESULT_MAKE_GUILD: OnResultGuildMake(in_Length); break;
	case HEADER_IZ_REQ_JOIN_GUILD: OnReqJoinGuild(in_Length); break;
	case HEADER_IZ_REQ_JOIN_GUILD2:
	{
		PACKET_IZ_REQ_JOIN_GUILD2 packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnReqJoinGuild2(packet);
	}
	break;
	case HEADER_IZ_ACK_REQ_JOIN_GUILD: OnAckReqJoinGuild(in_Length); break;
	case HEADER_IZ_UPDATE_CHARGDID: OnUpdateCharGDID(in_Length); break;
	case HEADER_IZ_GUILDINFO_TOD: OnGuildInfo(in_Length); break;
	case HEADER_IZ_GUILD_ZENY: OnAckGuildZeny(in_Length); break;
	case HEADER_IZ_DISCONNECT_CHARACTER: OnDisconnectCharacter(in_Length); break;
	case HEADER_IZ_MOVE: OnSpecialMove(in_Length); break;
	case HEADER_IZ_DIVORCE: OnDivorce(in_Length); break;
	case HEADER_IZ_FRIENDS_LIST: OnFriendsList(in_Length); break;
	case HEADER_IZ_FRIENDS_STATE: OnFriendsState(in_Length); break;
	case HEADER_IZ_ADD_FRIENDS: OnAddFriend(in_Length); break;
	case HEADER_IZ_DELETE_FRIENDS: OnDeleteFriends(in_Length); break;
	case HEADER_IZ_GUILD_CHANGEOWNER_AGIT: OnChangeOwnerAgit(in_Length); break;
	// the guild packets of fixed size: passed on to the guild manager whole
	case HEADER_IZ_MYGUILD_BASICINFO:
	case HEADER_IZ_ACK_LEAVE_GUILD:
	case HEADER_IZ_ACK_BAN_GUILD:
	case HEADER_IZ_ACK_BAN_GUILD_SSO:
	case HEADER_IZ_REQ_DISORGANIZE_GUILD_RESULT:
	case HEADER_IZ_UPDATE_CHARSTAT:
	case HEADER_IZ_GUILD_NOTICE:
	case HEADER_IZ_ACK_REQ_ALLY_GUILD:
	case HEADER_IZ_ADD_ALLY_GUILD:
	case HEADER_IZ_ADD_HOSTILE_GUILD:
	case HEADER_IZ_GUILD_MEMBER_ADD:
	case HEADER_IZ_DELETE_RELATED_GUILD:
	case HEADER_IZ_ADD_EXP:
	case HEADER_IZ_GUILD_MEMBERINFO_FRAG:
	case HEADER_IZ_GUILD_ZENY_UPDATE_ALL:
	case HEADER_IZ_GUILD_CHANGEMAXUSER:
	case HEADER_IZ_FREE_GUILD:
	case HEADER_IZ_GUILD_MAP_CHANGE:
	case HEADER_IZ_GET_GUILD_EMBLEM_IMG2:
	case 0x2ef7:  // ban
	case 0x2ef8:  // leave
	{
		GUILD_PACKET_HEAD6 head;
		m_recvQueue->PeekData(sizeof(head), (char*)&head);
		m_recvQueue->GetData(in_Length, m_PacketBuffer);
		g_ZGuildMgr.SendPacket(head.GDID, head.PacketType, in_Length, m_PacketBuffer);
	}
	break;
	// the guild packets of variable size
	case HEADER_IZ_ACK_MYGUILD_MEMBER_INFO:
	case HEADER_IZ_ACK_MYGUILD_POSITION:
	case HEADER_IZ_ACK_MYGUILD_BANISH:
	case HEADER_IZ_ACK_MYGUILD_LIST:
	case HEADER_IZ_GET_GUILD_EMBLEM_IMG:
	case HEADER_IZ_MEMBERMGR_INFO:
	case HEADER_IZ_ACK_CHANGE_MEMBERPOS:
	case HEADER_IZ_ACK_OPEN_MEMBER_INFO:
	case HEADER_IZ_ACK_GUILD_POSITION_INFO:
	case HEADER_IZ_SKILL_INFO:
	case HEADER_IZ_BAN_LIST:
	case HEADER_IZ_OTHER_GUILD_LIST:
	case HEADER_IZ_GUILD_LIST_TOD:
	case HEADER_IZ_GUILD_MEMBERINFO_TOD:
	case HEADER_IZ_GUILD_ALLYINFO_TOD:
	case HEADER_IZ_GUILD_BANISHINFO_TOD:
	case HEADER_IZ_GUILD_MPOSITION_TOD:
	case HEADER_IZ_GUILD_NOTICE_TOD:
	case HEADER_IZ_GUILD_CHAT:
	case HEADER_IZ_GUILD_NOTIFYSKILLDATA:
	{
		GUILD_PACKET_HEAD8 head;
		m_recvQueue->PeekData(sizeof(head), (char*)&head);
		int ret = m_recvQueue->GetData(in_Length, m_PacketBuffer);
		if (ret == -1)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 1688,
				"Error m_recvQueue->GetData Size = %d, QSize = %d, FSize = %d", ret, m_recvQueue->GetSize(),
				m_recvQueue->GetFreeSize());
			m_recvQueue->Reset();
		}
		g_ZGuildMgr.SendPacket(head.GDID, head.PacketType, in_Length, m_PacketBuffer);
	}
	break;
	ISVR_FIXED_PACKET(HEADER_IZ_NOTIFY_MAKERRANK, PACKET_IZ_NOTIFY_MAKERRANK, OnIZ_NOTIFY_MAKERRANK)
	case HEADER_IZ_ACK_LOGON: OnAckLogon(in_Length); break;
	case HEADER_IZ_CHK_PROCESSTIME: OnChkProcessTime(in_Length); break;
	case HEADER_IZ_REQ_GROUPINFO_CHANGE_V2: OnReqGroupInfoChangeV2(in_Length); break;
	case HEADER_IZ_CHANGE_GROUP_MASTER: OnChangeGroupMaster(in_Length); break;
	case HEADER_IZ_SEEK_PARTY: OnSeekParty(in_Length); break;
	case HEADER_ZI_SEEK_PARTY_MEMBER: OnSeekPartyMember(in_Length); break;
	case HEADER_IZ_PARTY_BOOKING_NOTIFY_INSERT:
	{
		PACKET_IZ_PARTY_BOOKING_NOTIFY_INSERT packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		CPartyBookingSystemMgr::GetObj()->CompleteInsert(packet.GID, packet.Info);
	}
	break;
	case HEADER_IZ_PARTY_BOOKING_NOTIFY_DELETE:
	{
		PACKET_IZ_PARTY_BOOKING_NOTIFY_DELETE packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		CPartyBookingSystemMgr::GetObj()->CompleteDelete(packet.Index);
	}
	break;
	case HEADER_IZ_PARTY_BOOKING_NOTIFY_UPDATE:
	{
		PACKET_IZ_PARTY_BOOKING_NOTIFY_UPDATE packet;
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		CPartyBookingSystemMgr::GetObj()->CompleteUpdate(packet.Index, packet.Job);
	}
	break;
	ISVR_RAW_PACKET(HEADER_IZ_GPK_DYNCODE_RELOAD, PACKET_IZ_GPK_DYNCODE_RELOAD, OnIZ_GPK_DYNCODE_RELOAD)
	ISVR_RAW_PACKET(HEADER_IZ_REQ_EDIT_EXP, PACKET_IZ_REQ_EDIT_EXP, OnIZ_REQ_EDIT_EXP)
	case HEADER_IZ_CLAN_CONNECTINFO:
	{
		PACKET_IZ_CLAN_CONNECTINFO packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnClanConnectInfo(packet);
	}
	break;
	case HEADER_IZ_CLAN_CONNECTINFO_ALL: OnClanConnectInfoAll(in_Length); break;
	case HEADER_IZ_CLAN_CHAT: OnClanChat(in_Length); break;
	case HEADER_IZ_ACK_JOIN_CLAN:
	{
		PACKET_IZ_ACK_JOIN_CLAN packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		CClanSystem::GetObj()->AckJoinClan(packet.ClanID, packet.GID);
	}
	break;
	case HEADER_IZ_ACK_LEAVE_CLAN:
	{
		PACKET_IZ_ACK_LEAVE_CLAN packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		CClanSystem::GetObj()->AckLeaveClan(packet.ClanID, packet.GID);
	}
	break;
	case HEADER_IZ_ACK_USER_CLANINFO:
	{
		PACKET_IZ_ACK_USER_CLANINFO packet = { 0 };
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnAckUserClanInfo(packet);
	}
	break;
	case 0x2eed: OnAddFriendCount(in_Length); break;
	case 0x2ef2: OnAddMemberToGroup3(in_Length); break;
	ISVR_FIXED_PACKET(0x2f10, PACKET_IZ_REQ_ADD_FRIENDS, OnReqAddFriends)
	case 0x2f0c:
	{
		char* packet = (char*)_malloca(in_Length);
		if (packet != NULL)
		{
			m_recvQueue->GetData(in_Length, packet);
			OnGroupList3(*reinterpret_cast<const PACKET_IZ_GROUP_LIST3*>(packet));
			_freea(packet);
		}
	}
	break;
	case 0x2f32: OnGuildEmblemVersion(in_Length); break;
	// read and dropped in the exe
	ISVR_FIXED_PACKET(0x2efe, PACKET_IZ_IGNORED<0x28>, OnIgnoredPacket)
	case 0x2f02:
	{
		PACKET_IZ_IGNORED<0x22> packet;
		SecureZeroMemory(&packet, sizeof(packet));
		m_recvQueue->GetData(in_Length, (char*)&packet);
		OnIgnoredPacket(packet);
	}
	break;
	case 0x2f0b:
	{
		char* packet = (char*)_malloca(in_Length);
		if (packet != NULL)
		{
			m_recvQueue->GetData(in_Length, packet);
			_freea(packet);
		}
	}
	break;
	case 0x2f1e:
	{
		char* packet = (char*)_malloca(in_Length);
		if (packet != NULL)
		{
			m_recvQueue->GetData(in_Length, packet);
			_freea(packet);
		}
	}
	break;
	ISVR_FIXED_PACKET(0x2f0e, PACKET_IZ_IGNORED<0x2a>, OnIgnoredPacket)
	ISVR_FIXED_PACKET(0x2f14, PACKET_IZ_IGNORED<0x54>, OnIgnoredPacket)
	ISVR_FIXED_PACKET(0x2f1c, PACKET_IZ_IGNORED<0x3e>, OnIgnoredPacket)
	case 0x2f39:
	{
		PACKET_IZ_IGNORED<0xb> packet = { 0 };
		m_recvQueue->GetData(in_Length, (char*)&packet);
		On2f39(packet);
	}
	break;
	default:
		m_recvQueue->Reset();
		// 0x67f89f logs nothing
		return 0;
	}
	return -1;
}

extern bool g_IsDisconnectAll;  // CharacterMgr.cpp
extern int g_loopCountPerSec;  // ZoneProcess.cpp
extern int g_ZoneInterLoginValue;
extern int g_ZoneInterLoginError;


// DisconnectAll: the inter server shuts this zone's users out. Stops the accept handler, marks the shutdown, tells
// every user (SC_NOTIFY_BAN, 0 = server shutdown), logs it and closes the logs.
// OFFSET: 0x0067E7D4
// FUNCTION: fn_15982
void DisconnectAll()
{
	g_zsAcceptHandler.m_acceptable = 0;
	g_IsDisconnectAll = true;
	PACKET_SC_NOTIFY_BAN outpacket;
	outpacket.PacketType = HEADER_SC_NOTIFY_BAN;
	outpacket.ErrorCode = 0;
	CCharacterMgr::GetObj()->BroadCastExceptME(sizeof(outpacket), (char*)&outpacket, "gravity");
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 2237, "DisconnectAll()");
	shutdownlog();
}

// OFFSET: 0x006800B5
// FUNCTION: fn_15996
void CISvrIOPacketHandler::OnDisconnectAll(int len)
{
	struct
	{
		short PacketType;
	} packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	DisconnectAll();
}

// OFFSET: 0x006803A2
// FUNCTION: fn_16003
void CISvrIOPacketHandler::OnGuildInfo(int len)
{
	PACKET_IZ_GUILDINFO_TOD packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	g_ZGuildMgr.MakeGuild(packet.GDID, &packet.Data);
}

// OFFSET: 0x0067FF77
// FUNCTION: fn_15992
void CISvrIOPacketHandler::OnChangeOwnerAgit(int len)
{
	PACKET_IZ_GUILD_CHANGEOWNER_AGIT packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CAgitMapRes::OnNotifyFromInter(packet.mapName, packet.newGDID);
}

// The inter server asks for this zone's state: answer with the server ID, the user count and the loop rate.
// OFFSET: 0x006823B6
// FUNCTION: fn_16056
void CISvrIOPacketHandler::OnReqServerState(int len)
{
	PACKET_IZ_REQ_SERVERSTATE packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZI_SERVERSTATE outpacket;
	SecureZeroMemory(&outpacket, sizeof(outpacket));
	outpacket.PacketType = HEADER_ZI_SERVERSTATE;
	outpacket.monitorNum = packet.monitorNum;
	outpacket.state.serverID = g_serverInfo.GetLocalServerID();
	outpacket.state.packetNumber = packet.packetNumber;
	outpacket.state.userCounter = CCharacterMgr::GetObj()->GetCurValidPlayChar();
	outpacket.state.loopcountPerSec = g_loopCountPerSec;
	C2InterServerClient::GetObj()->Send(sizeof(outpacket), (const char*)&outpacket);
}

// The inter server's process time check: send its time back with this zone's.
// OFFSET: 0x0067FFB1
// FUNCTION: fn_15993
void CISvrIOPacketHandler::OnChkProcessTime(int len)
{
	PACKET_IZ_CHK_PROCESSTIME packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	time_t now;
	PACKET_ZI_ACK_CHK_PROCESSTIME outpacket;
	const unsigned long current = (unsigned long)time(&now);
	outpacket.PacketType = HEADER_ZI_ACK_CHK_PROCESSTIME;
	outpacket.InterProcessTime = packet.InterProcessTime;
	outpacket.ZoneProcessTime = current;
	CCharacterMgr::GetObj()->SendToIServer(sizeof(outpacket), (const char*)&outpacket);
}

// OFFSET: 0x00682132
// FUNCTION: fn_16052
void CISvrIOPacketHandler::OnReqGroupInfoChangeV2(int len)
{
	PACKET_IZ_REQ_GROUPINFO_CHANGE_V2 packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_REQ_GROUPINFO_CHANGE_V2, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// OFFSET: 0x0067FF2D
// FUNCTION: fn_15991
void CISvrIOPacketHandler::OnChangeGroupMaster(int len)
{
	PACKET_IZ_CHANGE_GROUP_MASTER packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.receiverAID, CM_CHANGE_GROUP_MASTER, packet.OldMasterAID,
		packet.NewMasterAID, 0, MSGpar::CVar());
}

// OFFSET: 0x00680247
// FUNCTION: fn_16000
void CISvrIOPacketHandler::OnFriendsState(int len)
{
	PACKET_IZ_FRIENDS_STATE packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (pc == NULL)
		return;
	PACKET_ZC_FRIENDS_STATE outpacket;
	outpacket.PacketType = HEADER_ZC_FRIENDS_STATE;
	outpacket.AID = packet.FriendAID;
	outpacket.GID = packet.FriendGID;
	outpacket.State = packet.State;
	memcpy_s(outpacket.Name, sizeof(outpacket.Name), packet.Name, sizeof(packet.Name));
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x0068000A
// FUNCTION: fn_15994
void CISvrIOPacketHandler::OnDeleteFriends(int len)
{
	PACKET_IZ_DELETE_FRIENDS packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (ch == NULL)
		return;
	PACKET_ZC_DELETE_FRIENDS outpacket;
	outpacket.PacketType = HEADER_ZC_DELETE_FRIENDS;
	outpacket.AID = packet.FriendAID;
	outpacket.GID = packet.FriendGID;
	((CPC*)ch)->Send(sizeof(outpacket), (const char*)&outpacket);
}


// Counts the inter server's logon answers: one for an unknown user is an error.
// OFFSET: 0x0067FC27
// FUNCTION: fn_15984
void CISvrIOPacketHandler::OnAckLogon(int len)
{
	PACKET_IZ_ACK_LOGON packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0) == NULL)
		++g_ZoneInterLoginError;
	else
		--g_ZoneInterLoginValue;
}

// The inter server drops a user who logged on twice: ban notice, log line, then an error count that closes the link.
// OFFSET: 0x006800D0
// FUNCTION: fn_15997
void CISvrIOPacketHandler::OnDisconnectCharacter(int len)
{
	PACKET_IZ_DISCONNECT_CHARACTER packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (ch != NULL)
	{
	PACKET_SC_NOTIFY_BAN outpacket = { 0 };
	outpacket.PacketType = HEADER_SC_NOTIFY_BAN;
	outpacket.ErrorCode = 0;
	((CPC*)ch)->Send(sizeof(outpacket), (const char*)&outpacket);
	ch->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 2632, 4, timeGetTime());
	}
}

// The partner divorced on another zone: take the ring off and tell the user.
// OFFSET: 0x00680136
// FUNCTION: fn_15998
void CISvrIOPacketHandler::OnDivorce(int len)
{
	PACKET_IZ_DIVORCE packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CPC* pc = CCharacterMgr::GetObj()->FindCharacter(packet.name);
	if (pc == NULL)
		return;
	PARTNER_INFO& info = pc->m_marriageInfo;
	if (info.bMarried == 0)
		return;
	pc->DeleteMarriagering();
	pc->NotifyDivorce(info.partnerGID, info.partnerName);
}

// OFFSET: 0x0067FDC9
// FUNCTION: fn_15988
void CISvrIOPacketHandler::OnAddFriend(int len)
{
	PACKET_IZ_ADD_FRIENDS packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (ch == NULL)
		return;
	PACKET_ZC_ADD_FRIENDS_LIST outpacket;
	outpacket.PacketType = HEADER_ZC_ADD_FRIENDS_LIST;
	outpacket.Result = packet.Result;
	outpacket.AID = packet.FriendAID;
	outpacket.GID = packet.FriendGID;
	memcpy_s(outpacket.Name, sizeof(outpacket.Name), packet.Name, sizeof(packet.Name));
	((CPC*)ch)->Send(sizeof(outpacket), (const char*)&outpacket);
}


// A party recruitment notice from another zone: pass it to every user here.
// OFFSET: 0x006824E7
// FUNCTION: fn_16058
void CISvrIOPacketHandler::OnSeekParty(int len)
{
	PACKET_IZ_SEEK_PARTY packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZC_SEEK_PARTY outpacket;
	outpacket.PacketType = HEADER_ZC_SEEK_PARTY;
	memcpy_s(outpacket.Name, sizeof(outpacket.Name), packet.Name, sizeof(packet.Name));
	outpacket.Job = packet.Job;
	outpacket.Level = packet.Level;
	memcpy_s(outpacket.mapName, sizeof(outpacket.mapName), packet.mapName, sizeof(packet.mapName));
	outpacket.Option = packet.Option;
	CCharacterMgr::GetObj()->BroadCast(sizeof(outpacket), (char*)&outpacket);
}

// A party looking for members, from another zone: pass it to every user here.
// OFFSET: 0x00682564
// FUNCTION: fn_16059
void CISvrIOPacketHandler::OnSeekPartyMember(int len)
{
	PACKET_IZ_SEEK_PARTY_MEMBER packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZC_SEEK_PARTY_MEMBER outpacket;
	outpacket.PacketType = HEADER_ZC_SEEK_PARTY_MEMBER;
	memcpy_s(outpacket.Name, sizeof(outpacket.Name), packet.Name, sizeof(packet.Name));
	outpacket.Job = packet.Job;
	outpacket.Level = packet.Level;
	memcpy_s(outpacket.mapName, sizeof(outpacket.mapName), packet.mapName, sizeof(packet.mapName));
	outpacket.Option = packet.Option;
	CCharacterMgr::GetObj()->BroadCast(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x0068136B
// FUNCTION: fn_16032
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY(
	const PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY;
	outpacket.PriorityOrderNum = in_packet.PriorityOrderNum;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x0068112A
// FUNCTION: fn_16028
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_NOTIFY(const PACKET_IZ_MEMORIALDUNGEON_NOTIFY& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_NOTIFY outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_NOTIFY;
	outpacket.Type = in_packet.Type;
	outpacket.EnterLimitDate = in_packet.EnterLimitDate;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// The memorial dungeons opened or closed: keep the state, and tell the GM who asked (msg 0x55b open, 0x559 closed).
// OFFSET: 0x00681193
// FUNCTION: fn_16029
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_OPENSTATE(const PACKET_IZ_MEMORIALDUNGEON_OPENSTATE& in_packet)
{
	CMemorialDungeonMgr::GetObj()->SetOpenState(in_packet.bOpen == true ? CMemorialDungeonMgr::OPENSTATE_OPEN
		: CMemorialDungeonMgr::OPENSTATE_CLOSE);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.ToAID, 0);
	if (pc == NULL || in_packet.ToGID != pc->GetCharacterID())
		return;
	PACKET_ZC_MSG outpacket;
	outpacket.PacketType = HEADER_ZC_MSG;
	outpacket.msg = MSI_MEMORIAL_DUN_OPEN;
	if (in_packet.bOpen == false)
		outpacket.msg = MSI_MEMORIAL_DUN_CLOSE;
	pc->Send(sizeof(outpacket), (const char*)&outpacket);
}



// A party's member list: the list part is cut to the buffer (2048 bytes with the head).
// OFFSET: 0x0068030E
// FUNCTION: fn_16002
void CISvrIOPacketHandler::OnGroupList(int len)
{
	PACKET_IZ_GROUP_LIST packet;
	char buf[2048];
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (packet.PacketLength > (short)sizeof(buf))
		packet.PacketLength = sizeof(buf);
	m_recvQueue->GetData(packet.PacketLength - sizeof(packet), buf);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_GROUP_LIST, packet.PacketLength - sizeof(packet), (int)buf,
		(int)packet.groupName, MSGpar::CVar());
}

// OFFSET: 0x00680705
// FUNCTION: fn_16010
void CISvrIOPacketHandler::OnChatParty(const PACKET_IZ_CHAT_PARTY& in_packet)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_packet.receiverAID, CM_CHAT_PARTY, in_packet.senderAID,
		in_packet.PacketLength - sizeof(in_packet), (int)(reinterpret_cast<const char*>(&in_packet) + sizeof(in_packet)), MSGpar::CVar());
}

// The guild's creation result: tell the founder, and give the Emperium back when it failed.
// OFFSET: 0x006804DE
// FUNCTION: fn_16006
void CISvrIOPacketHandler::OnAckUserClanInfo(const PACKET_IZ_ACK_USER_CLANINFO& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc != NULL)
		CClanSystem::GetObj()->AckUserClanInfo(in_packet.ClanID, pc);
}

// 0x67fe4b
// OFFSET: 0x0067FE4B
// FUNCTION: fn_15989
void CISvrIOPacketHandler::OnAddFriendCount(int)
{
	PACKET_IZ_ADD_FRIENDS_COUNT packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (ch == NULL)
		return;
	PACKET_ZC_ADD_FRIENDS_LIST outpacket;
	outpacket.PacketType = HEADER_ZC_ADD_FRIENDS_LIST;
	outpacket.Result = packet.Result;
	outpacket.AID = packet.FriendAID;
	outpacket.GID = packet.FriendGID;
	memcpy_s(outpacket.Name, sizeof(outpacket.Name), packet.Name, sizeof(packet.Name));
	ch->Send(sizeof(outpacket), (const char*)&outpacket);
	UpdateAchievement(static_cast<CPC*>(ch), ACHEVENT_ADD_FRIEND, 1, packet.Count);  // 0x67fe4b
}

// 0x67fee6
// OFFSET: 0x0067FEE6
// FUNCTION: fn_15990
void CISvrIOPacketHandler::OnAddMemberToGroup3(int)
{
	PACKET_IZ_ADD_MEMBER_TO_GROUP3 packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.receiverAID, CM_ADD_MEMBER_TO_GROUP, sizeof(packet), (int)&packet, 0,
		MSGpar::CVar());
}

// 0x68030e
// 0x680a84: a group list of 0x36 bytes a member, sent on as message 0x2f, which CPC (0x505a8d) doesn't use
// OFFSET: 0x00680A84
// FUNCTION: fn_16018
void CISvrIOPacketHandler::OnGroupList3(const PACKET_IZ_GROUP_LIST3& in_packet)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_packet.AID, 0x2f,
		(in_packet.PacketLength - sizeof(PACKET_IZ_GROUP_LIST3)) / sizeof(PACKET_IZ_GROUP_LIST3::lcMember),
		(int)(&in_packet + 1), (int)in_packet.groupName, MSGpar::CVar());
}

// 0x681d06: a guild's new emblem version, for the guild manager
// OFFSET: 0x00681D06
// FUNCTION: fn_16043
void CISvrIOPacketHandler::OnGuildEmblemVersion(int in_Length)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		int GDID;
		int version;
		unsigned long AID;
	} packet = { 0 };
#pragma pack(pop)
	m_recvQueue->GetData(in_Length, (char*)&packet);
	g_ZGuildMgr.SendPacket(packet.GDID, packet.PacketType, in_Length, (char*)&packet);
}

// 0x6807d2: one clan's member counts
// OFFSET: 0x006807D2
// FUNCTION: fn_16012
void CISvrIOPacketHandler::OnClanConnectInfo(const PACKET_IZ_CLAN_CONNECTINFO& in_packet)
{
	CClanSystem::GetObj()->UpdateConnectInfo(in_packet.ClanID, in_packet.NumConnect, in_packet.NumTotal);
}

// 0x682a16
// OFFSET: 0x00682A16
// FUNCTION: fn_16065
static void lcSendAckReqAddFriends(unsigned long in_AID, unsigned long in_GID, unsigned long in_ReqAID,
	unsigned long in_ReqGID, short in_Answer)
{
	PACKET_ZI_ACK_REQ_ADD_FRIENDS2 packet;
	packet.PacketType = HEADER_ZI_ACK_REQ_ADD_FRIENDS;
	packet.Answer = in_Answer;
	packet.AID = in_AID;
	packet.GID = in_GID;
	packet.ReqAID = in_ReqAID;
	packet.ReqGID = in_ReqGID;
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
}

// 0x681e35
// OFFSET: 0x00681E35
// FUNCTION: fn_16046
void CISvrIOPacketHandler::OnReqAddFriends(const PACKET_IZ_REQ_ADD_FRIENDS& in_packet)
{
	CPC* pc = CCharacterMgr::GetObj()->FindPCByGID(in_packet.GID);
	if (pc == NULL)
	{
		lcSendAckReqAddFriends(0, 0, in_packet.ReqAID, in_packet.ReqGID, 7);
		return;
	}
	if ((int)pc->m_InstantVar((CInstantVar::enumVAR)0x84) > 0)
	{
		lcSendAckReqAddFriends(pc->GetAccountID(), pc->GetCharacterID(), in_packet.ReqAID, in_packet.ReqGID, 8);
		return;
	}
	pc->m_InstantVar((CInstantVar::enumVAR)0x84, 1);
	PACKET_ZC_REQ_ADD_FRIENDS_NAME outpacket = { 0 };
	outpacket.PacketType = HEADER_ZC_REQ_ADD_FRIENDS;
	outpacket.ReqAID = in_packet.ReqAID;
	outpacket.ReqGID = in_packet.ReqGID;
	memcpy_s(outpacket.ReqName, sizeof(outpacket.ReqName), in_packet.ReqName, sizeof(in_packet.ReqName));
	pc->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00682438
// FUNCTION: fn_16057
void CISvrIOPacketHandler::OnResultGuildMake(int len)
{
	PACKET_IZ_RESULT_MAKE_GUILD packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZC_RESULT_MAKE_GUILD outpacket;
	outpacket.PacketType = HEADER_ZC_RESULT_MAKE_GUILD;
	outpacket.result = packet.result;
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_SEND_PACKET, sizeof(outpacket), (int)&outpacket, 0,
		MSGpar::CVar());
	if (outpacket.result != 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_ADD_RESERVED_EMPELIUM_ITEM, 0, 0, 0, MSGpar::CVar());
	if (outpacket.result == 0)
	{
		CPC* pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0));
		if (pc != NULL)
		{
			CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(pc->GetGDID());
			if (guild != NULL)
				guild->NotifyPositionName(packet.AID);
		}
	}
}

// The answer to a guild invitation: to the invited user and to the one who asked, then the guild notice.
// OFFSET: 0x0067FD03
// FUNCTION: fn_15987
void CISvrIOPacketHandler::OnAckReqJoinGuild(int len)
{
	PACKET_IZ_ACK_REQ_JOIN_GUILD packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZC_ACK_REQ_JOIN_GUILD outpacket;
	outpacket.answer = packet.answer;
	outpacket.PacketType = HEADER_ZC_ACK_REQ_JOIN_GUILD;
	const unsigned long AID = packet.AID;
	if (AID != 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, AID, CM_SEND_PACKET, sizeof(outpacket), (int)&outpacket, 0,
			MSGpar::CVar());
	if (packet.ReqAID != 0)
		CCharacterMgr::GetObj()->SendMsg(NULL, packet.ReqAID, CM_SEND_PACKET, sizeof(outpacket), (int)&outpacket, 0,
			MSGpar::CVar());
	CZGuildInfo* guild = (CZGuildInfo*)g_ZGuildMgr.SearchGuild(packet.GDID);
	if (guild != NULL)
	{
		guild->SendGuildNotice(packet.AID);
		guild->NotifyPositionName(AID);
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(AID, 0);
		if (ch != NULL)
			guild->NotifyEmblem(ch, packet.GDID, guild->GetEmblemVersion());
	}
}

// A guild invitation: pass it to the invited user and note the invitation in the guild manager.
// OFFSET: 0x00682317
// FUNCTION: fn_16055
void CISvrIOPacketHandler::OnReqJoinGuild(int len)
{
	PACKET_IZ_REQ_JOIN_GUILD packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	PACKET_ZC_REQ_JOIN_GUILD outpacket;
	outpacket.GDID = packet.GDID;
	memcpy_s(outpacket.guildName, sizeof(outpacket.guildName), packet.guildName, sizeof(packet.guildName));
	outpacket.PacketType = HEADER_ZC_REQ_JOIN_GUILD;
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (ch == NULL)
		return;
	int GID = 0;
	ch->GetParameterValue(VAR_CHARACTERID, GID);
	CCharacterMgr::GetObj()->SendMsg(NULL, packet.AID, CM_SEND_PACKET, sizeof(outpacket), (int)&outpacket, 0,
		MSGpar::CVar());
	g_ZGuildMgr.JoinInsertGID(packet.GDID, GID);
}

// A user's guild changed: set the GDID and send the guild's details (an unknown guild is only logged).
// OFFSET: 0x006827DC
// FUNCTION: fn_16061
void CISvrIOPacketHandler::OnUpdateCharGDID(int len)
{
	PACKET_IZ_UPDATE_CHARGDID packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	if (g_ZGuildMgr.SearchGuild(packet.GDID) == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 2579,
			"CISvrIOPacketHandler :: OnUpdateCharGDID GDID == NULL");
		return;
	}
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (pc == NULL)
		return;
	pc->UpdateParameterValue(VAR_GDID, packet.GDID);
	PACKET_ZC_UPDATE_GDID outpacket;
	outpacket.PacketType = HEADER_ZC_UPDATE_GDID;
	outpacket.GDID = packet.GDID;
	outpacket.emblemVersion = packet.emblemVer;
	outpacket.right = packet.right;
	outpacket.isMaster = packet.isMaster;
	outpacket.InterSID = packet.InterSID;
	memcpy_s(outpacket.GName, sizeof(outpacket.GName), packet.GuildName, sizeof(packet.GuildName));
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

extern CItemLog g_itemLog;
  // ItemLog.cpp

// OFFSET: 0x0068019D
// FUNCTION: fn_15999
void CISvrIOPacketHandler::OnFriendsList(int len)
{
	PACKET_IZ_FRIENDS_LIST packet;
	char buf[4096];
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	int size = packet.PacketLength - sizeof(packet);
	m_recvQueue->GetData(size, buf);
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet.AID, 0);
	if (pc == NULL)
		return;
	PACKET_ZC_FRIENDS_LIST outpacket;
	outpacket.PacketType = HEADER_ZC_FRIENDS_LIST;
	outpacket.PacketLength = packet.PacketLength - 4;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
	pc->ForceSend(size, buf);
}


// OFFSET: 0x006825E1
// FUNCTION: fn_16060
void CISvrIOPacketHandler::OnSpecialMove(int len)
{
	PACKET_IZ_MOVE packet;
	m_recvQueue->GetData(sizeof(packet), (char*)&packet);
	int type = packet.MoveType;
	if (type == 2 || type == 3 || type == 4 || type == 5)
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.DestID, 0);
		if (ch == NULL)
			return;
		if (type == 4 && ch->GetState() == CHARACTER_STATE_DEAD)
			return;
		if ((type == 5 || type == 4) && ((CPC*)ch)->m_characterInfo.bCallConfig == true)
		{
			CCharacter* caller = CCharacterMgr::GetObj()->FindCharacter(packet.SrcID, 0);
			if (caller != NULL)
			{
				SendZCMsgText((CPC*)caller, 0xb92, 0xff, ((CPC*)ch)->m_characterInfo.characterName);
				return;
			}
			PACKET_ZI_CALL_REFUSED refuse = { 0 };
			refuse.PacketType = 0x2efc;
			refuse.AID = packet.SrcID;
			memcpy_s(refuse.Name, sizeof(refuse.Name), ((CPC*)ch)->m_characterInfo.characterName, 24);
			CCharacterMgr::GetObj()->SendToIServer(sizeof(refuse), (const char*)&refuse);
			return;
		}
		if (CMapInfoMgr::GetObj()->GetMapType(std::string(packet.MapName)) == 25 && !((CPC*)ch)->IsLowLevelSiegeJob())
			return;
		MAPMOVE_MSG msg;
		memcpy_s(msg.mapName, sizeof(msg.mapName), packet.MapName, sizeof(packet.MapName));
		msg.xPos = (short)packet.DestX;
		msg.yPos = (short)packet.DestY;
		msg.type = 0;
		CCharacterMgr::GetObj()->SendMsg(ch, ch, CM_MAPMOVE, (int)&msg, 3, 0, MSGpar::CVar());
	}
	else
	{
		CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(packet.DestID, 0);
		if (ch == NULL)
			return;
		PACKET_ZI_MOVE outpacket;
		outpacket.MoveType = 3;
		outpacket.PacketType = HEADER_ZI_MOVE;
		outpacket.SrcID = ch->GetAccountID();
		ch->GetParameterValue(VAR_CURXPOS, outpacket.DestX);
		ch->GetParameterValue(VAR_CURYPOS, outpacket.DestY);
		memcpy_s(outpacket.DestName, sizeof(outpacket.DestName), packet.CharName, sizeof(packet.CharName));
		CCharacterMgr::GetObj()->SendToIServer(sizeof(outpacket), (const char*)&outpacket);
	}
}

// OFFSET: 0x00680E4F
// FUNCTION: fn_16026
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_MSG2(const int in_Length)
{
	char buffer[1024] = {0};
	if (m_recvQueue->GetData(in_Length, buffer) == -1)
		return;
	PACKET_IZ_MEMORIALDUNGEON_MSG2* packet = (PACKET_IZ_MEMORIALDUNGEON_MSG2*)buffer;
	char* text = buffer + sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2);
	const int textLen = packet->PacketLength - (sizeof(PACKET_IZ_MEMORIALDUNGEON_MSG2) - 1);
	text[textLen] = '\0';
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet->AID, 0);
	if (pc == NULL || packet->GID != pc->GetCharacterID())
		return;
	if (packet->Notify == PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_CLOSE)
	{
		PACKET_ZC_MSG outpacket;
		outpacket.PacketType = HEADER_ZC_MSG;
		outpacket.msg = MSI_MEMORIAL_DUN_CLOSE;
		pc->Send(sizeof(outpacket), (const char*)&outpacket);
		return;
	}
	char outbuffer[1024] = {0};
	PACKET_ZC_FORMATSTRING_MSG* outpacket = (PACKET_ZC_FORMATSTRING_MSG*)outbuffer;
	outpacket->PacketType = HEADER_ZC_FORMATSTRING_MSG;
	memcpy_s(outbuffer + sizeof(PACKET_ZC_FORMATSTRING_MSG), textLen, text, textLen);
	outpacket->PacketLength = sizeof(PACKET_ZC_FORMATSTRING_MSG) + textLen;
	switch (packet->Notify)
	{
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_RIGHT: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_RIGHT; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_EXIST: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_EXIST; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_FAIL: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_CANCEL_FAIL; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG2::MEMORIALDUNGEON_CREATE_FAIL: outpacket->msg = MSI_MDUNGEON_CREATE_FAIL; break;
	case 8: outpacket->msg = 0xbbd; break;  // name unknown; the limit of players, by __LIMIT_NUMBER_WHEN_ENTERY_MEMORIAL_DUNGEON
	default: return;
	}
	pc->Send(outpacket->PacketLength, outbuffer);
}

// OFFSET: 0x006813B9
// FUNCTION: fn_16033
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_SYNC2(const int in_Length)
{
	char buffer[1024] = {0};
	if (m_recvQueue->GetData(in_Length, buffer) == -1)
		return;
	PACKET_IZ_MEMORIALDUNGEON_SYNC2* packet = (PACKET_IZ_MEMORIALDUNGEON_SYNC2*)buffer;
	(&buffer[0])[packet->PacketLength] = '\0';
	switch (packet->Event)
	{
	case PACKET_IZ_MEMORIALDUNGEON_SYNC2::EVENT_CREATE:
		CMemorialDungeonMgr::GetObj()->Add(packet->ExistZSID, buffer + sizeof(PACKET_IZ_MEMORIALDUNGEON_SYNC2),
			packet->hPartyID, packet->partyName, packet->hMemorialDungeonID, packet->Factor);
		break;
	case PACKET_IZ_MEMORIALDUNGEON_SYNC2::EVENT_DESTROY:
		// The base build removes by the party handle, not by hMemorialDungeonID.
		CMemorialDungeonMgr::GetObj()->Remove(packet->hPartyID);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 3836, "unknown event found");
		break;
	}
}

// OFFSET: 0x006811F8
// FUNCTION: fn_16030
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(const int in_Length)
{
	char buffer[1024] = {0};
	if (m_recvQueue->GetData(in_Length, buffer) == -1)
		return;
	PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2* packet = (PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2*)buffer;
	char* text = buffer + sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2);
	unsigned int textLen = packet->PacketLength - sizeof(PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2);
	text[textLen] = '\0';
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet->AID, 0);
	if (pc == NULL || packet->GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_SUBSCRIPTION_INFO outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_SUBSCRIPTION_INFO;
	memcpy_s(outpacket.MemorialDungeonName, sizeof(outpacket.MemorialDungeonName), text,
		textLen < sizeof(outpacket.MemorialDungeonName) ? textLen : sizeof(outpacket.MemorialDungeonName));
	outpacket.PriorityOrderNum = packet->PriorityOrderNum;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00680CCE
// FUNCTION: fn_16024
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_INFO2(const int in_Length)
{
	char buffer[1024] = {0};
	if (m_recvQueue->GetData(in_Length, buffer) == -1)
		return;
	PACKET_IZ_MEMORIALDUNGEON_INFO2* packet = (PACKET_IZ_MEMORIALDUNGEON_INFO2*)buffer;
	char* text = buffer + sizeof(PACKET_IZ_MEMORIALDUNGEON_INFO2);
	int textLen = packet->PacketLength - sizeof(PACKET_IZ_MEMORIALDUNGEON_INFO2);
	text[textLen] = '\0';
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(packet->AID, 0);
	if (pc == NULL || packet->GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_INFO outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_INFO;
	memcpy_s(outpacket.MemorialDungeonName, sizeof(outpacket.MemorialDungeonName), text,
		textLen < (int)sizeof(outpacket.MemorialDungeonName) ? textLen : sizeof(outpacket.MemorialDungeonName));
	outpacket.DestroyDate = packet->DestroyDate;
	outpacket.EnterTimeOutDate = packet->EnterTimeOutDate;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x006812E5
// FUNCTION: fn_16031
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO(const PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_SUBSCRIPTION_INFO outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_SUBSCRIPTION_INFO;
	memcpy_s(outpacket.MemorialDungeonName, sizeof(outpacket.MemorialDungeonName), in_packet.MemorialDungeonName,
		sizeof(in_packet.MemorialDungeonName));
	outpacket.PriorityOrderNum = in_packet.PriorityOrderNum;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00680DC5
// FUNCTION: fn_16025
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_INFO(const PACKET_IZ_MEMORIALDUNGEON_INFO& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	PACKET_ZC_MEMORIALDUNGEON_INFO outpacket = {0};
	outpacket.PacketType = HEADER_ZC_MEMORIALDUNGEON_INFO;
	memcpy_s(outpacket.MemorialDungeonName, sizeof(outpacket.MemorialDungeonName), in_packet.MemorialDungeonName,
		sizeof(in_packet.MemorialDungeonName));
	outpacket.DestroyDate = in_packet.DestroyDate;
	outpacket.EnterTimeOutDate = in_packet.EnterTimeOutDate;
	pc->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00680FD7
// FUNCTION: fn_16027
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_MSG(const PACKET_IZ_MEMORIALDUNGEON_MSG& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0);
	if (pc == NULL || in_packet.GID != pc->GetCharacterID())
		return;
	if (in_packet.Notify == PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_CLOSE)
	{
		PACKET_ZC_MSG outpacket;
		outpacket.PacketType = HEADER_ZC_MSG;
		outpacket.msg = MSI_MEMORIAL_DUN_CLOSE;
		pc->Send(sizeof(outpacket), (const char*)&outpacket);
		return;
	}
	char name[61] = {0};
	memcpy_s(name, sizeof(name), in_packet.MemorialDungeonName, sizeof(in_packet.MemorialDungeonName) - 1);
	const int nameLen = strlen(name) + 1;
	char buffer[1024] = "";
	PACKET_ZC_FORMATSTRING_MSG* outpacket = (PACKET_ZC_FORMATSTRING_MSG*)buffer;
	outpacket->PacketType = HEADER_ZC_FORMATSTRING_MSG;
	memcpy_s(buffer + sizeof(PACKET_ZC_FORMATSTRING_MSG), sizeof(buffer) - sizeof(PACKET_ZC_FORMATSTRING_MSG), name, nameLen);
	outpacket->PacketLength = sizeof(PACKET_ZC_FORMATSTRING_MSG) + nameLen;
	switch (in_packet.Notify)
	{
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_UNKNOWN; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_DUPLICATE; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_RIGHT: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_RIGHT; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_ERROR_EXIST: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_ERROR_EXIST; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_FAIL: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_CANCEL_FAIL; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS: outpacket->msg = MSI_MDUNGEON_SUBSCRIPTION_CANCEL_SUCCESS; break;
	case PACKET_IZ_MEMORIALDUNGEON_MSG::MEMORIALDUNGEON_CREATE_FAIL: outpacket->msg = MSI_MDUNGEON_CREATE_FAIL; break;
	default: return;
	}
	pc->Send(outpacket->PacketLength, buffer);
}

// OFFSET: 0x00681D56
// FUNCTION: fn_16044
void CISvrIOPacketHandler::OnIZ_PARTY_JOIN_REQ(const PACKET_IZ_PARTY_JOIN_REQ& in_packet)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_packet.targetAID, 0);
	if (pc == NULL)
	{
		Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(in_packet.targetAID, in_packet.GRID, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_OFFLINE);
		return;
	}
	if ((pc->m_characterInfo.Party & 1) != 0)
	{
		Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(in_packet.targetAID, in_packet.GRID, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_JOIN_REFUSED);
		return;
	}
	if (pc->IsItPossible(MAPPROPERTY_NO_PARTY_FORMATION) == 1)
	{
		Send_PACKET_ZI_PARTY_JOIN_REQ_ACK(in_packet.targetAID, in_packet.GRID, PACKET_ZC_PARTY_JOIN_REQ_ACK::ANSWER_BUSY);
		return;
	}
	PACKET_ZC_PARTY_JOIN_REQ outpacket = {0};
	outpacket.PacketType = HEADER_ZC_PARTY_JOIN_REQ;
	outpacket.GRID = in_packet.GRID;
	memcpy_s(outpacket.groupName, sizeof(outpacket.groupName), in_packet.groupName, sizeof(in_packet.groupName));
	pc->Send(sizeof(outpacket), (const char*)&outpacket);
}

// OFFSET: 0x00681547
// FUNCTION: fn_16035
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_VISA(const PACKET_IZ_MEMORIALDUNGEON_VISA& in_packet)
{
	MAPMOVE_MSG msg = {0};
	memcpy_s(msg.mapName, sizeof(msg.mapName), in_packet.mapName, sizeof(in_packet.mapName));
	msg.xPos = (short)in_packet.x;
	msg.yPos = (short)in_packet.y;
	msg.type = in_packet.AID;
	CCharacterMgr::GetObj()->SendMsg(NULL, in_packet.AID, CM_MAPMOVE, (int)&msg, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x006803EE
// FUNCTION: fn_16004
void CISvrIOPacketHandler::OnINSTANTMAP_CREATE_REQ(const PACKET_IZ_INSTANTMAP_CREATE_REQ& in_packet)
{
	char mapName[16] = { 0 };
	memcpy_s(mapName, sizeof(mapName), in_packet.mapName, sizeof(in_packet.mapName));
	mapName[sizeof(mapName) - 1] = '\0';
	if (!CInstantMapMgr::GetObj()->RequestCreate(in_packet.hRequestN2Obj, in_packet.mapID, mapName, in_packet.mapType,
		in_packet.PartyID))
		InstantMap::SendPacket_ZI_INSTANTMAP_CREATE_RES(in_packet.hRequestN2Obj, std::string(in_packet.mapName),
			in_packet.mapID, false);
}

// OFFSET: 0x00680483
// FUNCTION: fn_16005
void CISvrIOPacketHandler::OnINSTNATMAP_DESTROY(const PACKET_IZ_INSTNATMAP_DESTROY& in_packet)
{
	char mapName[16] = {0};
	memcpy_s(mapName, sizeof(mapName), in_packet.mapName, sizeof(in_packet.mapName));
	mapName[sizeof(mapName) - 1] = '\0';
	CInstantMapMgr::GetObj()->RequestDestory(in_packet.mapID, mapName);
}

// OFFSET: 0x006814AF
// FUNCTION: fn_16034
void CISvrIOPacketHandler::OnIZ_MEMORIALDUNGEON_SYNC(const PACKET_IZ_MEMORIALDUNGEON_SYNC& in_packet)
{
	switch (in_packet.Event)
	{
	case PACKET_IZ_MEMORIALDUNGEON_SYNC::EVENT_CREATE:
		CMemorialDungeonMgr::GetObj()->Add(in_packet.ExistZSID, in_packet.MemorialDungeonName, in_packet.hPartyID, in_packet.partyName, in_packet.hMemorialDungeonID, in_packet.Factor);
		break;
	case PACKET_IZ_MEMORIALDUNGEON_SYNC::EVENT_DESTROY:
		CMemorialDungeonMgr::GetObj()->Remove(in_packet.hPartyID);
		break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\isvriopackethandler.cpp", 837, "unknown event found");
		break;
	}
}


// A GM's broadcast from the inter server: to every player as ZC_BROADCAST.
// OFFSET: 0x00680628
// FUNCTION: fn_16008
void CISvrIOPacketHandler::OnIZ_BROADCAST(const PACKET_IZ_BROADCAST* in_pPacket)
{
	const int msgLen = in_pPacket->PacketLen - sizeof(PACKET_IZ_BROADCAST);
	const char* msg = (const char*)(in_pPacket + 1);
	const int Length = sizeof(PACKET_ZC_BROADCAST) + msgLen;
	PACKET_ZC_BROADCAST* outpacket = (PACKET_ZC_BROADCAST*)_malloca(Length);
	if (outpacket != NULL)
	{
		outpacket->PacketLength = (unsigned short)Length;
		outpacket->PacketType = HEADER_ZC_BROADCAST;
		memcpy_s(outpacket + 1, Length - sizeof(PACKET_ZC_BROADCAST), msg, msgLen);
		CCharacterMgr::GetObj()->BroadCast(outpacket->PacketLength, (char*)outpacket);
		_freea(outpacket);
	}
}

namespace
{
// sends every player the new world factors
class lcBroadCastEDD : public CBroadCastFunc
{
public:
	virtual void operator()(CPC* in_cpPC) { PERSONAL_INFO::SendPacket_PACKET_ZC_PERSONAL_INFOMATION(in_cpPC); }
	// OFFSET: 0x0067E6E1
	// FUNCTION: fn_15977
	virtual ~lcBroadCastEDD() {}
};
}


// A GM changed the world's exp, death and drop factors.
// OFFSET: 0x00681F17
// FUNCTION: fn_16047
void CISvrIOPacketHandler::OnIZ_REQ_EDIT_EXP(const PACKET_IZ_REQ_EDIT_EXP& in_packet)
{
	CGVar::GetObj()->SetWorldFactor(in_packet.Exp, in_packet.Death, in_packet.Drop);
	NOutputTextMgr::GetObj()->InsertFmt("[WorldFactor] Exp:%.3f Death:%.3f Drop:%.3f", CGVar::GetObj()->GetWorldExp() / 1000.0,
		CGVar::GetObj()->GetWorldDeath() / 1000.0, CGVar::GetObj()->GetWorldDrop() / 1000.0);
	lcBroadCastEDD func;
	CCharacterMgr::GetObj()->BroadCast(func);
}

