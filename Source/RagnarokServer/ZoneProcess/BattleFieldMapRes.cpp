#include "../shared/AegisChanges.h"
#include "GameNames.h"
#include "../../common/packet.h"
#include "ZoneEnums.h"
#include <algorithm>
#include "stdafx.h"
#include <winsock2.h>
#include <mmsystem.h>
#include "BattleFieldMapRes.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "NPC.h"
#include "NpcSvr.h"
#include "CZNPC2Msg.h"
#include "PC.h"
#include <stdlib.h>
#include <string.h>
#include <vector>
#include "ZoneEnums.h"

// A character with type 0 is a player.
static const int BF_PC_TYPE = 0;

// OFFSET: 0x00697F51
// FUNCTION: fn_16676
CBattleFieldMapRes::CBattleFieldMapRes(int in_mapType) : CMapRes(in_mapType)
{
	memset(&m_respawnAX, 0, 12);
	memset(&m_pointA, 0, 8);
	m_npc = 0;
	m_aliveCheck = false;
	m_npcNotifySwitch = false;
	m_unused79e = false;
}

// FOLDED: fn_00608
bool CBattleFieldMapRes::IsBattleField()
{
	return true;
}

// OFFSET: 0x006980BE
// FUNCTION: fn_16680
void CBattleFieldMapRes::ClearState()
{
	memset(&m_pointA, 0, 8);
	m_aliveA.clear();
	m_aliveB.clear();
	m_aliveCheck = false;
	m_npcNotifySwitch = false;
}

// OFFSET: 0x006985B7
// FUNCTION: fn_16694
void CBattleFieldMapRes::UpdateCampPoint(char campID, int point)
{
	if (campID == 'A')
		m_pointA += point;
	else if (campID == 'B')
		m_pointB += point;
	else
		return;
	NotifyCampPoint();
}

#pragma pack(push, 1)
struct PACKET_ZC_BATTLEFIELD_NOTIFY_POINT
{
	short PacketType;
	short PointA;
	short PointB;
};
#pragma pack(pop)

// OFFSET: 0x006981B7
// FUNCTION: fn_16684
void CBattleFieldMapRes::GetPacketBattleFieldPoint(int& len, char* out, int unused)
{
	len = 0;
	if (m_pointNotify)
	{
		PACKET_ZC_BATTLEFIELD_NOTIFY_POINT pkt;
		len = sizeof(pkt);
		pkt.PacketType = HEADER_ZC_BATTLEFIELD_NOTIFY_POINT;
		pkt.PointA = (short)m_pointA;
		pkt.PointB = (short)m_pointB;
		memcpy_s(out, unused, &pkt, sizeof(pkt));
	}
}

// OFFSET: 0x00698193
// FUNCTION: fn_16683
int CBattleFieldMapRes::GetCampPoint(char campID)
{
	if (campID == 'A')
		return m_pointA;
	if (campID == 'B')
		return m_pointB;
	return 0;
}

// OFFSET: 0x00698642
// FUNCTION: fn_16696
void CBattleFieldMapRes::UpdateRespawnPoint2ByNPC(char campID)
{
	if (campID == 'A')
	{
		UpdateRespawnPoint2('A', m_respawnAX, m_respawnAY);
		UpdateRespawnPoint2('B', 0, 0);
	}
	else if (campID == 'B')
	{
		UpdateRespawnPoint2('A', 0, 0);
		UpdateRespawnPoint2('B', m_respawnBX, m_respawnBY);
	}
}

// OFFSET: 0x006985E2
// FUNCTION: fn_16695
void CBattleFieldMapRes::UpdateRespawnPoint2(char campID, short x, short y)
{
	if (campID == 0)
		return;
	ForEach([campID, x, y](CCharacter* c)
	{
		if (c != 0 && c->GetType() == BF_PC_TYPE && campID == c->GetCampID())
			static_cast<CPC*>(c)->UpdateBattleFieldRespawnPoint2(x, y);
	});
}

// OFFSET: 0x00698063
// FUNCTION: fn_16679
void CBattleFieldMapRes::BroadcastToCamp(char campID, int par1, char* par2)
{
	if (campID == 0)
		return;
	ForEach([campID, par1, par2](CCharacter* c)
	{
		if (c != 0 && c->GetType() == BF_PC_TYPE && campID == c->GetCampID())
			CCharacterMgr::GetObj()->SendMsg(0, c, CM_SEND_PACKET, par1, (int)par2, 0, MSGpar::CVar());
	});
}

// OFFSET: 0x00698275
// FUNCTION: fn_16686
void CBattleFieldMapRes::MovePlayerToRespawnPoint(char campID, short par1, unsigned long par2)
{
	std::vector<CPC*> players;
	ForEach([campID, &players](CCharacter* c)
	{
		// camp 0: the players of every camp (the only caller passes 0)
		if (c != 0 && c->GetType() == BF_PC_TYPE
			&& ((campID == 0 && c->GetCampID() != 0) || campID == c->GetCampID()))
			players.push_back(static_cast<CPC*>(c));
	});
	std::for_each(players.begin(), players.end(), [par1, par2](CPC* pc) { pc->MoveToBattleFieldRespawnPoint(par1, par2); });
}

// OFFSET: 0x006983E2
// FUNCTION: fn_16690
void CBattleFieldMapRes::SetBattleFieldMapInfo(char* key, char* value)
{
	if (strcmp(key, "A_X2") == 0)
		m_respawnAX = (short)atoi(value);
	else if (strcmp(key, "A_Y2") == 0)
		m_respawnAY = (short)atoi(value);
	else if (strcmp(key, "B_X2") == 0)
		m_respawnBX = (short)atoi(value);
	else if (strcmp(key, "B_Y2") == 0)
		m_respawnBY = (short)atoi(value);
	else if (strcmp(key, "POINT_NOTIFY") == 0)
	{
		if (strcmp(value, "ON") == 0)
			m_pointNotify = true;
	}
	else if (strcmp(key, "PK_POINT") == 0)
	{
		if (strcmp(value, "ON") == 0)
			m_pkPoint = true;
	}
	else if (strcmp(key, "ALIVE_PC") == 0)
	{
		if (strcmp(value, "ON") == 0)
			m_alivePC = true;
	}
	else if (strcmp(key, "NPC_NOTIFY") == 0)
	{
		if (strcmp(value, "ON") == 0)
			m_npcNotify = true;
	}
}


// OFFSET: 0x00698206
// FUNCTION: fn_16685
void CBattleFieldMapRes::InsertAliveMember(char campID, unsigned long AID)
{
	if (!m_alivePC)
		return;
	std::list<unsigned long>* list;
	if (campID == 'A')
		list = &m_aliveA;
	else if (campID == 'B')
		list = &m_aliveB;
	else
		return;
	for (std::list<unsigned long>::iterator it = list->begin(); it != list->end(); ++it)
	{
		if (*it == AID)
			return;
	}
	list->push_back(AID);
	m_pointA = (int)m_aliveA.size();
	m_pointB = (int)m_aliveB.size();
	NotifyCampPoint();
}

// OFFSET: 0x006980F5
// FUNCTION: fn_16681
void CBattleFieldMapRes::DeleteAliveMember(char campID, unsigned long AID)
{
	if (!m_alivePC)
		return;
	std::list<unsigned long>* list;
	if (campID == 'A')
		list = &m_aliveA;
	else if (campID == 'B')
		list = &m_aliveB;
	else
		return;
	for (std::list<unsigned long>::iterator it = list->begin(); it != list->end(); ++it)
	{
		if (*it == AID)
		{
			list->erase(it);
			m_pointA = (int)m_aliveA.size();
			m_pointB = (int)m_aliveB.size();
			NotifyCampPoint();
			SendNpcServer();
			return;
		}
	}
}

// OFFSET: 0x0069830F
// FUNCTION: fn_16687
void CBattleFieldMapRes::NotifyCampPoint()
{
	char buf[0x100] = { 0 };
	int len;
	GetPacketBattleFieldPoint(len, buf, sizeof(buf));
	if (len != 0)
		Send(len, buf, 0, 0);
}

// OFFSET: 0x00698382
// FUNCTION: fn_16688
void CBattleFieldMapRes::RegisterNpc(CNPC* npc)
{
	if (npc != 0)
		m_npc = npc;
}

// OFFSET: 0x00698396
// FUNCTION: fn_16689
void CBattleFieldMapRes::SendNpcServer()
{
	if (m_npcNotify && m_npcNotifySwitch && m_npc != 0)
	{
		CZNPC2Msg msg;
		msg.SetMsgID(ZNPC2MSG_CALLEVENT);
		msg.par1 = 0xb;
		g_npcSvr.SendMsg(0, m_npc->GetAccountID(), &msg);
	}
}

// OFFSET: 0x0069816F
// FUNCTION: fn_16682
int CBattleFieldMapRes::GetAliveMemberCount(char campID)
{
	int count = 0;
	if (campID == 'A')
		count = (int)m_aliveA.size();
	else if (campID == 'B')
		count = (int)m_aliveB.size();
	return count;
}

// OFFSET: 0x006985AF
// FUNCTION: fn_16693
void CBattleFieldMapRes::StartAliveCheck()
{
	m_aliveCheck = true;
}

// OFFSET: 0x00698589
// FUNCTION: fn_16692
void CBattleFieldMapRes::SetNpcNotify_Switch(const char* value)
{
	m_npcNotifySwitch = strcmp(value, "on") == 0;
}

// OFFSET: 0x00698543
// FUNCTION: fn_16691
bool CBattleFieldMapRes::SetBattleFieldMovePostion(char campID, int x, int y)
{
	if (campID == 'A')
	{
		m_respawnAX = (short)x;
		m_respawnAY = (short)y;
	}
	else if (campID == 'B')
	{
		m_respawnBX = (short)x;
		m_respawnBY = (short)y;
	}
	else
	{
		return false;
	}
	return true;
}

// CMapRes's two base answers, which the cut places in this unit
// FOLDED: fn_01344
bool CMapRes::IsBattleField()
{
	return false;
}

// FOLDED: fn_01344
bool CMapRes::IsAgit()
{
	return false;
}
