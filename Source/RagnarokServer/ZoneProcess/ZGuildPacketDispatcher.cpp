// CZGuildInfoPacketDispatcher: hands the inter server's guild packets to the CZGuildInfo that holds it
// (ZGuildPacketDispatcher.cpp). Written from the older ZoneProcess decompilation and fixed against the base build's
// cut: no Trace calls, SendMsg through the character manager's instance, the emblem packet is CZGuildMgr's.
#include "AegisChanges.h"
#include "stdafx.h"
#include "ZGuildPacketDispatcher.h"
#include "ZGuildInfo.h"
#include "ZGuildMgr.h"
#include "CharacterMgr.h"
#include "SkillTypeInfoMgr.h"
#include "SkillID.h"
#include "ZoneEnums.h"
#include "../../common/packet.h"
#include <string.h>

#include "MapResMgr.h"

#pragma pack(push, 1)
struct PACKET_ACK_BAN_GUILD {
	short cmd;
	char reason[40];
	int GID;
};
struct PACKET_ACK_LEAVE_GUILD {
	short cmd;
	int GID;
	char reason[40];
};
struct PACKET_UPDATE_CHAR_STAT {
	short cmd;
	int a;
	int b;
	int c;
	short d;
	short e;
	short f;
};
struct PACKET_ADD_ALLY {
	short cmd;
	int relation;
	int opponentGDID;
	char guildName[NAME_LENGTH];
};
#pragma pack(pop)

// not packed: the base build's frame has room for 4 bytes
struct PACKET_ALLY_RESULT {
	short cmd;
	char result;
};


// OFFSET: 0x0069534D
// FUNCTION: fn_16584
CZGuildInfoPacketDispatcher::CZGuildInfoPacketDispatcher()
{
}

// OFFSET: 0x00695356
// FUNCTION: fn_16585
CZGuildInfoPacketDispatcher::~CZGuildInfoPacketDispatcher()
{
}

int CZGuildInfoPacketDispatcher::OnProcess()
{
	return -1;
}

// OFFSET: 0x0069537F
// FUNCTION: fn_16587
int CZGuildInfoPacketDispatcher::DispatchPacket(unsigned long a, short cmd, unsigned short len, char * p)
{
	switch (cmd) {
	case HEADER_IZ_MYGUILD_BASICINFO:
	case HEADER_IZ_ACK_LEAVE_GUILD:
	case 0x2ef8:
		OnAckLeaveGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_REQ_DISORGANIZE_GUILD_RESULT:
		OnDisOrganizeGuildResult(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILDINFO_TOD:
		GetGuildInfo(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ACK_BAN_GUILD:
	case HEADER_IZ_ACK_BAN_GUILD_SSO:
	case 0x2ef7:
		OnAckBanGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_UPDATE_CHARSTAT:
		OnUpdateCharStat(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ADD_ALLY_GUILD:
		OnAddAllyGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ADD_HOSTILE_GUILD:
		OnAddHostileGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_NOTICE:
		OnGuildNotice(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_MEMBER_ADD:
		OnGuildMemberAdd(a, cmd, len, p);
		return -1;
	case HEADER_IZ_DELETE_RELATED_GUILD:
		OnDeleteRelatedGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ADD_EXP:
		OnAddExp(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_MEMBERINFO_FRAG:
		OnGetMemberInfoFrag(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_ZENY_UPDATE_ALL:
		OnZenyUpdateAll(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_CHANGEMAXUSER:
		OnChangeMaxUser(a, cmd, len, p);
		return -1;
	case HEADER_IZ_FREE_GUILD:
		OnFreeGuild(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_MAP_CHANGE:
		OnMapChange(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_MEMBERINFO_TOD:
		GetGuildMInfo(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_ALLYINFO_TOD:
		GetGuildAllyInfo(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_BANISHINFO_TOD:
		GetGuildBanishInfo(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_MPOSITION_TOD:
		GetGuildMPosition(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ACK_GUILD_POSITION_INFO:
		OnAckGuildPosition(a, cmd, len, p);
		return -1;
	case HEADER_IZ_ACK_CHANGE_MEMBERPOS:
		OnAckChangeMemberPos(a, cmd, len, p);
		return -1;
	case HEADER_IZ_GUILD_CHAT:
		OnGuildChat(a, cmd, len, p);
		return -1;
	case 0x2f32:
		OnChangeEmblem(a, len, p);
		return -1;
	case HEADER_IZ_GUILD_NOTIFYSKILLDATA:
		m_guildInfo->OnNotifySkillData(p, len);
		break;
	}
	return -1;
}

// OFFSET: 0x0069573C
// FUNCTION: fn_16590
void CZGuildInfoPacketDispatcher::GetGuildInfo(unsigned long, short, unsigned short, char * p)
{
	GUILDINFO info;
	memcpy_s(&info, sizeof(GUILDINFO), p + 10, sizeof(GUILDINFO));
	int level = m_guildInfo->GetSkillLevel(SKID_GD_EXTENSION);
	if (level >= 1) {
		int maxUser = level * 6 + 16;  // 0x695786
		m_guildInfo->m_maxUserNum = maxUser;
		info.MaxUserNum = maxUser;
		int r = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_EXTENSION, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
		if (info.MaxUserNum != r)
			info.MaxUserNum = r;
	}
	m_guildInfo->SetGuildInfo(&info);
}

// OFFSET: 0x006957D9
// FUNCTION: fn_16591
void CZGuildInfoPacketDispatcher::GetGuildMInfo(unsigned long, short, unsigned short len, char * p)
{
	GUILDMINFO * src = (GUILDMINFO *)(p + 12);
	int count = (len - 12) / sizeof(GUILDMINFO);
	for (int i = 0; i < count; i++) {
		GUILDMINFO * m = m_guildInfo->AllocGuildMInfo();
		if (m) {
			memcpy_s(m, sizeof(GUILDMINFO), &src[i], sizeof(GUILDMINFO));
			m_guildInfo->AddGuildMInfo(m);
				}
	}
}

// OFFSET: 0x0069566F
// FUNCTION: fn_16588
void CZGuildInfoPacketDispatcher::GetGuildAllyInfo(unsigned long, short, unsigned short len, char * p)
{
	GUILDALLYINFO * src = (GUILDALLYINFO *)(p + 12);
	int count = (len - 12) / sizeof(GUILDALLYINFO);
	for (int i = 0; i < count; i++) {
		GUILDALLYINFO * a = m_guildInfo->AllocGuildAllyInfo();
		if (a) {
			memcpy_s(a, sizeof(GUILDALLYINFO), &src[i], sizeof(GUILDALLYINFO));
			m_guildInfo->AddGuildAllyInfo(a);
		}
	}
}

// OFFSET: 0x006956CD
// FUNCTION: fn_16589
void CZGuildInfoPacketDispatcher::GetGuildBanishInfo(unsigned long, short, unsigned short len, char * p)
{
	GUILDBANISHINFO * src = (GUILDBANISHINFO *)(p + 12);
	int count = (len - 12) / sizeof(GUILDBANISHINFO);
	for (int i = 0; i < count; i++) {
		if (m_guildInfo->GetGuildBanishSize() >= 2)
			m_guildInfo->DeleteFirstBanishInfo();
		GUILDBANISHINFO * b = m_guildInfo->AllocGuildBanishInfo();
		if (b) {
			memcpy_s(b, sizeof(GUILDBANISHINFO), &src[i], sizeof(GUILDBANISHINFO));
			m_guildInfo->AddGuildBanishInfo(b);
		}
	}
}

// OFFSET: 0x00695837
// FUNCTION: fn_16592
void CZGuildInfoPacketDispatcher::GetGuildMPosition(unsigned long, short, unsigned short len, char * p)
{
	GUILDMPOSITION * src = (GUILDMPOSITION *)(p + 12);
	int count = (len - 12) / sizeof(GUILDMPOSITION);
	for (int i = 0; i < count; i++) {
		GUILDMPOSITION * m = m_guildInfo->AllocGuildMPosition();
		if (m) {
			memcpy_s(m, sizeof(GUILDMPOSITION), &src[i], sizeof(GUILDMPOSITION));
			m_guildInfo->AddGuildMPosition(m);
		}
	}
}

// OFFSET: 0x00695895
// FUNCTION: fn_16593
void CZGuildInfoPacketDispatcher::OnAckBanGuild(unsigned long, short, unsigned short, char * p)
{
	PACKET_ACK_BAN_GUILD pkt;
	pkt.cmd = 0xa82;
	pkt.GID = *(int *)(p + 10);
	memcpy_s(pkt.reason, sizeof(pkt.reason), p + 14, sizeof(pkt.reason));
	m_guildInfo->BroadCast(sizeof(pkt), (char *)&pkt);
	m_guildInfo->BanMember(p);
}

// OFFSET: 0x00695920
// FUNCTION: fn_16596
void CZGuildInfoPacketDispatcher::OnAckLeaveGuild(unsigned long, short, unsigned short, char * p)
{
	PACKET_ACK_LEAVE_GUILD pkt;
	pkt.cmd = 0xa83;
	memcpy_s(pkt.reason, sizeof(pkt.reason), p + 14, sizeof(pkt.reason));
	pkt.GID = *(int *)(p + 10);
	m_guildInfo->BroadCast(sizeof(pkt), (char *)&pkt);
	m_guildInfo->DeleteMember(*(unsigned long *)(p + 10));
}

// OFFSET: 0x00695C27
// FUNCTION: fn_16610
void CZGuildInfoPacketDispatcher::OnUpdateCharStat(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->UpdateMemberStatus(*(int *)(p + 14), *(int *)(p + 6), *(short *)(p + 24), *(int *)(p + 26),
		*(short *)(p + 18), *(short *)(p + 20), *(short *)(p + 22), 0);
	PACKET_UPDATE_CHAR_STAT pkt;
	pkt.a = *(int *)(p + 10);
	pkt.b = *(int *)(p + 6);
	pkt.c = *(int *)(p + 14);
	pkt.d = *(short *)(p + 18);
	pkt.e = *(short *)(p + 20);
	pkt.f = *(short *)(p + 22);
	pkt.cmd = HEADER_ZC_UPDATE_CHARSTAT2;
	m_guildInfo->BroadCast(sizeof(pkt), (char *)&pkt);
}

// OFFSET: 0x00695983
// FUNCTION: fn_16597
void CZGuildInfoPacketDispatcher::OnAddAllyGuild(unsigned long, short, unsigned short, char * p)
{
	PACKET_ALLY_RESULT result;
	PACKET_ADD_ALLY pkt;
	if (p[10] == 3) {
		PACKET_ALLY_RESULT res;
		res.result = p[10];
		res.cmd = HEADER_ZC_ACK_REQ_ALLY_GUILD;
		InstanceCCharacterMgr()->SendMsg(NULL, *(unsigned long *)(p + 6), CM_SEND_PACKET, 3, (int)&res, 0, MSGpar::CVar());
		return;
	}
	if (p[10] == 0) {
		PACKET_ALLY_RESULT res;
		res.result = p[10];
		res.cmd = HEADER_ZC_ACK_REQ_ALLY_GUILD;
		InstanceCCharacterMgr()->SendMsg(NULL, *(unsigned long *)(p + 6), CM_SEND_PACKET, 3, (int)&res, 0, MSGpar::CVar());
		return;
	}
	GUILDALLYINFO * a = m_guildInfo->AllocGuildAllyInfo();
	if (a) {
		memcpy_s(a, sizeof(GUILDALLYINFO), p + 11, sizeof(GUILDALLYINFO));
		m_guildInfo->AddGuildAllyInfo(a);
		result.result = p[10];
		result.cmd = HEADER_ZC_ACK_REQ_ALLY_GUILD;
		InstanceCCharacterMgr()->SendMsg(NULL, *(unsigned long *)(p + 6), CM_SEND_PACKET, 3, (int)&result, 0, MSGpar::CVar());
		pkt.opponentGDID = a->OpponentGDID;
		memcpy_s(pkt.guildName, sizeof(pkt.guildName), a->GuildName, sizeof(pkt.guildName));
		pkt.relation = a->Relation;
		pkt.cmd = HEADER_ZC_ADD_RELATED_GUILD;
		m_guildInfo->BroadCast(sizeof(pkt), (char *)&pkt);
	}
}

// OFFSET: 0x00695A8E
// FUNCTION: fn_16599
void CZGuildInfoPacketDispatcher::OnAddHostileGuild(unsigned long, short, unsigned short, char * p)
{
	PACKET_ADD_ALLY pkt;
	GUILDALLYINFO * a = m_guildInfo->AllocGuildAllyInfo();
	if (a) {
		memcpy_s(a, sizeof(GUILDALLYINFO), p + 11, sizeof(GUILDALLYINFO));
		m_guildInfo->AddGuildAllyInfo(a);
		PACKET_ALLY_RESULT res;
		res.result = p[10];
		res.cmd = HEADER_ZC_ACK_REQ_HOSTILE_GUILD;
		InstanceCCharacterMgr()->SendMsg(NULL, *(unsigned long *)(p + 6), CM_SEND_PACKET, 3, (int)&res, 0, MSGpar::CVar());
		pkt.opponentGDID = a->OpponentGDID;
		memcpy_s(pkt.guildName, sizeof(pkt.guildName), a->GuildName, sizeof(pkt.guildName));
		pkt.relation = a->Relation;
		pkt.cmd = HEADER_ZC_ADD_RELATED_GUILD;
		m_guildInfo->BroadCast(sizeof(pkt), (char *)&pkt);
	}
}

// OFFSET: 0x00695B65
// FUNCTION: fn_16602
void CZGuildInfoPacketDispatcher::OnDisOrganizeGuildResult(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->DisOrganizeGuild(p);
}

// OFFSET: 0x0069590B
// FUNCTION: fn_16595
void CZGuildInfoPacketDispatcher::OnAckGuildPosition(unsigned long, short, unsigned short len, char * p)
{
	m_guildInfo->GetGuildPosition(p, len);
}

// OFFSET: 0x006958F6
// FUNCTION: fn_16594
void CZGuildInfoPacketDispatcher::OnAckChangeMemberPos(unsigned long, short, unsigned short len, char * p)
{
	m_guildInfo->ChangeMemberPosition(p, len);
}

// OFFSET: 0x00695BCB
// FUNCTION: fn_16607
void CZGuildInfoPacketDispatcher::OnGuildNotice(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->GetGuildNotice(p);
}

// OFFSET: 0x00695BB9
// FUNCTION: fn_16606
void CZGuildInfoPacketDispatcher::OnGuildMemberAdd(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->GuildMemberAdd(p);
}

// OFFSET: 0x00695B53
// FUNCTION: fn_16601
void CZGuildInfoPacketDispatcher::OnDeleteRelatedGuild(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->DeleteRelatedGuild(p);
}

// OFFSET: 0x00695B9B
// FUNCTION: fn_16605
void CZGuildInfoPacketDispatcher::OnGuildChat(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->SendGuildChat(p + 8, *(unsigned short *)(p + 2) - 8);
}

// OFFSET: 0x00695A7C
// FUNCTION: fn_16598
void CZGuildInfoPacketDispatcher::OnAddExp(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->OnAddExp(p);
}

// OFFSET: 0x00695B89
// FUNCTION: fn_16604
void CZGuildInfoPacketDispatcher::OnGetMemberInfoFrag(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->OnGetMemberFrag(p);
}

// OFFSET: 0x00695CB6
// FUNCTION: fn_16611
void CZGuildInfoPacketDispatcher::OnZenyUpdateAll(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->OnZenyUpdateAll(p);
}

// OFFSET: 0x00695B40
// FUNCTION: fn_16600
void CZGuildInfoPacketDispatcher::OnChangeMaxUser(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->m_maxUserNum = *(int *)(p + 6);
}

// OFFSET: 0x00695B77
// FUNCTION: fn_16603
void CZGuildInfoPacketDispatcher::OnFreeGuild(unsigned long, short, unsigned short, char *)
{
	g_ZGuildMgr.FreeGuild(m_guildInfo, 0);
}

// OFFSET: 0x00695BDD
// FUNCTION: fn_16608
void CZGuildInfoPacketDispatcher::OnMapChange(unsigned long, short, unsigned short, char * p)
{
	m_guildInfo->MapChange(*(unsigned long *)(p + 6), p + 10);
}

// 0x695bf6: another zone's guild master changed the emblem (0x2f32: GDID, version, AID)
// OFFSET: 0x00695BF6
// FUNCTION: fn_16609
void CZGuildInfoPacketDispatcher::OnChangeEmblem(unsigned long GDID, unsigned short len, char * p)
{
	m_guildInfo->m_emblemVersion = *(int *)(p + 6);
	m_guildInfo->NotifyEmblem();
	g_mapResMgr.OnChangeEmblem(*(unsigned long *)(p + 2), (short)GDID);  // the flags of this guild's castles; ASB7 gives the GDID as value
}
