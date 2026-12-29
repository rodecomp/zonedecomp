// CISvrIOPacketHandler (ISvrIOPacketHandler.cpp, base build PDB): the packet handler of the zone's connection to the
//.
#pragma once
#include <vector>
#include "../NetLib/PacketHandler.h"

struct PACKET_XX_CONNECT;
struct PACKET_XX_DISCONNECT;
struct PACKET_IZ_AUTH_ACK;
struct PACKET_IZ_BROADCAST;
struct PACKET_IZ_REQ_JOIN_GUILD2;
struct PACKET_IZ_INSTANTMAP_CREATE_REQ;
struct PACKET_IZ_INSTANTMAP_PLAYER_ENTER;
struct PACKET_IZ_INSTNATMAP_DESTROY;
struct PACKET_IZ_MEMORIALDUNGEON_MSG;
struct PACKET_IZ_PARTY_JOIN_REQ;
struct PACKET_IZ_PARTY_JOIN_REQ_ACK;
struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO;
struct PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY;
struct PACKET_IZ_MEMORIALDUNGEON_INFO;
struct PACKET_IZ_MEMORIALDUNGEON_NOTIFY;
struct PACKET_IZ_MEMORIALDUNGEON_SYNC;
struct PACKET_IZ_MEMORIALDUNGEON_VISA;
struct PACKET_IZ_MEMORIALDUNGEON_COMMAND;
struct PACKET_IZ_MEMORIALDUNGEON_OPENSTATE;
struct PACKET_IZ_REQ_EDIT_EXP;
struct PACKET_IZ_LEAVE_GROUP;
struct PACKET_IZ_GPK_DYNCODE_RELOAD;
struct PACKET_IZ_IRMAIL_NOTIFY;
struct PACKET_IZ_INFO_ENTRY_QUEUE_APPLY;
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY;
struct PACKET_IZ_RESULT_ENTRY_QUEUE_APPLY;
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_CANCEL;
struct PACKET_IZ_RESULT_ENTRY_QUEUE_CANCEL;
struct PACKET_IZ_ENTRY_QUEUE_ADMISSION;
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT;
struct PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT;
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE;
struct PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE;
struct PACKET_IZ_LOBBY_ADMISSION;
struct PACKET_IZ_LOBBY_ADMISSION_V2;
struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT;
struct PACKET_IZ_RESULT_LOBBY_ADMISSION_ACCEPT;
struct PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE;
struct PACKET_IZ_RESULT_LOBBY_ADMISSION_REFUSE;
struct PACKET_IZ_ENTRY_QUEUE_LOGOUT;
struct PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM;
struct PACKET_IZ_LOBBY_MOVE_ROOM;
struct PACKET_IZ_ENTRY_QUEUE_RANKING;
struct PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING;
struct PACKET_IZ_NOTIFY_MAKERRANK;
struct PACKET_IZ_SET_EFFECT_HIGH_RANKER;
struct PACKET_IZ_RESET_EFFECT_HIGH_RANKER;
struct PACKET_IZ_GROUP_LIST3;
struct PACKET_IZ_REQ_ADD_FRIENDS;
struct PACKET_IZ_CHAT_PARTY;
struct PACKET_IZ_ACK_USER_CLANINFO;
template <int SIZE>
struct PACKET_IZ_IGNORED  // the zone reads these and does nothing with them
{
	char data[SIZE];
};
struct PACKET_IZ_CLAN_CONNECTINFO;

// ZI_INSTANTMAP_ALLOW (0x29c7, 7 bytes): tells the inter server whether this zone allows instant maps.
struct PACKET_ZI_INSTANTMAP_ALLOW
{
	enum enumWhy
	{
		WHY_NONE = 0,
		WHY_AGITWAR_START = 1,  // names from the base build's PDB, values from their order
		WHY_AGITWAR_END = 2,
	};
};

namespace InstantMap
{
	void Send_PACKET_ZI_INSTANTMAP_ALLOW(bool in_bAllow, PACKET_ZI_INSTANTMAP_ALLOW::enumWhy in_why);
}

class CISvrIOPacketHandler : public CPacketHandler
{
public:
	CISvrIOPacketHandler();
	virtual ~CISvrIOPacketHandler();
	virtual void SetLastError(DWORD error);
private:
	virtual int DispatchPacket(short in_Header, int in_Length);
	void OnWhisper(int len);
	void OnWhisper_2(int len);
	void OnWhisperAck(int len);
	void OnUserCount(int len);
	void OnIZ_BROADCAST(const PACKET_IZ_BROADCAST* in_pPacket);
	void OnSpecialMove(int len);
	void OnAddMemberToGroup(int len);
	void OnDeleteMemberFromGroup(int len);
	void OnAckMakeGroup(int len);
	void OnGroupList(int len);
	void OnAckReqJoinGroup(int len);
	void OnReqJoinGroup(int len);
	void OnGRIDUpdate(int len);
	void OnChatParty(const PACKET_IZ_CHAT_PARTY& in_packet);
	void OnDisconnectAll(int len);
	void OnReqServerState(int len);
	void OnResultGuildMake(int len);
	void OnReqJoinGuild(int len);
	void OnReqJoinGuild2(const PACKET_IZ_REQ_JOIN_GUILD2& in_packet);
	void OnClanConnectInfoAll(int in_Length);
	void OnClanChat(int in_Length);
	template <int SIZE> void OnIgnoredPacket(const PACKET_IZ_IGNORED<SIZE>&) {}
	void On2f39(const PACKET_IZ_IGNORED<0xb>&);  // 0x42aa08: does nothing
	void OnAckUserClanInfo(const PACKET_IZ_ACK_USER_CLANINFO& in_packet);  // 0x6804de
	void OnAddFriendCount(int);  // 0x67fe4b
	void OnAddMemberToGroup3(int in_Length);  // 0x67fee6
	void OnGroupList3(const PACKET_IZ_GROUP_LIST3& in_packet);  // 0x680a84, name ours
	void OnGuildEmblemVersion(int in_Length);  // 0x681d06, name ours
	void OnClanConnectInfo(const PACKET_IZ_CLAN_CONNECTINFO& in_packet);  // 0x6807d2, name ours
	void OnReqAddFriends(const PACKET_IZ_REQ_ADD_FRIENDS& in_packet);  // 0x681e35
	void OnAckReqJoinGuild(int len);
	void OnUpdateCharGDID(int len);
	void OnGuildInfo(int len);
	void OnAckGuildZeny(int len);
	void OnDisconnectCharacter(int len);
	void OnChangeOwnerAgit(int len);
	void OnDivorce(int len);
	void OnFriendsList(int len);
	void OnFriendsState(int len);
	void OnAddFriend(int len);
	void OnDeleteFriends(int len);
	void OnMailReqGetList(int len);
	void OnMailReqOpen(int len);
	void OnMailReqGetItem(int len);
	void OnMailReqSend(int len);
	void OnMailReceive(int len);
	void OnMailAckMailDelete(int len);
	void OnMailAckMailReturn(int len);
	void OnAckLogon(int len);
	void OnChkProcessTime(int len);
	void OnReqGroupInfoChangeV2(int len);
	void OnChangeGroupMaster(int len);
	void OnSeekParty(int len);
	void OnSeekPartyMember(int len);
	void OnIZ_MEMORIALDUNGEON_SYNC2(const int in_Length);
	void OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO2(const int in_Length);
	void OnIZ_MEMORIALDUNGEON_INFO2(const int in_Length);
	void OnIZ_MEMORIALDUNGEON_MSG2(const int in_Length);
	void OnINSTANTMAP_CREATE_REQ(const PACKET_IZ_INSTANTMAP_CREATE_REQ& in_packet);
	void OnINSTANTMAP_PLAYER_ENTER(const PACKET_IZ_INSTANTMAP_PLAYER_ENTER& in_packet);
	void OnINSTNATMAP_DESTROY(const PACKET_IZ_INSTNATMAP_DESTROY& in_packet);
	void OnXX_CONNECT(const PACKET_XX_CONNECT& in_Packet);
	void OnXX_DISCONNECT(const PACKET_XX_DISCONNECT& in_Packet);
	void OnIZ_MEMORIALDUNGEON_MSG(const PACKET_IZ_MEMORIALDUNGEON_MSG& in_packet);
	void OnIZ_PARTY_JOIN_REQ(const PACKET_IZ_PARTY_JOIN_REQ& in_packet);
	void OnIZ_PARTY_JOIN_REQ_ACK(const PACKET_IZ_PARTY_JOIN_REQ_ACK& in_packet);
	void OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO(const PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_INFO& in_packet);
	void OnIZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY(const PACKET_IZ_MEMORIALDUNGEON_SUBSCRIPTION_NOTIFY& in_packet);
	void OnIZ_MEMORIALDUNGEON_INFO(const PACKET_IZ_MEMORIALDUNGEON_INFO& in_packet);
	void OnIZ_MEMORIALDUNGEON_NOTIFY(const PACKET_IZ_MEMORIALDUNGEON_NOTIFY& in_packet);
	void OnIZ_MEMORIALDUNGEON_SYNC(const PACKET_IZ_MEMORIALDUNGEON_SYNC& in_packet);
	void OnIZ_MEMORIALDUNGEON_VISA(const PACKET_IZ_MEMORIALDUNGEON_VISA& in_packet);
	void OnIZ_MEMORIALDUNGEON_COMMAND(const PACKET_IZ_MEMORIALDUNGEON_COMMAND& in_Packet);
	void OnIZ_MEMORIALDUNGEON_OPENSTATE(const PACKET_IZ_MEMORIALDUNGEON_OPENSTATE& in_packet);
	void OnIZ_BROADCASTING_SPECIAL_ITEM_OBTAIN(const std::vector<unsigned char>& in_Packet);
	void OnIZ_REQ_EDIT_EXP(const PACKET_IZ_REQ_EDIT_EXP& in_packet);
	void OnIZ_LEAVE_GROUP(const PACKET_IZ_LEAVE_GROUP& in_packet);
	void OnIZ_GPK_DYNCODE_RELOAD(const PACKET_IZ_GPK_DYNCODE_RELOAD& in_packet);
	void OnIZ_IRMAIL_NOTIFY(const PACKET_IZ_IRMAIL_NOTIFY& in_packet);
	void OnIZ_AUTH_ACK(const PACKET_IZ_AUTH_ACK& in_Packet);
	void OnIZ_INFO_ENTRY_QUEUE_APPLY(const PACKET_IZ_INFO_ENTRY_QUEUE_APPLY& in_packet);
	void OnIZ_NOTIFY_ENTRY_QUEUE_APPLY(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_APPLY& in_packet);
	void OnIZ_RESULT_ENTRY_QUEUE_APPLY(const PACKET_IZ_RESULT_ENTRY_QUEUE_APPLY& in_packet);
	void OnIZ_NOTIFY_ENTRY_QUEUE_CANCEL(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_CANCEL& in_packet);
	void OnIZ_RESULT_ENTRY_QUEUE_CANCEL(const PACKET_IZ_RESULT_ENTRY_QUEUE_CANCEL& in_packet);
	void OnIZ_ENTRY_QUEUE_ADMISSION(const PACKET_IZ_ENTRY_QUEUE_ADMISSION& in_packet);
	void OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_ACCEPT& in_packet);
	void OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT(const PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_ACCEPT& in_packet);
	void OnIZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_ADMISSION_REFUSE& in_packet);
	void OnIZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE(const PACKET_IZ_RESULT_ENTRY_QUEUE_ADMISSION_REFUSE& in_packet);
	void OnIZ_LOBBY_ADMISSION(const PACKET_IZ_LOBBY_ADMISSION& in_packet);
	void OnIZ_LOBBY_ADMISSION_V2(const PACKET_IZ_LOBBY_ADMISSION_V2& in_packet);
	void OnIZ_NOTIFY_LOBBY_ADMISSION_ACCEPT(const PACKET_IZ_NOTIFY_LOBBY_ADMISSION_ACCEPT& in_packet);
	void OnIZ_RESULT_LOBBY_ADMISSION_ACCEPT(const PACKET_IZ_RESULT_LOBBY_ADMISSION_ACCEPT& in_packet);
	void OnIZ_NOTIFY_LOBBY_ADMISSION_REFUSE(const PACKET_IZ_NOTIFY_LOBBY_ADMISSION_REFUSE& in_packet);
	void OnIZ_RESULT_LOBBY_ADMISSION_REFUSE(const PACKET_IZ_RESULT_LOBBY_ADMISSION_REFUSE& in_packet);
	void OnIZ_ENTRY_QUEUE_LOGOUT(const PACKET_IZ_ENTRY_QUEUE_LOGOUT& in_packet);
	void OnIZ_ENTRY_QUEUE_MOVE_ROOM(const PACKET_IZ_ENTRY_QUEUE_MOVE_ROOM& in_packet);
	void OnIZ_LOBBY_MOVE_ROOM(const PACKET_IZ_LOBBY_MOVE_ROOM& in_packet);
	void OnIZ_ENTRY_QUEUE_RANKING(const PACKET_IZ_ENTRY_QUEUE_RANKING& in_packet);
	void OnIZ_NOTIFY_ENTRY_QUEUE_RANKING(const PACKET_IZ_NOTIFY_ENTRY_QUEUE_RANKING& in_packet);
	void OnIZ_NOTIFY_MAKERRANK(const PACKET_IZ_NOTIFY_MAKERRANK& in_packet);
	void OnIZ_SET_EFFECT_HIGH_RANKER(const PACKET_IZ_SET_EFFECT_HIGH_RANKER& in_packet);
	void OnIZ_RESET_EFFECT_HIGH_RANKER(const PACKET_IZ_RESET_EFFECT_HIGH_RANKER& in_packet);
	friend class C2InterServerClientPacketHandler;  // calls its base's for the packets it doesn't know

	DWORD m_lastError;  // +0x10; ASB7 +0x8
	char m_PacketBuffer[15360];  // +0x14: the guild packets passed on to CZGuildMgr
};
