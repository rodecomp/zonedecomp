// CNPCUpdater (base build: NPCUpdater.obj): what an NPC's neighbors are told, how it walks and who hurt it.
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include "ExpParameter.h"
#include <winsock2.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include <deque>
#include <algorithm>
#include "AegisBuilds.h"
#include "NPCUpdater.h"
#include "NPC.h"
#include "PC.h"
#include "CharacterMgr.h"
#include "MapRes.h"
#include "AgitMapRes.h"
#include "MapResMgr.h"
#include "SectionMgr.h"
#include "ZoneEnums.h"
#include "ZoneProcessStuff.h"
#include "ZoneScript.h"
#include "MVPInfo.h"
#include "ITPMgr.h"
#include "RoomMgr.h"
#include "MonParameterMgr.h"
#include "MakerRankMgr.h"
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo.h"
#include "NpcHomun.h"
#include "EFFECTIVE_INFO.h"
#include "NPCMercenaryV2.h"
#include "CVarLenPacketPtr.h"
#include "CObjectAIDGenerator.h"
#include "MSGpar.h"
#include "PCSkill.h"
#include "SkillID.h"
#include "NpcEvt.h"
#include "MapTypeProperty.h"
#include "ZGuildMgr.h"

void TransformFloatPosCellPos(float in_Pos, int& out_Cell, int& out_Sub);  // PC.cpp
void SendPacket_ZC_NOTIFY_ACT(CCharacter* in_cpCharacter, unsigned long in_Src, unsigned long in_Dst,
	unsigned long in_Tick, int in_A, int in_B, int in_C, short in_D, unsigned char in_E, int in_F);

// the candidates of GetNeighborEnemy
static CCharacter* chs[30];

// one player of the item routing: who gets the drop and how much damage counts for it
class TItemRoutingPriority
{
public:
	unsigned long AID;
	int damage;
	TItemRoutingPriority() {}
	~TItemRoutingPriority();
};



TItemRoutingPriority::~TItemRoutingPriority()
{
}

// the most damage first
struct ItemRoutingComp
{
	bool operator()(const TItemRoutingPriority& a, const TItemRoutingPriority& b) const
	{
		return a.damage > b.damage;
	}
};

namespace {

#pragma pack(push, 1)
struct PACKET_ZC_NOTIFY_STANDENTRY7
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	int weapon;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	unsigned char state;
	short clevel;
	short font;
};
struct PACKET_ZC_NOTIFY_NEWENTRY6
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	int weapon;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	short clevel;
	short font;
};
struct PACKET_ZC_NOTIFY_MOVEENTRY8
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long GID;
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	int weapon;
	short accessory;
	unsigned long moveStartTime;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
	unsigned char MoveData[6];
	unsigned char xSize;
	unsigned char ySize;
	short clevel;
	short font;
};
struct PACKET_ZC_MSG_STATE_CHANGE3
{
	short PacketType;
	short index;
	unsigned long AID;
	bool state;
	unsigned long remain;
	int val1;
	int val2;
	int val3;
};
struct PACKET_ZC_SPIRITS
{
	short PacketType;
	unsigned long AID;
	short num;
};
#pragma pack(pop)

#pragma pack(push, 1)
// what the three entry packets of ASB7 (0x9fd, 0x9fe, 0x9ff) share; names of the new members ours
struct ENTRY_LOOK7
{
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short headDir;
	short robe;
	unsigned long GUID;
	short GEmblemVer;
	short honor;
	int virtue;
	bool isPKModeON;
	unsigned char sex;
};
struct ENTRY_HEAD7
{
	short PacketType;
	short PacketLength;
	unsigned char objecttype;
	unsigned long AID;
	unsigned long GID;  // of an NPC: its parent's account ID
	short speed;
	short bodyState;
	short healthState;
	int effectState;
	short job;
	short head;
	__int64 weapon;
	short accessory;
};
struct ENTRY_TAIL7
{
	short clevel;
	short font;
	int maxHP;  // -1: the player doesn't see the HP bar
	int HP;
	unsigned char isBoss;  // 0 no boss, 1 a boss, 2 an MVP
	short body;
};
struct PACKET_ZC_NOTIFY_MOVEENTRY11  // 0x9fd
{
	ENTRY_HEAD7 head;
	unsigned long moveStartTime;
	ENTRY_LOOK7 look;
	unsigned char MoveData[6];
	unsigned char xSize;
	unsigned char ySize;
	ENTRY_TAIL7 tail;
};
struct PACKET_ZC_NOTIFY_NEWENTRY11  // 0x9fe
{
	ENTRY_HEAD7 head;
	ENTRY_LOOK7 look;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	ENTRY_TAIL7 tail;
};
struct PACKET_ZC_NOTIFY_STANDENTRY11  // 0x9ff
{
	ENTRY_HEAD7 head;
	ENTRY_LOOK7 look;
	unsigned char PosDir[3];
	unsigned char xSize;
	unsigned char ySize;
	unsigned char state;
	ENTRY_TAIL7 tail;
};
#pragma pack(pop)
typedef char AegisMoveEntry11Size[sizeof(PACKET_ZC_NOTIFY_MOVEENTRY11) == 0x5a ? 1 : -1];
typedef char AegisNewEntry11Size[sizeof(PACKET_ZC_NOTIFY_NEWENTRY11) == 0x53 ? 1 : -1];
typedef char AegisStandEntry11Size[sizeof(PACKET_ZC_NOTIFY_STANDENTRY11) == 0x54 ? 1 : -1];

// written out in the entry packets, where EncodePosDir isn't called
__forceinline void EncodePosDirInline(int in_X, int in_Y, int in_Dir, unsigned char* out_Buf)
{
	out_Buf[0] = (unsigned char)(in_X >> 2);
	out_Buf[1] = (unsigned char)((in_X << 6) | ((in_Y >> 4) & 0x3f));
	out_Buf[2] = (unsigned char)((in_Y << 4) | (in_Dir & 0xf));
}

// OFFSET: 0x00565AC9
// FUNCTION: fn_07383
void SendPacket_ZC_NOTIFY_MOVEENTRY8(CPC* in_pToPlayer, CNPC* in_pNewNPC, const NpcInfo* in_NpcInfo, int in_EffectState,
	CHostPathInfo* in_PathInfo)
{
	if (in_pNewNPC->m_isDynamic == true && !in_pToPlayer->m_dynamicNpc.IsMine(in_pNewNPC->GetAccountID()))
		return;  // a dynamic NPC shows to the player who called it only
	std::string CharName(in_pNewNPC->m_characterInfo.accountName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_MOVEENTRY11) + CharName.size();
	PACKET_ZC_NOTIFY_MOVEENTRY11* packet = (PACKET_ZC_NOTIFY_MOVEENTRY11*)_malloca(size);
	if (packet == NULL)
		return;
	packet->head.PacketType = 0x9fd;
	packet->head.objecttype = (unsigned char)in_pNewNPC->GetClientType();
	packet->head.AID = in_pNewNPC->GetAccountID();
	packet->head.GID = 0;
	packet->head.job = in_NpcInfo->job;
	packet->look.sex = in_NpcInfo->sex;
	packet->head.speed = (short)in_pNewNPC->GetSpeed();
	packet->moveStartTime = in_PathInfo->m_moveInfo.LastTime;
	packet->xSize = (unsigned char)in_NpcInfo->xSize;
	packet->ySize = (unsigned char)in_NpcInfo->ySize;
	packet->head.head = in_NpcInfo->head;
	packet->tail.body = 0;
	packet->head.weapon = in_NpcInfo->weapon;
	packet->head.accessory = (short)in_NpcInfo->accessory;
	packet->head.bodyState = in_pNewNPC->GetBodyState();
	packet->head.healthState = in_pNewNPC->GetHealthState();
	packet->head.effectState = in_EffectState;
	packet->look.isPKModeON = false;
	if (in_pNewNPC->GetType() == NPC_EVT_TYPE)
	{
		const CNpcEvt* evt = static_cast<CNpcEvt*>(in_pNewNPC);
		packet->look.accessory2 = (short)evt->m_lookAccessory2;
		packet->look.accessory3 = (short)evt->m_lookAccessory3;
		packet->look.headpalette = (short)evt->m_lookHeadPalette;
		packet->look.bodypalette = (short)evt->m_lookBodyPalette;
		packet->look.robe = (short)evt->m_lookRobe;
	}
	else
	{
		packet->look.headpalette = (short)in_pNewNPC->GetType();  // without effect, in ASB7 too
		packet->look.accessory2 = HIWORD(in_NpcInfo->GuildID);
		packet->look.accessory3 = LOWORD(in_NpcInfo->GuildID);
		packet->look.headpalette = 0;
		packet->look.bodypalette = 0;
		packet->look.robe = 0;
	}
	packet->look.headDir = in_NpcInfo->headerDir;
	packet->look.GUID = in_NpcInfo->GuildID;
	packet->look.GEmblemVer = (short)in_pNewNPC->GetEmblemVersion();
	packet->look.honor = 0;
	packet->look.virtue = in_NpcInfo->virtue;
	packet->tail.clevel = in_NpcInfo->clevel;
	packet->tail.font = 0;
	packet->tail.maxHP = -1;
	packet->tail.HP = -1;
	if (in_pNewNPC->IsHPBarShown(in_pToPlayer) == true)
	{
		packet->tail.maxHP = in_NpcInfo->maxhp;
		packet->tail.HP = in_NpcInfo->hp;
	}
	if (in_NpcInfo->_class == 1)
		packet->tail.isBoss = g_mvpInfo.GetInfo(in_NpcInfo->job) != NULL ? 2 : 1;
	else
		packet->tail.isBoss = 0;
	int dir = 0;
	float xPos = 0.0f;
	float yPos = 0.0f;
	in_PathInfo->GetPos(in_pNewNPC->GetSpeed(), timeGetTime(), xPos, yPos, dir);
	{
		int sx = 0;
		int sy = 0;
		int xsubcell = 0;
		int ysubcell = 0;
		TransformFloatPosCellPos(xPos, sx, xsubcell);
		TransformFloatPosCellPos(yPos, sy, ysubcell);
		EncodeSrcDst(sx, sy, in_PathInfo->m_moveInfo.dxPos, in_PathInfo->m_moveInfo.dyPos, xsubcell, ysubcell,
			packet->MoveData);
	}
	if (in_pNewNPC->m_myParentAID != 0)
		packet->head.GID = in_pNewNPC->m_myParentAID;
	memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_MOVEENTRY11), CharName.c_str(), CharName.size());
	packet->head.PacketLength = (short)size;
	in_pToPlayer->Send(packet->head.PacketLength, (char*)packet);
	_freea(packet);
}

// OFFSET: 0x00565DF8
// FUNCTION: fn_07384
void SendPacket_ZC_NOTIFY_NEWENTRY6(CPC* in_pToPlayer, CNPC* in_pNewNPC, const NpcInfo* in_NpcInfo, int in_EffectState,
	int in_DesX, int in_DesY, int in_Dir)
{
	if (in_pNewNPC->m_isDynamic == true && !in_pToPlayer->m_dynamicNpc.IsMine(in_pNewNPC->GetAccountID()))
		return;  // a dynamic NPC shows to the player who called it only
	std::string CharName(in_pNewNPC->m_characterInfo.accountName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_NEWENTRY11) + CharName.size();
	PACKET_ZC_NOTIFY_NEWENTRY11* packet = (PACKET_ZC_NOTIFY_NEWENTRY11*)_malloca(size);
	if (packet == NULL)
		return;
	packet->head.PacketType = 0x9fe;
	packet->head.objecttype = (unsigned char)in_pNewNPC->GetClientType();
	packet->head.AID = in_pNewNPC->GetAccountID();
	packet->head.GID = 0;
	packet->head.job = in_NpcInfo->job;
	packet->look.sex = in_NpcInfo->sex;
	packet->head.speed = (short)in_pNewNPC->GetSpeed();
	packet->xSize = (unsigned char)in_NpcInfo->xSize;
	packet->ySize = (unsigned char)in_NpcInfo->ySize;
	packet->head.head = in_NpcInfo->head;
	packet->tail.body = 0;
	packet->head.weapon = in_NpcInfo->weapon;
	packet->head.accessory = (short)in_NpcInfo->accessory;
	packet->head.bodyState = in_pNewNPC->GetBodyState();
	packet->head.healthState = in_pNewNPC->GetHealthState();
	packet->head.effectState = in_EffectState;
	packet->look.isPKModeON = false;
	if (in_pNewNPC->GetType() == NPC_EVT_TYPE)
	{
		const CNpcEvt* evt = static_cast<CNpcEvt*>(in_pNewNPC);
		packet->look.accessory2 = (short)evt->m_lookAccessory2;
		packet->look.accessory3 = (short)evt->m_lookAccessory3;
		packet->look.headpalette = (short)evt->m_lookHeadPalette;
		packet->look.bodypalette = (short)evt->m_lookBodyPalette;
		packet->look.robe = (short)evt->m_lookRobe;
	}
	else
	{
		packet->look.accessory2 = HIWORD(in_NpcInfo->GuildID);
		packet->look.accessory3 = LOWORD(in_NpcInfo->GuildID);
		packet->look.headpalette = 0;
		packet->look.bodypalette = 0;
		packet->look.robe = 0;
	}
	packet->look.headDir = in_NpcInfo->headerDir;
	packet->look.GUID = in_NpcInfo->GuildID;
	packet->look.GEmblemVer = (short)in_pNewNPC->GetEmblemVersion();
	packet->look.honor = 0;
	packet->look.virtue = in_NpcInfo->virtue;
	packet->tail.clevel = in_NpcInfo->clevel;
	packet->tail.font = 0;
	packet->tail.maxHP = -1;
	packet->tail.HP = -1;
	if (in_pNewNPC->IsHPBarShown(in_pToPlayer) == true)
	{
		packet->tail.maxHP = in_NpcInfo->maxhp;
		packet->tail.HP = in_NpcInfo->hp;
	}
	if (in_NpcInfo->_class == 1)
		packet->tail.isBoss = g_mvpInfo.GetInfo(in_NpcInfo->job) != NULL ? 2 : 1;
	else
		packet->tail.isBoss = 0;
	if (in_pNewNPC->m_myParentAID != 0)
		packet->head.GID = in_pNewNPC->m_myParentAID;
	EncodePosDirInline(in_DesX, in_DesY, in_Dir, packet->PosDir);
	memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_NEWENTRY11), CharName.c_str(), CharName.size());
	packet->head.PacketLength = (short)size;
	in_pToPlayer->Send(packet->head.PacketLength, (char*)packet);
	_freea(packet);
}

// OFFSET: 0x005660A1
// FUNCTION: fn_07385
void SendPacket_ZC_NOTIFY_STANDENTRY7(CPC* in_pToPlayer, CNPC* in_pNewNPC, unsigned char in_state,
	const NpcInfo* in_NpcInfo, int in_EffectState, int in_DesX, int in_DesY, int in_Dir)
{
	if (in_pNewNPC->m_isDynamic == true && !in_pToPlayer->m_dynamicNpc.IsMine(in_pNewNPC->GetAccountID()))
		return;  // a dynamic NPC shows to the player who called it only
	std::string CharName(in_pNewNPC->m_characterInfo.accountName);
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_STANDENTRY11) + CharName.size();
	PACKET_ZC_NOTIFY_STANDENTRY11* packet = (PACKET_ZC_NOTIFY_STANDENTRY11*)_malloca(size);
	if (packet == NULL)
		return;
	packet->head.PacketType = 0x9ff;
	packet->head.objecttype = (unsigned char)in_pNewNPC->GetClientType();
	packet->head.AID = in_pNewNPC->GetAccountID();
	packet->head.GID = 0;
	packet->head.job = in_NpcInfo->job;
	packet->look.sex = in_NpcInfo->sex;
	packet->head.speed = (short)in_pNewNPC->GetSpeed();
	packet->xSize = (unsigned char)in_NpcInfo->xSize;
	packet->ySize = (unsigned char)in_NpcInfo->ySize;
	packet->head.head = in_NpcInfo->head;
	packet->head.weapon = in_NpcInfo->weapon;
	packet->head.accessory = (short)in_NpcInfo->accessory;
	packet->head.bodyState = in_pNewNPC->GetBodyState();
	packet->head.healthState = in_pNewNPC->GetHealthState();
	packet->head.effectState = in_EffectState;
	packet->state = in_state;
	packet->look.isPKModeON = false;
	if (in_pNewNPC->GetType() == NPC_EVT_TYPE)
	{
		const CNpcEvt* evt = static_cast<CNpcEvt*>(in_pNewNPC);
		packet->look.accessory2 = (short)evt->m_lookAccessory2;
		packet->look.accessory3 = (short)evt->m_lookAccessory3;
		packet->look.headpalette = (short)evt->m_lookHeadPalette;
		packet->look.bodypalette = (short)evt->m_lookBodyPalette;
		packet->look.robe = (short)evt->m_lookRobe;
	}
	else
	{
		packet->look.accessory2 = HIWORD(in_NpcInfo->GuildID);
		packet->look.accessory3 = LOWORD(in_NpcInfo->GuildID);
		packet->look.headpalette = 0;
		packet->look.bodypalette = 0;
		packet->look.robe = 0;
	}
	packet->look.headDir = in_NpcInfo->headerDir;
	packet->look.GUID = in_NpcInfo->GuildID;
	packet->look.GEmblemVer = (short)in_pNewNPC->GetEmblemVersion();
	packet->look.honor = 0;
	packet->look.virtue = in_NpcInfo->virtue;
	packet->tail.clevel = in_NpcInfo->clevel;
	packet->tail.font = 0;
	packet->tail.maxHP = -1;
	packet->tail.HP = -1;
	packet->tail.body = 0;
	if (in_pNewNPC->IsHPBarShown(in_pToPlayer) == true)
	{
		packet->tail.maxHP = in_NpcInfo->maxhp;
		packet->tail.HP = in_NpcInfo->hp;
	}
	if (in_NpcInfo->_class == 1)
		packet->tail.isBoss = g_mvpInfo.GetInfo(in_NpcInfo->job) != NULL ? 2 : 1;
	else
		packet->tail.isBoss = 0;
	EncodePosDirInline(in_DesX, in_DesY, in_Dir, packet->PosDir);
	if (in_pNewNPC->m_myParentAID != 0)
		packet->head.GID = in_pNewNPC->m_myParentAID;
	memcpy_s(packet + 1, size - sizeof(PACKET_ZC_NOTIFY_STANDENTRY11), CharName.c_str(), CharName.size());
	packet->head.PacketLength = (short)size;
	in_pToPlayer->Send(packet->head.PacketLength, (char*)packet);
	_freea(packet);
}

// a homunculus tells its spheres (the base build keeps their count at +0x818 of the NPC)
void EXCEPTION_NotifyOptionalInfo_NotifySpiritsInfo(CPC* in_pOther, CNPC* in_pNPC, int in_CharacterSate)
{
	if (in_pNPC->GetType() == NPC_HO_TYPE && (int)static_cast<CNpcHomun*>(in_pNPC)->m_spiritsTime.size() != 0)
	{
		PACKET_ZC_SPIRITS outpacket;
		outpacket.PacketType = in_CharacterSate == 0 ? 0x1e1 : 0x1d0;
		outpacket.AID = in_pNPC->GetAccountID();
		outpacket.num = (short)static_cast<CNpcHomun*>(in_pNPC)->m_spiritsTime.size();
		in_pOther->Send(8, (char*)&outpacket);
	}
}

}


// OFFSET: 0x00563255
// FUNCTION: fn_07346
CNPCUpdater::CNPCUpdater()
{
	m_HPBar = -1;
}

// OFFSET: 0x0056329A
// FUNCTION: fn_07347
CNPCUpdater::~CNPCUpdater()
{
}

// OFFSET: 0x0056634E
// FUNCTION: fn_07386
int CNPCUpdater::SetAccountID(int AID)
{
	if (AID == 0)
	{
		AID = CObjectAIDGenerator::GetObj()->Alloc();
		if (AID == 0)
			return 0;
		m_npc->m_characterInfo.IsRegen = 0;
	}
	m_npc->m_characterInfo.accountID = AID;
	return 1;
}

// OFFSET: 0x00563F76
// FUNCTION: fn_07355
unsigned long CNPCUpdater::GetAccountID()
{
	return m_npc->m_characterInfo.accountID;
}


// FOLDED: fn_03625
void CNPCUpdater::SetMyOwner(CNPC* npc)
{
	m_npc = npc;
}

// OFFSET: 0x0056369F
// FUNCTION: fn_07352
void CNPCUpdater::CheckMove()
{
	if (m_npc->m_pathInfo.m_moveInfo.state != 0 && m_npc->m_pathInfo.m_moveInfo.state != 3)
		return;

	if (m_npc->m_pathInfo.m_moveInfo.state == 0)
	{
		float xPos;
		float yPos;
		int dir;
		const unsigned long now = timeGetTime();
		const int currentCell = m_npc->m_pathInfo.GetPos(m_npc->GetSpeed(), now, xPos, yPos, dir);
		if (currentCell == -2)
			return;
		int xCell;
		{
			int cell;
			int sub;
			TransformFloatPosCellPos(xPos, cell, sub);
			xCell = cell;
		}
		int yCell;
		{
			int cell;
			int sub;
			TransformFloatPosCellPos(yPos, cell, sub);
			yCell = cell;
		}
		if (xCell != m_npc->m_pathInfo.m_moveInfo.xPos || yCell != m_npc->m_pathInfo.m_moveInfo.yPos)
		{
			if (!m_npc->m_mapRes->IsMovableCell((int)xPos, (int)yPos))
			{
				NotifyStopMove(0);
				return;
			}
			std::vector<CCharacter*>* before = m_npc->m_mapRes->GetSectionByCellPos(
				m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos);
			std::vector<CCharacter*>* after = m_npc->m_mapRes->GetSectionByCellPos(xCell, yCell);
			if (before != after && !m_npc->m_mapRes->MoveCharacter(before, after, m_npc))
				return;
			m_npc->m_pathInfo.m_moveInfo.xPos = xCell;
			m_npc->m_pathInfo.m_moveInfo.yPos = yCell;
			if (m_npc->GetEffective(EFST_NPC_PROPERTYWALK, 0) != 0)
				m_npc->PropertyWalkCell(xCell, yCell);
		}
		m_npc->m_pathInfo.m_moveInfo.dir = (char)dir;
		if (currentCell != -1)
			m_npc->m_pathInfo.SetStartCellNumber(currentCell);
		else
		{
			m_npc->m_pathInfo.m_moveInfo.state = 1;
			m_npc->m_pathInfo.SetStartCellNumber(0);
			int exPos = m_npc->m_pathInfo.m_moveInfo.xPos;
			int eyPos = m_npc->m_pathInfo.m_moveInfo.yPos;
			if (!m_npc->m_mapRes->GetEmptyPosition(m_npc->GetAccountID(), exPos, eyPos))
			{
#pragma pack(push, 1)
				struct
				{
					short PacketType;
					unsigned char dest[3];
				} move;
#pragma pack(pop)
				move.PacketType = HEADER_CZ_REQUEST_MOVE;
				move.dest[0] = (unsigned char)(exPos >> 2);
				move.dest[1] = (unsigned char)((eyPos >> 4) & 0x3f | exPos << 6);
				move.dest[2] = (unsigned char)(eyPos << 4);
				m_npc->OnMove((PACKET_CZ_REQUEST_MOVE*)&move);
				return;
			}
			m_npc->m_npcStateUpdater.ProcessInput(0, 5, 0);
		}
	}
	if (!m_npc->m_npcSkill.m_PlayingSkillList.empty())
		m_npc->m_npcSkill.SetPosPlayingSkill((short)m_npc->m_pathInfo.m_moveInfo.xPos,
			(short)m_npc->m_pathInfo.m_moveInfo.yPos);
	m_npc->NotifyInfoToSection();
	if (m_npc->m_pathInfo.m_moveInfo.state == 3)
		m_npc->m_pathInfo.m_moveInfo.state = 1;
}

// OFFSET: 0x005665D5
// FUNCTION: fn_07391
void CNPCUpdater::UpdateCharacter(std::vector<CCharacter*>* section)
{
	if (section != NULL)
	{
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* actor = *it;
			if (actor == NULL || actor->GetType() != PC_TYPE)
				continue;
			CPC* pc = (CPC*)actor;
			if (IsMyArea(pc, 18) && pc->m_pcClientUpdater.IsSendable())
				NotifyUpdateInfo(pc);
		}
	}
}

// OFFSET: 0x0056590A
// FUNCTION: fn_07380
void CNPCUpdater::NotifyUpdateInfo(CPC* other)
{
	switch (m_npc->m_neighborCache.GetUpdateInfo(m_npc, other))
	{
	case 0:
	{
		CNPC* const npc = m_npc;
		SendPacket_ZC_NOTIFY_MOVEENTRY8(other, m_npc, &npc->m_characterInfo, npc->GetEffectState(), &npc->m_pathInfo);
		NotifyOptionalInfo(other, 0);
		break;
	}
	case 1:
	{
		int effectState = m_npc->GetEffectState();
		if (m_npc->IsCinematic())
		{
			if (other->IsNpcShown(m_npc))
				effectState &= ~EFFECTSTATE_HIDING;
			else
				effectState |= EFFECTSTATE_HIDING;
		}
		SendPacket_ZC_NOTIFY_STANDENTRY7(other, m_npc, 0, &m_npc->m_characterInfo, effectState,
			m_npc->m_pathInfo.m_moveInfo.dxPos, m_npc->m_pathInfo.m_moveInfo.dyPos, m_npc->m_pathInfo.m_moveInfo.dir);
		unsigned long roomID = m_npc->GetRoomID();
		if (roomID != 0)
		{
			if (g_roomMgr.GetOwner(roomID) == GetAccountID())
				CCharacterMgr::GetObj()->SendMsg(m_npc, other->GetAccountID(), CM_ROOM_NEWENTRY, roomID, 0, 0,
					MSGpar::CVar());
		}
		NotifyOptionalInfo(other, 1);
		break;
	}
	case 2:
	case 4:
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned long AID;
			unsigned char type;
		} packet;
#pragma pack(pop)
		packet.PacketType = HEADER_ZC_NOTIFY_VANISH;
		packet.AID = GetAccountID();
		packet.type = 0;
		other->Send(7, (char*)&packet);
		break;
	}
	case 3:
	{
		CNPC* const npc = m_npc;
		SendPacket_ZC_NOTIFY_NEWENTRY6(other, m_npc, &npc->m_characterInfo, npc->GetEffectState(),
			npc->m_pathInfo.m_moveInfo.dxPos, npc->m_pathInfo.m_moveInfo.dyPos, npc->m_pathInfo.m_moveInfo.dir);
		NotifyOptionalInfo(other, 3);
		break;
	}
	}
}

// OFFSET: 0x005656C1
// FUNCTION: fn_07376
int CNPCUpdater::IsValid()
{
	return m_npc->m_characterInfo.isValid;
}

// OFFSET: 0x00566387
// FUNCTION: fn_07387
void CNPCUpdater::SetValidate(int valid)
{
	m_npc->m_characterInfo.isValid = valid;
}

// OFFSET: 0x005655C5
// FUNCTION: fn_07374
int CNPCUpdater::IsMyArea(CCharacter* other, int Range)
{
	int x;
	int y;
	int mapID;
	other->GetParameterValue(VAR_CURXPOS, x);
	other->GetParameterValue(VAR_CURYPOS, y);
	other->GetParameterValue(VAR_MAPID, mapID);
	if (abs(m_npc->m_pathInfo.m_moveInfo.xPos - x) <= Range && abs(m_npc->m_pathInfo.m_moveInfo.yPos - y) <= Range
		&& m_npc->m_characterInfo.mapID == mapID)
		return 1;
	return 0;
}

// OFFSET: 0x00565643
// FUNCTION: fn_07375
int CNPCUpdater::IsMyArea(CCharacter* other, int xRange, int yRange)
{
	int x;
	int y;
	int mapID;
	other->GetParameterValue(VAR_CURXPOS, x);
	other->GetParameterValue(VAR_CURYPOS, y);
	other->GetParameterValue(VAR_MAPID, mapID);
	if (abs(m_npc->m_pathInfo.m_moveInfo.xPos - x) <= xRange && abs(m_npc->m_pathInfo.m_moveInfo.yPos - y) <= yRange
		&& m_npc->m_characterInfo.mapID == mapID)
		return 1;
	return 0;
}

static inline void EncodePos(int xPos, int yPos, unsigned char* dest)
{
	dest[0] = (unsigned char)(xPos >> 2);
	dest[1] = (unsigned char)((yPos >> 4) & 0x3f | xPos << 6);
	dest[2] = (unsigned char)(yPos << 4);
}

// OFFSET: 0x005664EE
// FUNCTION: fn_07390
void CNPCUpdater::StopMoveSlowly()
{
	if (m_npc->m_pathInfo.m_moveInfo.state == 0)
	{
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned char dest[3];
		} move;  // PACKET_CZ_REQUEST_MOVE
#pragma pack(pop)
		int x;
		int y;
		if (m_npc->m_pathInfo.GetNextPos(timeGetTime(), x, y))
		{
			EncodePos(x, y, move.dest);
		}
		else
		{
			if (GetServerRandom(0, 20000) % 2 == 0)
			{
				x = 1;
				y = 0;
			}
			else
			{
				x = 0;
				y = 1;
			}
			EncodePos(m_npc->m_pathInfo.m_moveInfo.xPos + x, m_npc->m_pathInfo.m_moveInfo.yPos + y, move.dest);
		}
		m_npc->StartPath((PACKET_CZ_REQUEST_MOVE*)&move, timeGetTime());
	}
}

// OFFSET: 0x0056639A
// FUNCTION: fn_07388
void CNPCUpdater::Stop()
{
	if (m_npc->m_pathInfo.m_moveInfo.state == 0)
	{
		m_npc->m_pathInfo.m_moveInfo.state = 1;
		m_npc->m_pathInfo.Reset();
	}
}

// OFFSET: 0x00565874
// FUNCTION: fn_07379
void CNPCUpdater::NotifyStopMove(unsigned long type)
{
	if (m_npc->m_pathInfo.m_moveInfo.state == 0)
	{
		m_npc->m_pathInfo.m_moveInfo.state = 1;
		m_npc->m_pathInfo.Reset();
		if (type != -1)
		m_npc->m_npcStateUpdater.OnStartWait(0);
#pragma pack(push, 1)
		struct
		{
			short PacketType;
			unsigned long AID;
			short xPos;
			short yPos;
		} outpacket;
#pragma pack(pop)
		outpacket.PacketType = HEADER_ZC_STOPMOVE;
		outpacket.AID = m_npc->GetAccountID();
		outpacket.xPos = (short)m_npc->m_pathInfo.m_moveInfo.xPos;
		outpacket.yPos = (short)m_npc->m_pathInfo.m_moveInfo.yPos;
		m_npc->MultiCast((char*)&outpacket, 10);
	}
}

// OFFSET: 0x005663BF
// FUNCTION: fn_07389
void CNPCUpdater::StopMove(short x, short y, int isMove, bool in_Force)
{
	if (isMove != 0)
	{
		std::vector<CCharacter*>* before = m_npc->m_mapRes->GetSectionByCellPos(
			m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos);
		std::vector<CCharacter*>* after = m_npc->m_mapRes->GetSectionByCellPos(x, y);
		if (before != after && !m_npc->m_mapRes->MoveCharacter(before, after, m_npc))
			return;
	}
	m_npc->m_pathInfo.m_moveInfo.state = 1;
	m_npc->m_pathInfo.Reset();
	m_npc->m_pathInfo.m_moveInfo.xPos = x;
	m_npc->m_pathInfo.m_moveInfo.yPos = y;
	m_npc->m_pathInfo.m_moveInfo.dxPos = x;
	m_npc->m_pathInfo.m_moveInfo.dyPos = y;
	if (m_npc->m_currentState == MOVEITEM_ST)
		m_npc->SetCurrentFSMState(0);
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		short xPos;
		short yPos;
	} outpacket;
#pragma pack(pop)
	if (in_Force == true)
	{
		outpacket.PacketType = HEADER_ZC_STOPMOVE_FORCE;
		outpacket.AID = m_npc->GetAccountID();
		outpacket.xPos = x;
		outpacket.yPos = y;
		m_npc->MultiCast((char*)&outpacket, 10);
	}
	else
	{
		outpacket.PacketType = HEADER_ZC_STOPMOVE;
		outpacket.AID = m_npc->GetAccountID();
		outpacket.xPos = x;
		outpacket.yPos = y;
		m_npc->MultiCast((char*)&outpacket, 10);
	}
}

// OFFSET: 0x00563439
// FUNCTION: fn_07350
int CNPCUpdater::AddSectionMgr()
{
	return m_npc->m_mapRes->AddCharacter(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos, m_npc);
}

// OFFSET: 0x00565A90
// FUNCTION: fn_07381
void CNPCUpdater::RemoveSectionMgr()
{
	m_npc->m_mapRes->RemoveCharacter(m_npc);
}

// OFFSET: 0x005645C5
// FUNCTION: fn_07362
CNPC* CNPCUpdater::GetNeighborFriendNpc(int range, unsigned long state)
{
	NEIGHBORHOOD_SECTION result;
	if (state == 7 && m_npc->m_neighborCache.GetNum() == 0)
		return NULL;
	int xPos = m_npc->m_pathInfo.m_moveInfo.xPos;
	int yPos = m_npc->m_pathInfo.m_moveInfo.yPos;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_npc->m_mapRes->GetNeighborhoodSections(xPos, yPos, range, &result);
	for (int k = 0; k < 4; k++)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			// 0x5645c5: the object, not its ID
			CNPC* npc = (CNPC*)*it;
			if (npc != NULL && npc->GetType() == NPC_MOB_TYPE && npc != m_npc
				&& npc->m_characterInfo.job == m_npc->m_characterInfo.job
				&& npc->m_currentState == state && IsMyArea(npc, range))
				return npc;
		}
	}
	return NULL;
}

// OFFSET: 0x005641F9
// FUNCTION: fn_07360
CPC* CNPCUpdater::GetNearestPcMoreThanEnemy(int length, int curEnemyAID)
{
	int x = m_npc->m_pathInfo.m_moveInfo.xPos;
	int y = m_npc->m_pathInfo.m_moveInfo.yPos;
	std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* const cache = *it;
		if (curEnemyAID == cache->AID)
			continue;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc != NULL && pc->m_characterTimeInfo.connectedTime == cache->ConnectedTime
			&& pc->m_pcClientUpdater.IsSendable())
		{
#undef cache
			if (pc->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel)
				== 0)
			{
				int curXPos = 0;
				int curYPos = 0;
				pc->GetParameterValue(VAR_CURXPOS, curXPos);
				pc->GetParameterValue(VAR_CURYPOS, curYPos);
				if (abs(y - curYPos) + abs(x - curXPos) < length)
					return pc;
			}
		}
	}
	return NULL;
}

// OFFSET: 0x00564CCF
// FUNCTION: fn_07368
unsigned long CNPCUpdater::GetNeighborPcNumber(int range)
{
	unsigned long iResult = 0;
	std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* const cache = *it;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc != NULL && pc->m_characterTimeInfo.connectedTime == cache->ConnectedTime
			&& pc->m_pcClientUpdater.IsSendable())
		{
#undef cache
			if (pc->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, 0) == 0
				&& m_npc->m_npcUpdater.IsMyArea(pc, range))
				iResult++;
		}
	}
	return iResult;
}

struct ServerRandomIndex  // CRandomPred in the exe
{
	int operator()(int in_Count) const { return (unsigned int)GetServerRandom(0, 20000) % in_Count; }
};

// OFFSET: 0x00564774
// FUNCTION: fn_07364
CCharacter* CNPCUpdater::GetNeighborEnemyOfCreator(int range)
{
	if (m_npc->GetMyCreatorPCAID() == 0)
		return NULL;
	CCharacter* creator = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->GetMyCreatorPCAID());
	if (creator == NULL || creator->GetState() == CHARACTER_STATE_DEAD || m_npc->m_mapRes == NULL)
		return NULL;

	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_npc->m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_npc->m_pathInfo.m_moveInfo.xPos,
		m_npc->m_pathInfo.m_moveInfo.yPos, range, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* const section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL)
				continue;
			const unsigned long accountID = ch->GetAccountID();
			if (accountID == m_npc->GetMyCreatorPCAID() || creator->IsTarget(ch, 0) == 0)
				continue;
			if (ch->GetType() == NPC_MOB_TYPE)
			{
				if (m_npc == ch)
					continue;
				const unsigned long otherAID = static_cast<CNPC*>(ch)->GetMyCreatorPCAID();
				if (otherAID == m_npc->GetMyCreatorPCAID())
					continue;
				const short attackRange = m_npc->m_characterInfo.attackRange;
				if (!m_npc->IsMyArea(ch, attackRange)
					|| ch->IsAvoidable(0, 0, 0) || !m_npc->IsDirectPath(ch, 0))
					continue;
				CCharacter* otherCreator = CCharacterMgr::GetObj()->FindCharacter(otherAID, PC_TYPE);
				if (otherCreator != NULL && otherCreator->IsTarget(creator, 0) == 0)
					continue;
				int job;
				int value;
				ch->GetParameterValue(VAR_JOB, job);
				if (job == JT_EMPELIUM)
					continue;
				ch->GetParameterValue(VAR_CLASS, value);
				if (value != 4)
					return ch;
			}
			else if (ch->GetType() == PC_TYPE)
			{
				const short attackRange = m_npc->m_characterInfo.attackRange;
				if (m_npc->IsMyArea(ch, attackRange) && !ch->IsAvoidable(0, 0, 0)
					&& m_npc->IsDirectPath(ch, 0))
					return ch;
			}
		}
	}
	return NULL;
}

// OFFSET: 0x00564A67
// FUNCTION: fn_07366
CPC* CNPCUpdater::GetNeighborPc(int range)
{
	if (m_npc->m_neighborCache.GetNum() <= 0)
		return NULL;
	CCharacter* alchemist = NULL;
	unsigned long alchemistAID = m_npc->GetMyCreatorPCAID();
	if (alchemistAID != 0)
	{
		alchemist = CCharacterMgr::GetObj()->FindCharacter(alchemistAID, 0);
		if (alchemist == NULL)
			return NULL;
	}
	std::vector<ClientCache*> cacheList = m_npc->m_neighborCache.GetListPoint();
	std::random_shuffle(cacheList.begin(), cacheList.end(), ServerRandomIndex());
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* const cache = *it;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc == NULL || pc->m_characterTimeInfo.connectedTime != cache->ConnectedTime || pc->IsInitingState() != 0
			|| pc->m_fvarb_HideFromMonster() != 0
			|| pc->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel)
				!= 0
			|| !m_npc->m_npcUpdater.IsMyArea(pc, range))
			continue;
		if (alchemistAID == 0 || alchemist == NULL)
			return pc;
		if (alchemistAID != pc->GetAccountID() && alchemist->IsTarget(pc, 0) != 0)
			return pc;
	}
	return NULL;
}

// OFFSET: 0x00564BB0
// FUNCTION: fn_07367
CPC* CNPCUpdater::GetNeighborPcExceptG(int range)
{
	if (m_npc->m_neighborCache.GetNum() <= 0)
		return NULL;
	if (m_npc->m_mapRes->IsAgit() == true && static_cast<CAgitMapRes*>(m_npc->m_mapRes)->IsPKTime() == 0)
		return NULL;
	std::vector<ClientCache*> cacheList = m_npc->m_neighborCache.GetListPoint();
	std::random_shuffle(cacheList.begin(), cacheList.end(), ServerRandomIndex());
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* const cache = *it;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc != NULL && pc->m_characterTimeInfo.connectedTime == cache->ConnectedTime && pc->IsInitingState() == 0
			&& m_npc->IsSameGuild(pc->m_characterInfo.GuildID) == 0
			&& pc->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel)
				== 0
			&& m_npc->m_npcUpdater.IsMyArea(pc, range))
			return pc;
	}
	return NULL;
}

// OFFSET: 0x00564698
// FUNCTION: fn_07363
CPC* CNPCUpdater::GetNeighborLowerLevelPc(int range, int level)
{
	if (m_npc->m_neighborCache.GetNum() <= 0)
		return NULL;
	std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* const cache = *it;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc == NULL)
			continue;
		if (pc->m_characterTimeInfo.connectedTime != cache->ConnectedTime)
			continue;
		if (!pc->m_pcClientUpdater.IsSendable())
			continue;
		int otherLevel = 0;
		pc->GetParameterValue(VAR_CLEVEL, otherLevel);
		if (otherLevel + level < m_npc->m_characterInfo.clevel
			&& pc->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, m_npc->m_characterInfo.clevel)
				== 0
			&& m_npc->m_npcUpdater.IsMyArea(pc, range))
			return pc;
	}
	return NULL;
}

// OFFSET: 0x00564EA9
// FUNCTION: fn_07370
CPC* CNPCUpdater::GetTouchedPC(int in_xRange, int in_yRange) const
{
	if (m_npc->m_characterInfo.job != JT_HIDDEN_WARP_NPC && in_xRange == 0 && in_yRange == 0)  // 0x564ea9
		return NULL;
	if (m_npc->m_neighborCache.GetNum() <= 0)
		return NULL;
	std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		ClientCache* cache = *it;
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex(cache->AID, 0);
		if (pc != NULL && pc->m_characterTimeInfo.connectedTime == cache->ConnectedTime
			&& pc->m_pcClientUpdater.IsSendable()
			&& pc->IsAvoidableImpl(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class, false) == false
			&& m_npc->m_npcUpdater.IsMyArea(pc, in_xRange, in_yRange))
			return pc;
	}
	return NULL;
}

// OFFSET: 0x005642FE
// FUNCTION: fn_07361
CCharacter* CNPCUpdater::GetNeighborEnemy(int range)
{
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_npc->m_mapRes->GetNeighborhoodSections(m_npc->m_pathInfo.m_moveInfo.xPos,
		m_npc->m_pathInfo.m_moveInfo.yPos, range, &result);
	unsigned long alchemistAID = m_npc->GetMyCreatorPCAID();
	CCharacter* alchemist = NULL;
	if (alchemistAID != 0)
		alchemist = CCharacterMgr::GetObj()->FindCharacter(alchemistAID, 0);
	int count = 0;
	for (int k = 0; k < 4; ++k)
	{
		if (count >= 30)
			break;
		std::vector<CCharacter*>* const section = result.section[k];
		if (section == NULL)
			continue;
		std::vector<CCharacter*>::iterator it = section->begin();
		std::vector<CCharacter*>::iterator end = section->end();
		for (; it != end; ++it)
		{
			if (count >= 30)
				break;
			CCharacter* const ch = *it;
			if (ch == NULL || ch == m_npc)
				continue;
			switch (ch->GetType())
			{
			case PC_TYPE:
			{
				CPC* const pc = static_cast<CPC*>(ch);
				if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 0x13) != 0)
					continue;
				if (!IsMyArea(ch, range))
					continue;
				if (ch->IsInitingState() != 0)
					continue;
				if (ch->m_fvarb_HideFromMonster() != 0)
					continue;
				if (ch->IsAvoidable(m_npc->m_characterInfo.race, m_npc->m_characterInfo._class,
						m_npc->m_characterInfo.clevel) != 0)
					continue;
				if (alchemistAID != 0 && alchemist != NULL)
				{
					if (alchemistAID == ch->GetAccountID())
						continue;
					if (alchemist->IsTarget(ch, 0) == 0)
						continue;
				}
				else if (m_npc->GetType() == NPC_ELEMENTAL_TYPE)
				{
					if (ch->IsTarget(m_npc, 0) == 0)
						continue;
				}
				break;
			}
			case NPC_MOB_TYPE:
			{
				const short job = static_cast<CNPC*>(ch)->m_characterInfo.job;
				if (!((job >= 2042 && job <= 2046) || job == JT_KO_KAGE) && m_npc->GetType() != NPC_ELEMENTAL_TYPE)
					continue;
				if (!IsMyArea(ch, range))
					continue;
				break;
			}
			case NPC_HO_TYPE:
				if (!IsMyArea(ch, range))
					continue;
				break;
			case NPC_MERSOL_TYPE:
			case NPC_ELEMENTAL_TYPE:
			case NPC_ABR_TYPE:
				if (!IsMyArea(ch, range))
					continue;
				if (ch->IsInitingState() != 0)
					continue;
				if (ch->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
					continue;
				break;
			default:
				continue;
			}
			if (ch->GetEffective(EFST_STEALTHFIELD, 0) != 0)
				continue;
			int isEnemy;
			if (m_npc->IsTargetInBattleField(ch, 0, isEnemy) == false)
				chs[count++] = ch;
			else if (isEnemy == 1)
				chs[count++] = ch;
		}
	}
	if (count == 0)
		return NULL;
	return chs[GetServerRandom(0, 20000) % count];
}

// OFFSET: 0x00564197
// FUNCTION: fn_07359
CCharacter* CNPCUpdater::GetMyOwnerEnemy(int range)
{
	CCharacter* owner = CCharacterMgr::GetObj()->FastFindCharacter(m_npc->m_myParentAID);
	if (owner == NULL)
		return NULL;
	unsigned long enemyAID = owner->OnMsg(NULL, NULL, CM_GET_ENEMYAID, 0, 0, 0, MSGpar::CVar());
	CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(enemyAID, 4);
	if (enemy == NULL || !IsMyArea(enemy, range))
		return NULL;
	return enemy;
}

// OFFSET: 0x00563319
// FUNCTION: fn_07349
void CNPCUpdater::AddEnemy(CCharacter* ch, int damage, int attdamage)
{
	switch (ch->GetType())
	{
	case PC_TYPE:
		m_attackerCIDs.insert(static_cast<CPC*>(ch)->GetCharacterID());
		break;
	case NPC_HO_TYPE:
	case NPC_MERSOL_TYPE:
	case NPC_ELEMENTAL_TYPE:
	case NPC_ABR_TYPE:
		{
			CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(static_cast<CNPC*>(ch)->m_myParentAID, 0);
			if (owner == NULL)
				return;
			m_attackerCIDs.insert(static_cast<CPC*>(owner)->GetCharacterID());
			break;
		}
	}
	unsigned long AID = ch->GetAccountID();
	unsigned long GID = ch->OnMsg(NULL, NULL, CM_GET_CHARACTERID, 0, 0, 0, MSGpar::CVar());
	unsigned long GRID = ch->OnMsg(NULL, NULL, CM_GET_GRID_IFEXPSHARE, 0, 0, 0, MSGpar::CVar());
	ATTACK_PC attackPC;
	attackPC.AID = 0;
	attackPC.damage = 0;
	attackPC.attdamage = 0;
	attackPC.GRID = 0;
	attackPC.GID = 0;
	for (std::list<ATTACK_PC>::iterator it = m_attackPC.begin(); it != m_attackPC.end(); ++it)
	{
		if (it->AID == AID && it->GID == GID)
		{
			it->damage += damage;
			it->attdamage += attdamage;
			it->GRID = GRID;
			return;
		}
	}
	if (m_attackPC.size() > 20)
	{
		m_attackPC.pop_front();
		attackPC.AID = AID;
		attackPC.GID = GID;
		attackPC.damage = damage;
		attackPC.attdamage = attdamage;
		attackPC.GRID = GRID;
		m_attackPC.push_back(attackPC);
	}
	else
	{
		attackPC.AID = AID;
		attackPC.GID = GID;
		attackPC.damage = damage;
		attackPC.attdamage = attdamage;
		attackPC.GRID = GRID;
		m_attackPC.push_back(attackPC);
	}
}

// health state bits: 0x1 poison, 0x40 bleeding, 0x80 deadly poison
// OFFSET: 0x0056393E
// FUNCTION: fn_07353
void CNPCUpdater::CheckState()
{
	unsigned long curTime = timeGetTime();
	if (m_npc->GetEffective(EFST_BERSERK, 0) > 0 && m_npc->GetState() != CHARACTER_STATE_DEAD)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 10000)
		{
			if (m_npc->m_characterInfo.hp > 100)
			{
				m_npc->UpdateParameterValue(VAR_HP, m_npc->GetMaxHP() * -5 / 100);
				m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
				if (m_npc->m_characterInfo.hp < 100)
				{
					m_npc->UpdateParameterValue(VAR_HP, 100 - m_npc->m_characterInfo.hp);
					m_npc->ResetEffective(EFST_BERSERK, 0);
					m_npc->SetEffective(EFST_BERSERK, 300000, -1, 0, 0, 0);
				}
			}
			else
			{
				m_npc->ResetEffective(EFST_BERSERK, 0);
				m_npc->SetEffective(EFST_BERSERK, 300000, -1, 0, 0, 0);
			}
		}
	}
	else if ((m_npc->GetHealthState() & HEALTHSTATE_POISON) && m_npc->GetEffective(EFST_SLOWPOISON, 0) == 0)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 1000)
		{
			m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
			if (m_npc->m_characterInfo.hp > m_npc->m_characterInfo.maxhp * 25 / 100)
				m_npc->UpdateParameterValue(VAR_HP, (__int64)-(m_npc->m_characterInfo.maxhp * AEGIS_F7(0.5) / AEGIS_F7(100.0) + AEGIS_F7(2.0)));
		}
	}
	else if ((m_npc->GetHealthState() & HEALTHSTATE_HEAVYPOISON) && m_npc->GetEffective(EFST_SLOWPOISON, 0) == 0)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 1000)
		{
			m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
			if (m_npc->m_characterInfo.hp > m_npc->m_characterInfo.maxhp * 25 / 100)
				m_npc->UpdateParameterValue(VAR_HP, -4 - m_npc->m_characterInfo.maxhp / 100);
		}
	}
	else if ((m_npc->GetHealthState() & HEALTHSTATE_BLOODING) && m_npc->GetState() != CHARACTER_STATE_DEAD)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 10000)
		{
			m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
			int damage = GetServerRandom(200, 800);
			if (m_npc->m_characterInfo.hp <= damage)
			{
				m_npc->ResetHealthState(0x40);
				m_npc->UpdateParameterValue(VAR_HP, 1 - m_npc->m_characterInfo.hp);
			}
			else
				m_npc->UpdateParameterValue(VAR_HP, -damage);
		}
	}
	else if (m_npc->GetBodyState() == BODYSTATE_STONECURSE && m_npc->GetState() != CHARACTER_STATE_DEAD)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 5000)
		{
			if (m_npc->m_characterInfo.hp > m_npc->m_characterInfo.maxhp * 25 / 100)
				m_npc->UpdateParameterValue(VAR_HP, m_npc->m_characterInfo.maxhp / -100);
			m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
		}
	}
	else if (m_npc->GetEffective(EFST_NOACTION, 0) == 3)
	{
		if (curTime - m_npc->m_characterTimeInfo.HPLastHealTime >= 1000)
		{
			m_npc->m_characterTimeInfo.HPLastHealTime = curTime;
			if (m_npc->m_characterInfo.hp > 3)
				m_npc->UpdateParameterValue(VAR_HP, -3);
			else
				m_npc->UpdateParameterValue(VAR_HP, 1 - m_npc->m_characterInfo.hp);
			SendPacket_ZC_NOTIFY_ACT(m_npc, m_npc->GetAccountID(), m_npc->GetAccountID(), curTime, 0, 0, 3, 1, 0, 0);
		}
	}
	else if (m_npc->GetType() == 9)
		((CNpcMercenary*)m_npc)->ProcAutoHPSPCharge(curTime);

	if (m_npc->m_characterTimeInfo.StrEffectiveTime != 0 && m_npc->m_characterTimeInfo.StrEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_STR, -m_npc->m_characterInfo.StrAmount);
		m_npc->m_characterTimeInfo.StrEffectiveTime = 0;
		m_npc->m_characterInfo.StrAmount = 0;
	}
	if (m_npc->m_characterTimeInfo.AgiEffectiveTime != 0 && m_npc->m_characterTimeInfo.AgiEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_AGI, -m_npc->m_characterInfo.AgiAmount);
		m_npc->m_characterTimeInfo.AgiEffectiveTime = 0;
		m_npc->m_characterInfo.AgiAmount = 0;
	}
	if (m_npc->m_characterTimeInfo.VitEffectiveTime != 0 && m_npc->m_characterTimeInfo.VitEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_VIT, -m_npc->m_characterInfo.VitAmount);
		m_npc->m_characterTimeInfo.VitEffectiveTime = 0;
		m_npc->m_characterInfo.VitAmount = 0;
	}
	if (m_npc->m_characterTimeInfo.IntEffectiveTime != 0 && m_npc->m_characterTimeInfo.IntEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_INT, -m_npc->m_characterInfo.IntAmount);
		m_npc->m_characterTimeInfo.IntEffectiveTime = 0;
		m_npc->m_characterInfo.IntAmount = 0;
	}
	if (m_npc->m_characterTimeInfo.DexEffectiveTime != 0 && m_npc->m_characterTimeInfo.DexEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_DEX, -m_npc->m_characterInfo.DexAmount);
		m_npc->m_characterTimeInfo.DexEffectiveTime = 0;
		m_npc->m_characterInfo.DexAmount = 0;
	}
	if (m_npc->m_characterTimeInfo.LukEffectiveTime != 0 && m_npc->m_characterTimeInfo.LukEffectiveTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_LUK, -m_npc->m_characterInfo.LukAmount);
		m_npc->m_characterTimeInfo.LukEffectiveTime = 0;
		m_npc->m_characterInfo.LukAmount = 0;
	}
	m_npc->CheckSpecialState(curTime);
	m_npc->CheckCondition(curTime);
	m_npc->m_npcSkill.UpdateMillenniumShield();

	// m_effectStateTimeL (+0x45c): effect state -> when it ends
	std::map<int, unsigned long>& effectStateTime = m_npc->m_effectStateTimeL;
	for (std::map<int, unsigned long>::iterator iter = effectStateTime.begin(); iter != effectStateTime.end(); ++iter)
	{
		if (iter->second != 9999 && curTime > iter->second)
		{
			m_npc->ResetEffectState(iter->first);
			break;
		}
	}
	if (m_npc->m_characterPInfo.effectState & EFFECTSTATE_SIGHT)
		m_npc->DetectHidingCharacter(m_npc->m_characterTimeInfo.SightRange, NULL, 0, 0, 0);
	if (m_npc->m_characterTimeInfo.ChangeSpeedTime != 0 && (unsigned long)m_npc->m_characterTimeInfo.ChangeSpeedTime < curTime)
	{
		m_npc->UpdateParameterValue(VAR_CHANGESPEED, 100);  // VAR_CHANGESPEED
		m_npc->UpdateParameterValue(VAR_CHANGESPEEDTIME, 0);  // VAR_CHANGESPEEDTIME
	}
}

namespace {

#pragma pack(push, 1)
struct MVP_EXP_MSG
{
	short PacketType;
	unsigned long exp;
};
struct MVP_ITEM_MSG
{
	short PacketType;
	ITEMID ITID;
};
#pragma pack(pop)

// one entry of the Taekwon mission list in CPCSkill (+0x148, PCSkill.h calls it m_warpInfo): monster and kill count
struct TKMissionEntry
{
	short monster;
	short count;
};

}


// OFFSET: 0x00564F80
// FUNCTION: fn_07371
void CNPCUpdater::GiveExpToPC()
{
	if (m_npc->m_characterInfo.maxhp <= 0)
		return;
	float totaldamage = 0.0f;
	std::list<ATTACK_PC>::iterator it = m_attackPC.begin();
	while (it != m_attackPC.end())
	{
		totaldamage += (float)it->damage;
		CCharacter* pc = CCharacterMgr::GetObj()->FastFindCharacter(it->AID);
		if (pc == NULL)
			it = m_attackPC.erase(it);
		else
		{
			int CH_CharID;
			int CH_MapID;
			int myMapID;
			pc->GetParameterValue(VAR_CHARACTERID, CH_CharID);
			pc->GetParameterValue(VAR_MAPID, CH_MapID);
			m_npc->GetParameterValue(VAR_MAPID, myMapID);
			if (it->GID == CH_CharID && pc->GetState() != CHARACTER_STATE_DEAD && CH_MapID == myMapID)
				++it;
			else
				it = m_attackPC.erase(it);
		}
	}
	int size = __max((int)m_attackPC.size() - 1, 0);
	size = __min(size, 20);
	const float percent = size * 5.0f / 100.0f;
	float leftexp = m_npc->m_characterInfo.exp * percent + m_npc->m_characterInfo.exp;
	float leftjobexp = m_npc->m_characterInfo.jexp * percent + m_npc->m_characterInfo.jexp;
	int plusPercent = m_npc->GetEffective(EFST_EXPUP, 0);  // 0x565090
	if (plusPercent > 0)
	{
		leftexp = (float)(int)(leftexp * (plusPercent / 100.0));
		leftjobexp = (float)(int)(leftjobexp * (plusPercent / 100.0));
	}
	MVPINFO* mvpInfo = GetMVPInfo();
	unsigned long mvpAID = 0;
	if (mvpInfo != NULL)
	{
		mvpAID = GetMVP();
		// 0x565118: without the player there is no MVP share, and all of the exp is given below
		CPC* const mvp = (CPC*)CCharacterMgr::GetObj()->FindCharacter(mvpAID, 0);
		if (mvp != NULL)
		{
		MVP_EXP_MSG expPacket;
		expPacket.PacketType = HEADER_ZC_MVP_GETTING_SPECIAL_EXP;
		expPacket.exp = (unsigned long)(mvpInfo->expPercent / 10000.0f * leftexp);
		leftexp = leftexp - (float)expPacket.exp;
		mvp->ForceSend(sizeof(expPacket), (char*)&expPacket);
		mvp->OnMVPExp(expPacket.exp);
		for (int i = 0; i < 3; i++)
		{
			if (mvpInfo->itemPercent[i] > GetServerRandom(0, 20000) % 10000)
			{
				MVP_ITEM_MSG itemPacket;
				itemPacket.PacketType = HEADER_ZC_MVP_GETTING_ITEM;
				itemPacket.ITID = g_itpMgr.GetITID(mvpInfo->itemName[i]);
				mvp->ForceSend(sizeof(itemPacket), (char*)&itemPacket);
				mvp->OnMVPItem((int)mvpInfo->itemName[i]);
				break;
			}
		}
		UpdateAchievement(mvp, ACHEVENT_GET_MVP, 1);  // 0x565231
		}
	}
	const bool isTomb = m_npc->m_TombInfo.bUse;
	if (isTomb)
	{
		if (mvpAID == 0)
			mvpAID = GetMVP();
		CCharacterMgr::GetObj()->SendMsg(NULL, m_npc, CM_CREATE_MOB_TOMB, mvpAID, 0, 0, MSGpar::CVar());
	}
	for (it = m_attackPC.begin(); it != m_attackPC.end(); ++it)
	{
		float damage = (float)it->damage;
		int exp = (int)(damage / totaldamage * leftexp);  // 0x56527e
		int jobexp = (int)(damage / totaldamage * leftjobexp);
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(it->AID, 0);
		if (pc != NULL)
		{
			if (pc->m_pcSkill.GetSkillLevel(SKID_TK_MISSION, 0) == 1 && pc->m_characterInfo.job == JT_TAEKWON
				&& damage / totaldamage >= 0.5)
			{
				std::deque<TKMissionEntry>& mission = reinterpret_cast<std::deque<TKMissionEntry>&>(pc->m_pcSkill.m_warpInfo);
				const char* name = g_monParameter.GetMonsterName(mission[0].monster);
				if (name != NULL)
				{
					char monA[25];
					char monB[25];
					memcpy_s(monA, 25, name, 24);
					name = g_monParameter.GetMonsterName(m_npc->m_characterInfo.job);
					if (name != NULL)
					{
						memcpy_s(monB, 25, name, 24);
						if (strcmp(monA, monB) == 0)
						{
							if (mission[0].count == 99)
								(*CMakerRankMgr::GetObj()).UpdateMakerRank(pc, TAEKWON_VERSION, 0, pc->m_makerRankPoint);
							mission[0].count++;
							if (mission[0].count > 100)
								mission[0].count = 100;
						}
					}
				}
			}
			if (pc->m_pcSkill.GetSkillLevel(SKID_MB_PETMEMORY, 0) == 1 && damage / totaldamage >= 0.5)
			{
				int pre_exp = exp;
				if (pc->GetMyPetObject() != NULL)
				{
					if (pc->GetEffective(EFST_EXPMEMORY, 0) != 0 && exp < pc->GetEffective(EFST_EXPMEMORY, 0))
						exp = pc->GetEffective(EFST_EXPMEMORY, 0);
					int npcClass;
					m_npc->GetParameterValue(VAR_CLASS, npcClass);
					if (npcClass != 1)
						pc->SetEffective(EFST_EXPMEMORY, 9999, pre_exp, 0, 0, 1);
				}
			}
		}
		if (exp > 0)
		{
			if (it->GRID == 0)
				CCharacterMgr::GetObj()->SendMsg(m_npc, it->AID, CM_ADD_EXP, exp, it->damage, 0, MSGpar::CVar());
			else
				CCharacterMgr::GetObj()->SendMsg(m_npc, it->AID, CM_SHARE_EXP, exp, 0, 0, MSGpar::CVar());
		}
		if (jobexp > 0)
		{
			if (it->GRID == 0)
				CCharacterMgr::GetObj()->SendMsg(m_npc, it->AID, CM_ADD_JOBEXP, jobexp, m_npc->m_pathInfo.m_moveInfo.xPos,
					m_npc->m_pathInfo.m_moveInfo.yPos, MSGpar::CVar());
			else
				CCharacterMgr::GetObj()->SendMsg(m_npc, it->AID, CM_SHARE_JOBEXP, jobexp, 0, 0, MSGpar::CVar());
		}
	}
}

// OFFSET: 0x00564181
// FUNCTION: fn_07358
MVPINFO* CNPCUpdater::GetMVPInfo()
{
	return g_mvpInfo.GetInfo(m_npc->m_characterInfo.job);
}

// OFFSET: 0x005640B6
// FUNCTION: fn_07357
unsigned long CNPCUpdater::GetMVP()
{
	unsigned long result = 0;
	int maxDamage = 0;
	CCharacter* mvp = NULL;
	for (std::list<ATTACK_PC>::iterator it = m_attackPC.begin(); it != m_attackPC.end(); ++it)
	{
		CCharacter* pc = CCharacterMgr::GetObj()->FastFindCharacter(it->AID);
		if (pc == NULL)
			continue;
		int CH_CharID;
		int CH_MapID;
		pc->GetParameterValue(VAR_CHARACTERID, CH_CharID);
		if (it->GID != CH_CharID)
			continue;
		pc->GetParameterValue(VAR_MAPID, CH_MapID);
		if (pc->GetState() != CHARACTER_STATE_DEAD && CH_MapID == m_npc->m_characterInfo.mapID && it->damage + it->attdamage > maxDamage)
		{
			result = it->AID;
			maxDamage = it->damage + it->attdamage;
			mvp = pc;
		}
	}
	if (mvp != NULL && (mvp->GetType() == NPC_HO_TYPE || mvp->GetType() == NPC_MERSOL_TYPE || mvp->GetType() == NPC_ELEMENTAL_TYPE))
		result = ((CNPC*)mvp)->m_myParentAID;
	return result;
}

// OFFSET: 0x00564D7B
// FUNCTION: fn_07369
void CNPCUpdater::GetPickableSortList(SORTED_PCLIST* sortList)
{
	std::vector<TItemRoutingPriority> Container;
	int totalDamage = 0;
	for (std::list<ATTACK_PC>::iterator it = m_attackPC.begin(); it != m_attackPC.end(); ++it)
	{
		totalDamage += it->damage;
		unsigned long AID = it->AID;
		CCharacter* pc = CCharacterMgr::GetObj()->FindCharacter(AID, 1);
		if (pc != NULL && (pc->GetType() == NPC_MERSOL_TYPE || pc->GetType() == NPC_HO_TYPE))
			AID = ((CNPC*)pc)->GetParentAID();
		TItemRoutingPriority TempIRPriority;
		TempIRPriority.AID = AID;
		TempIRPriority.damage = it->damage;
		std::vector<TItemRoutingPriority>::iterator found;
		for (found = Container.begin(); found != Container.end(); ++found)
		{
			if (found->AID == AID)
				break;
		}
		if (found != Container.end())
			found->damage += it->damage;
		else
			Container.push_back(TempIRPriority);
	}
	if (Container.begin() != Container.end())
		Container.begin()->damage += totalDamage * 30 / 100;
	int containerCount = (int)(Container.end() - Container.begin());
	if (containerCount >= 2)
	{
		ItemRoutingComp comp;
		std::partial_sort(Container.begin(), Container.begin() + (containerCount > 3 ? 3 : containerCount),
			Container.end(), comp);
	}
	int i = 0;
	for (std::vector<TItemRoutingPriority>::iterator it = Container.begin(); it != Container.end(); ++it)
	{
		sortList->pc[i].AID = it->AID;
		sortList->pc[i].damage = it->damage;
		if (++i > 2)
			break;
	}
}

// OFFSET: 0x00565AA6
// FUNCTION: fn_07382
void CNPCUpdater::ResetAttackPCList()
{
	m_attackPC.erase(m_attackPC.begin(), m_attackPC.end());
	m_attackerCIDs.clear();
}

// OFFSET: 0x005416E7
// FUNCTION: fn_06790
bool CNPC::IsHPBarShown(CPC* pc)
{
	if (pc == GetMyOwner())
		return false;
	if (GetEffective(EFST_NPC_SHOW_HPBAR, 0) != 0)
		return true;
	if (IsItPossible(MAPPROPERTY_SHOW_HP_BAR) && g_mvpInfo.GetInfo(m_characterInfo.job) == NULL)
	{
		const int CID = pc->GetCharacterID();
		const unsigned long AID = pc->GetAccountID();
		if (m_npcUpdater.IsAttackerCID(AID, CID) == true && IsMyArea(pc, 18) == 1)
			return true;
	}
	return false;
}

// OFFSET: 0x005656CB
// FUNCTION: fn_07377
void CNPCUpdater::NotifyHPBar()
{
	if (m_npc->GetEffective(EFST_NPC_SHOW_HPBAR, 0) == 0 && !m_npc->IsItPossible(MAPPROPERTY_SHOW_HP_BAR))
		return;
	int maxHP = m_npc->m_characterInfo.maxhp < 1 ? 1 : m_npc->m_characterInfo.maxhp;
	int bar = m_npc->m_characterInfo.hp * 20 / maxHP;
	if (m_HPBar == bar)
		return;
#pragma pack(push, 1)
	struct PACKET_ZC_HP_INFO_TINY  // 0xa36, name ours
	{
		short PacketType;
		unsigned long AID;
		char bar;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0xa36;
	packet.AID = m_npc->GetAccountID();
	packet.bar = (char)bar;
	std::vector<ClientCache*>& cacheList = m_npc->m_neighborCache.GetListPoint();
	for (std::vector<ClientCache*>::iterator it = cacheList.begin(); it != cacheList.end(); ++it)
	{
		CPC* pc = CCharacterMgr::GetObj()->FindCharacterByIndex((*it)->AID, 0);
		if (pc != NULL && m_npc->IsHPBarShown(pc) == true)
			pc->Send(sizeof(packet), (char*)&packet);
	}
	m_HPBar = (char)bar;
}

// OFFSET: 0x0056556D
// FUNCTION: fn_07372
int CNPCUpdater::InitPosition(int xPos, int yPos, unsigned char dir)
{
	m_npc->m_pathInfo.InitPosition(xPos, yPos, dir);
	return AddSectionMgr();
}

// OFFSET: 0x0056499D
// FUNCTION: fn_07365
CNPC* CNPCUpdater::GetNeighborNPC(int xRange, int yRange)
{
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	CMapRes* mapRes = InstanceCMapResMgr()->GetMapRes(m_npc->m_characterInfo.mapName);
	if (mapRes == NULL)
		return NULL;
	const int range = max(1, max(xRange, yRange));
	mapRes->GetNeighborhoodSections(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos,
		range, &result);
	for (int k = 0; k < 4; k++)
	{
		std::vector<CCharacter*>* section = result.section[k];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch != NULL && ch != m_npc)
			{
				int type = ch->GetType();
				if (type >= 5 && type <= 8 && IsMyArea(ch, xRange, yRange))
					return (CNPC*)ch;
			}
		}
	}
	return NULL;
}

// OFFSET: 0x00563F80
// FUNCTION: fn_07356
CCharacter* CNPCUpdater::GetEnemy_AttackMyOwer(int range)
{
	NEIGHBORHOOD_SECTION result;
	unsigned long ownerAID = m_npc->GetParentAID();
	if (ownerAID == 0)
	{
		ownerAID = m_npc->GetMyCreatorPCAID();
		if (ownerAID == 0)
			return NULL;
	}
	CCharacter* owner = CCharacterMgr::GetObj()->FastFindCharacter(ownerAID);
	if (owner == NULL)
		return NULL;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_npc->m_mapRes->GetNeighborhoodSections(m_npc->m_pathInfo.m_moveInfo.xPos, m_npc->m_pathInfo.m_moveInfo.yPos,
		range, &result);
	for (int k = 0; k < 4; k++)
	{
		std::vector<CCharacter*>* const section = result.section[k];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch != NULL && ch != owner && ch->IsTarget(owner, 0) != 0 && ch != m_npc && m_npc->IsMyArea(ch, range) != 0
				&& ch->IsAvoidable(0, 0, 0) == 0 && m_npc->IsDirectPath(ch, 0) != 0 && ch->GetType() == NPC_MOB_TYPE)
			{
				CNPC* npc = (CNPC*)ch;
				if ((npc->m_currentState == RUSH_ST || npc->m_currentState == BERSERK_ST)
					&& npc->m_npcStateUpdater.m_npcStateInfo.enemyAID == ownerAID)
					return ch;
			}
		}
	}
	return NULL;
}

// OFFSET: 0x0056579B
// FUNCTION: fn_07378
void CNPCUpdater::NotifyOptionalInfo(CPC* other, int characterState)
{
	std::map<int, EFFECTIVE_INFO>& effectiveList = m_npc->m_effectiveList;
	for (std::map<int, EFFECTIVE_INFO>::iterator iter = effectiveList.begin(); iter != effectiveList.end(); ++iter)
	{
		int EFST = iter->first;
		ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(EFST);
		if (estate != NULL && estate->m_isActorAppearance && iter->second.time > 0 && iter->second.val[0] > 0)
		{
			PACKET_ZC_MSG_STATE_CHANGE3 myPacket;
			myPacket.PacketType = HEADER_ZC_MSG_STATE_CHANGE2;
			myPacket.index = (short)EFST;
			myPacket.remain = 9999;
			myPacket.AID = m_npc->GetAccountID();
			myPacket.state = true;
			myPacket.val1 = iter->second.val[0];
			myPacket.val2 = iter->second.val[1];
			myPacket.val3 = iter->second.val[2];
			other->Send(0x19, (char*)&myPacket);
		}
	}
	EXCEPTION_NotifyOptionalInfo_NotifySpiritsInfo(other, m_npc, characterState);
}


#include "AdvancedDBLog/LogDBWorks.h"

// a boss died: every attacker that is still alive on its map, and who killed it
// OFFSET: 0x00563455
// FUNCTION: fn_07351
void CNPCUpdater::AddBossHuntingLog(unsigned long in_Killer)
{
	int mobClass = 0;
	m_npc->GetParameterValue(VAR_CLASS, mobClass);
	if (mobClass != 1)
		return;

	std::vector<CBOSSMOBhuntingLogDB::ATTACKER> attackers;
	for (std::list<ATTACK_PC>::iterator iter = m_attackPC.begin(); iter != m_attackPC.end(); ++iter)
	{
		CCharacter* character = CCharacterMgr::GetObj()->FastFindCharacter(iter->AID);
		if (character == NULL)
			continue;
		int GID = 0;
		character->GetParameterValue(VAR_CHARACTERID, GID);
		if (GID != (int)iter->GID)
			continue;
		int mapID = 0;
		character->GetParameterValue(VAR_MAPID, mapID);
		if (character->GetState() == CHARACTER_STATE_DEAD || mapID != m_npc->m_characterInfo.mapID)
			continue;

		const int type = character->GetType();
		if (type == PC_TYPE)
		{
			const int AID = iter->AID;
			const int isKiller = in_Killer == iter->AID;
			const int damage = iter->damage + iter->attdamage;
			const int GID = iter->GID;
			attackers.push_back(CBOSSMOBhuntingLogDB::ATTACKER(character->GetType(), AID, GID, damage, isKiller));
		}
		else
		{
			// a homunculus', mercenary's or elemental's owner stands for it
			unsigned long ownerAID = 0;
			int AID = iter->AID;
			int GID = iter->GID;
			if (type == NPC_HO_TYPE || type == NPC_MERSOL_TYPE || type == NPC_ELEMENTAL_TYPE)
				ownerAID = ((CNPC*)character)->GetParentAID();
			CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(ownerAID, 0);
			if (owner != NULL)
			{
				AID = owner->GetAccountID();
				GID = ((CPC*)owner)->GetCharacterID();
			}
			const int isKiller = in_Killer == iter->AID;
			const int damage = iter->damage + iter->attdamage;
			attackers.push_back(CBOSSMOBhuntingLogDB::ATTACKER(character->GetType(), AID, GID, damage, isKiller));
		}
	}

	CLogDBWorkPtr work = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CBOSSMOBhuntingLogDB"));
	CBOSSMOBhuntingLogDB* log = static_cast<CBOSSMOBhuntingLogDB*>(work.get());
	if (log != NULL)
	{
		CMapRes* mapRes = m_npc->GetMapRes();
		const char* mapName = mapRes != NULL ? mapRes->GetName() : "unknown";
		const int job = m_npc->m_characterInfo.job;
		log->SetBossHuntingLog(job, m_npc->GetNamePtr(), mapName, m_npc->m_pathInfo.m_moveInfo.xPos,
			m_npc->m_pathInfo.m_moveInfo.yPos, attackers);
		CAdvancedDBLogMgr::GetObj()->Request(work);
	}
}
