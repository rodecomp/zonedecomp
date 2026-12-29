// constructor, OnMsg, OnDead, Dump, StartPath, IsMovableAround and the percent setters. The rest is still stand-ins in
#include "AegisChanges.h"
#include "GameNames.h"
#include <winsock2.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <list>
#include <map>
#include <new>
#include <set>
#include <string>
#include "PosDir.h"
#include <regex>
#include "NPC.h"
#include "CSummonMonsterOnDeathMgr.h"
#include "CCountSummonMgr.h"
#include "CompareText.h"
#include "PACKET_ZC_NOTIFY_ACT2.h"
#include "ITEM_INFO.h"
#include "UIDGenerator.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "MapRes.h"
#include "SectionMgr.h"
#include "ZoneProcessStuff.h"
#include "NpcSvr.h"
#include "CZNPC2Msg.h"
#include "SKILL_HANDICAP.h"
#include "AMOUNT_INFO.h"
#include "ATTACK_INFO.h"
#include "CharacterMgr.h"
#include "ZoneProcessStuff.h"
#include "CharBuff.h"
#include "RoomMgr.h"
#include "NPCUpdater.h"
#include "ZGuildMgr.h"
#include "AgitMapRes.h"
#include "MSGpar.h"
#include "PCPacketHandlerPackets.h"
#include "PathFinder.h"
#include "ZoneEnums.h"
#include "EStateTypeInfoMgr.h"
#include "EStateTypeInfo.h"
#include "Client/C2StreamObject.h"
#include "MonParameterMgr.h"
#include "FSMMgr.h"
#include "MapResMgr.h"
#include "BattleFieldMapRes.h"
#include "Skill.h"
#include "PartyBookingPacket.h"
#include "ITZMsg.h"
#include "StackDumpLog.h"
#include "Skills/SK_WL_MARSHOFABYSS.h"
#include "PC.h"
#include "NpcHomun.h"
#include "SkillTypeInfoMgr.h"
#include "SkillTypeInfo.h"
#define g_characterMgr (*CCharacterMgr::GetObj())

namespace HELP_HEALTHSTATE
{
std::vector<int> GetMyHealthStateList(const int in_HealthState);  // other unit
}
int GetIndexFromBitFlag(int in_Flag);  // StdAfx.cpp
#include "PACKET_NZ_NEWNPC.h"
#include "NCriticalErrorLog.h"
#include "CInstantVar.h"
#include "fatsovector.h"
#include <algorithm>
#include "CVarLenPacketPtr.h"

extern "C" char* __cdecl _strdate(char*);
extern "C" char* __cdecl _strtime(char*);

// the members that have no name in NPC.h yet
#define NpcDumpCount(p) ((p)->m_dwErrorCount)  // a counter in the base class, wrapped to 0 at 4
  // a counter in the base class, wrapped to 0 at 4


// OFFSET: 0x0053FAB5
// FUNCTION: fn_06737
unsigned long CNPC::GetAccountID()
{
	return m_characterInfo.accountID;
}

// OFFSET: 0x00540A36
// FUNCTION: fn_06767
unsigned long CNPC::GetState()
{
	return m_pathInfo.m_moveInfo.state;
}

// OFFSET: 0x0054097C
// FUNCTION: fn_06765
int CNPC::GetScale()
{
	return m_characterInfo.scale;
}

// OFFSET: 0x004882CB
// FUNCTION: fn_03906
int CNPC::GetEffectState()
{
	return m_characterPInfo.effectState;
}

// OFFSET: 0x005403FB
// FUNCTION: fn_06758
const char* CNPC::GetNamePtr() const
{
	return m_characterInfo.accountName;
}

// OFFSET: 0x0048855A
// FUNCTION: fn_03916
short CNPC::GetHealthState()
{
	return (short)m_characterPInfo.healthState;
}

// OFFSET: 0x00544B4C
// FUNCTION: fn_06844
void CNPC::SetOnShowEFST(int efst)
{
	m_characterInfo.virtue |= efst;
}

// OFFSET: 0x00544B3A
// FUNCTION: fn_06843
void CNPC::SetOffShowEFST(int efst)
{
	m_characterInfo.virtue &= ~efst;
}

// OFFSET: 0x00403837
// FUNCTION: fn_00181
CCharacter* CNPC::GetMyOwner()
{
	return this;
}

// OFFSET: 0x0053FEBA
// FUNCTION: fn_06753
int CNPC::GetModifiedValueByEnemySize(int value)
{
	return value;
}

// OFFSET: 0x0053FD85
// FUNCTION: fn_06743
int CNPC::GetBaseFlee()
{
	return m_characterInfo.clevel + m_characterInfo.Agi + 100;
}

// OFFSET: 0x0053FD98
// FUNCTION: fn_06744
int CNPC::GetBaseHit()
{
	return m_characterInfo.clevel + m_characterInfo.Dex + 150;
}

// OFFSET: 0x0053FE75
// FUNCTION: fn_06750
short CNPC::GetIntValue()
{
	return (short)(m_characterInfo.IntAmount + m_characterInfo.Int);
}

// OFFSET: 0x0053FE93
// FUNCTION: fn_06752
int CNPC::GetMaxHP()
{
	int maxHP = m_characterInfo.maxhp;
	int percent = m_charBuff2.GetParameterValue(VAR_MAXHPPERCENT);
	if (percent != 0)
		maxHP += maxHP * percent / 100;
	return maxHP;
}

// OFFSET: 0x0053FADE
// FUNCTION: fn_06739
int CNPC::GetAttackMotionTime()
{
	return m_characterInfo.attackMT;
}

// OFFSET: 0x0053FD42
// FUNCTION: fn_06741
int CNPC::GetAttackedMotionTime()
{
	return m_characterInfo.attackedMT;
}

// OFFSET: 0x00544DCC
// FUNCTION: fn_06848
void CNPC::SetSpeed(int speed)
{
	m_characterInfo.speed = speed;
}

// OFFSET: 0x00540964
// FUNCTION: fn_06763
unsigned long CNPC::GetRoomID()
{
	return m_characterInfo.roomID;
}

// OFFSET: 0x00544D6B
// FUNCTION: fn_06846
void CNPC::SetRoomID(unsigned long roomID)
{
	m_characterInfo.roomID = roomID;
}

// OFFSET: 0x0054096B
// FUNCTION: fn_06764
int CNPC::GetRoomSize()
{
	return g_roomMgr.GetSize(GetRoomID());
}

// OFFSET: 0x005413BE
// FUNCTION: fn_06780
int CNPC::IsEnable()
{
	return (m_characterPInfo.effectState & EFFECTSTATE_BURROW) != 2;
}

// OFFSET: 0x0053F8BB
// FUNCTION: fn_06733
void CNPC::Enable()
{
	SetEffectState(0);
}

// OFFSET: 0x0053F6A1
// FUNCTION: fn_06729
void CNPC::Disable()
{
	SetEffectState(EFFECTSTATE_BURROW);
}

// OFFSET: 0x00540402
// FUNCTION: fn_06759
unsigned long CNPC::GetNeighborPcNumber(int range)
{
	return m_npcUpdater.GetNeighborPcNumber(range);
}

// OFFSET: 0x00544DDC
// FUNCTION: fn_06849
void CNPC::SetSpellCasting(unsigned short skill)
{
	m_npcSkill.m_spellCastingSKID = skill;
	UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
}

// OFFSET: 0x00541210
// FUNCTION: fn_06774
void CNPC::InitSkill()
{
	m_npcSkill.m_npcJob = m_characterInfo.job;
	m_npcSkill.m_isRebirth = 0;
}

// OFFSET: 0x0053FE23
// FUNCTION: fn_06747
short CNPC::GetCurrentState()
{
	if (m_characterPInfo.bodyState == BODYSTATE_FREEZING)
		return 0x15;
	if (m_characterPInfo.bodyState == BODYSTATE_STONECURSE)
		return 0x16;
	return (short)m_characterPInfo.currentProperty;
}

// OFFSET: 0x00543D8E
// FUNCTION: fn_06834
void CNPC::SetCurrentState(short state)
{
	m_characterPInfo.currentProperty = state;
	MultiCastStateInfo();
}

// OFFSET: 0x0053FE52
// FUNCTION: fn_06749
int CNPC::GetEmblemVersion()
{
	if (m_characterInfo.GuildID <= 0)
		return 0;
	CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild == NULL)
		return 0;
	return guild->GetEmblemVersion();
}

#pragma pack(push, 1)
struct AegisNpcStateChange3
{
	short PacketType;
	unsigned long AID;
	short bodyState;
	short healthState;
	int effectState;
	bool isPKModeON;
};
#pragma pack(pop)


// OFFSET: 0x00541AC1
// FUNCTION: fn_06795
void CNPC::MultiCastStateInfo()
{
	AegisNpcStateChange3 packet;
	packet.PacketType = HEADER_ZC_STATE_CHANGE3;  // HEADER_ZC_STATE_CHANGE3
	packet.AID = GetAccountID();
	packet.bodyState = (short)m_characterPInfo.bodyState;
	packet.healthState = (short)m_characterPInfo.healthState;
	packet.effectState = m_characterPInfo.effectState;
	packet.isPKModeON = false;
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x0053FABC
// FUNCTION: fn_06738
int CNPC::GetAttackFinalDamage(ATTACK_INFO* info)
{
	return GetAttackFinalDamage(info->target, info->plusATTPowerPercent, info->plusATTSuccessPercent, info->SKID,
		info->skillProperty, info->isRangeAttack);
}

// OFFSET: 0x00543CE7
// FUNCTION: fn_06832
void CNPC::SetCampID(char campID)
{
	m_characterInfo.campID = campID;
}

// OFFSET: 0x0053FDD4
// FUNCTION: fn_06746
char CNPC::GetCampID()
{
	if (GetParentAID() == 0)
		return m_characterInfo.campID;
	CCharacter* parent = CCharacterMgr::GetObj()->FindCharacter(GetParentAID(), 4);
	if (parent == NULL)
		return m_characterInfo.campID;
	int type = parent->GetType();
	if (type != PC_TYPE && type != NPC_MOB_TYPE)
		return m_characterInfo.campID;
	return parent->GetCampID();
}

// OFFSET: 0x005413CC
// FUNCTION: fn_06781
int IsEventNpc(unsigned char type)
{
	if (type == PC_TYPE || type == NPC_TYPE || type == ITEM_TYPE || type == SKILL_TYPE || type == UNKNOWN_TYPE || type == NPC_MOB_TYPE || type == 0x21
		|| type == 0x24 || type == 0x2e || type == 0x25)  // 0x5413f1: not 0x26
		return TRUE;

	return FALSE;
}

// OFFSET: 0x00541696
// FUNCTION: fn_06788
int CNPC::IsRightProperty(int property)
{
	return GetCurrentState() % 10 == property;
}

// OFFSET: 0x00540924
// FUNCTION: fn_06762
int CNPC::GetRevivalTerm()
{
	return GetServerRandom(m_characterInfo.RegenMinTime, m_characterInfo.RegenMinTime + m_characterInfo.RegenMaxTime) >= 1000 ? GetServerRandom(m_characterInfo.RegenMinTime, m_characterInfo.RegenMinTime + m_characterInfo.RegenMaxTime) : 1000;
}

// OFFSET: 0x00541678
// FUNCTION: fn_06786
int CNPC::IsMyArea(CCharacter* ch, int range)
{
	return m_npcUpdater.IsMyArea(ch, range);
}

// OFFSET: 0x0054138A
// FUNCTION: fn_06779
int CNPC::IsDamageMotionPossible()
{
	if (m_characterTimeInfo.DamageNoMotionTime == 0)
		return 1;
	if (m_characterTimeInfo.DamageNoMotionTime == 9999 || timeGetTime() < m_characterTimeInfo.DamageNoMotionTime)
		return 0;
	m_characterTimeInfo.DamageNoMotionTime = 0;
	return 1;
}

// OFFSET: 0x00541369
// FUNCTION: fn_06778
int CNPC::IsAvoidable(int race, int _class, int level)
{
	if (GetState() == CHARACTER_STATE_DEAD || (m_characterPInfo.effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_HIDING)))
		return 1;
	return 0;
}

// OFFSET: 0x00541305
// FUNCTION: fn_06777
int CNPC::IsAttackable()
{
	short bodyState = GetBodyState();
	if (bodyState == BODYSTATE_STONECURSE_ING || bodyState == BODYSTATE_FREEZING || bodyState == BODYSTATE_STONECURSE || bodyState == BODYSTATE_SLEEP || bodyState == BODYSTATE_STUN || bodyState == BODYSTATE_IMPRISON)
		return 0;
	if (GetEffective(EFST_NOACTION, 0) != 0)
		return 0;
	if (GetEffective(EFST_DA_SPACE, 0) != 0)
		return FALSE;
	return TRUE;
}

// OFFSET: 0x00543C8D
// FUNCTION: fn_06831
void CNPC::SetBodyState(short state)
{
	if (m_characterPInfo.bodyState == state)
		return;
	ResetBodyStateImpl(m_characterPInfo.bodyState);
	m_characterPInfo.bodyState = state;
	if (state == 0 && m_characterInfo.race == RACETYPE_UNDEAD)
		m_characterPInfo.bodyState = BODYSTATE_UNDEAD;
	SetBodyStateImpl(m_characterPInfo.bodyState);
	MultiCastStateInfo();
}

// OFFSET: 0x00540A3D
// FUNCTION: fn_06768
CCharacter* CNPC::GetTarget()
{
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(m_npcStateUpdater.m_npcStateInfo.enemyAID);
	if (target)
		return target;
	if (m_type != 8 && m_type != 9)
	{
		if (GetParentAID())
			return m_npcUpdater.GetMyOwnerEnemy(9);
		target = m_npcUpdater.GetNeighborEnemy(9);
		if (target)
			return target;
	}
	else
	{
		target = m_npcUpdater.GetMyOwnerEnemy(9);
		if (target)
			return target;
	}
	return NULL;
}

#pragma pack(push, 1)
struct AegisNpcEmotion
{
	short PacketType;
	unsigned long AID;
	unsigned char type;
};
struct AegisNpcClassChange
{
	short PacketType;
	unsigned long AID;
	unsigned char type;
	unsigned long job;
};
#pragma pack(pop)


// OFFSET: 0x005420C9
// FUNCTION: fn_06805
void CNPC::OnEmotion(int in_Type)
{
	AegisNpcEmotion packet;
	packet.PacketType = HEADER_ZC_EMOTION;  // HEADER_ZC_EMOTION
	packet.AID = GetAccountID();
	packet.type = (unsigned char)in_Type;
	MultiCast((char*)&packet, 7);
}

// OFFSET: 0x0053EFBF
// FUNCTION: fn_06722
void CNPC::ChangeSprite(unsigned long in_Job)
{
	AegisNpcClassChange packet;
	packet.PacketType = HEADER_ZC_NPCSPRITE_CHANGE;  // HEADER_ZC_CLASS_CHANGE
	packet.AID = GetAccountID();
	packet.type = 0;
	packet.job = in_Job;
	MultiCast((char*)&packet, 11);
}

// OFFSET: 0x005416B3
// FUNCTION: fn_06789
int CNPC::IsSameGuild(int guildID)
{
	if (m_characterInfo.GuildID == 0)
		return 0;
	if (m_characterInfo.GuildID == guildID)
		return 1;
	CGuild* guild = g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID);
	if (guild == NULL)
		return 0;
	return guild->FindAllyGuild(guildID);
}

// OFFSET: 0x0053FE84
// FUNCTION: fn_06751
ITEMID CNPC::GetLostItem(int in_Percent, CCharacter* const in_cpTaker)
{
	return m_npcStateUpdater.GetLostItem(in_Percent, in_cpTaker);
}

// OFFSET: 0x00543ACE
// FUNCTION: fn_06828
void CNPC::Revival()
{
	if (m_currentState == DEAD_ST)
		m_npcStateUpdater.OnRevival(0);
}

struct AegisNpcChatHeader  // ZC_NOTIFY_CHAT: 0x2c1, length, AID, text colour
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
	unsigned long color;
};


// OFFSET: 0x0053F00B
// FUNCTION: fn_06723
void CNPC::Chat(const char* text, unsigned long flag)
{
	if (text == NULL)
		return;
	char message[0x400];
	char buffer[0x400];
	memset(message, 0, sizeof(message));
	sprintf_s(message, sizeof(message), "%s : %s", m_characterInfo.accountName, text);
	memset(buffer, 0, sizeof(buffer));
	AegisNpcChatHeader header;
	header.PacketType = HEADER_ZC_NPC_CHAT;
	header.PacketLength = (unsigned short)(strlen(message) + 0xd);
	header.AID = GetAccountID();
	header.color = flag;
	memcpy_s(buffer, sizeof(buffer), &header, 0xc);
	memcpy_s(buffer + 0xc, 0x3f4, message, strlen(message) + 1);
	MultiCast(buffer, header.PacketLength);
}

// OFFSET: 0x0049311A
// FUNCTION: fn_04129
void CNPC::OnChangeDEX(int value, int time, int type)
{
	OnChangeStatusAmount(type, VAR_DEX, time, value);
}

// OFFSET: 0x0049314E
// FUNCTION: fn_04131
void CNPC::OnChangeLUK(int value, int time, int type)
{
	OnChangeStatusAmount(type, VAR_LUK, time, value);
}

// OFFSET: 0x004931A8
// FUNCTION: fn_04133
void CNPC::OnChangeSTR(int value, int time, int type)
{
	OnChangeStatusAmount(type, VAR_STR, time, value);
}

// the base build passes `this` in esi and the killer on the stack: logic-checked, not bytes-equal
// OFFSET: 0x0053F6DB
// FUNCTION: fn_06731
void CNPC::Dump(int closeType, int killer)
{
	int errorCount = (int)NpcDumpCount(this);
	if (errorCount >= 4)
		NpcDumpCount(this) = 0;
	FILE* fp = fopen("npc_disappear.txt", "at");
	if (!fp)
		return;
	char buf[0x100];
	memset(buf, 0, sizeof(buf));
	fprintf(fp, "*------------------------------------------------------------*\n");
	fprintf(fp, "date:%s\n", _strdate(buf));
	fprintf(fp, "time:%s\n", _strtime(buf));
	fprintf(fp, "ErrorCount:%d\n", errorCount);
	fprintf(fp, "closeType:%d\n", closeType);
	fprintf(fp, "killer:%d\n", killer);
	fprintf(fp, "NPC information\n");
	m_characterInfo.mapName[15] = 0;
	m_characterInfo.accountName[23] = 0;
	fprintf(fp, "AID:%d\n", GetAccountID());
	fprintf(fp, "Name:%s\n", m_characterInfo.accountName);
	fprintf(fp, "SpriteType:%d\n", m_characterInfo.job);
	fprintf(fp, "MapName:%s\n", m_characterInfo.mapName);
	fprintf(fp, "hp:%d\n", m_characterInfo.hp);
	fprintf(fp, "IsPet:%d\n", GetType() == 7);
	fprintf(fp, "m_npcType:%d\n", m_npcType);
	fprintf(fp, "*------------------------------------------------------------*\n");
	fclose(fp);
}

// OFFSET: 0x00541F5D
// FUNCTION: fn_06804
void CNPC::OnDead(unsigned long killer , int in_unknown1, int in_unknown2)
{
	if (GetType() != 5)
		Dump(0, killer);
	// 0x541f83
	if (CSummonMonsterOnDeathMgr::GetObj()->IsExist(m_characterInfo.job))
	{
		std::vector<CSummonMonsterOnDeathMgr::lcSummon> summons =
			CSummonMonsterOnDeathMgr::GetObj()->Get(m_characterInfo.job);
		for (std::vector<CSummonMonsterOnDeathMgr::lcSummon>::iterator it = summons.begin(); it != summons.end(); ++it)
		{
			for (int i = 1; i <= it->count; ++i)
			{
				CCharacter* monster = AddMonster(it->job, 0, 0);
				if (monster != NULL)
					NotifyUseSkill(SKID_NPC_DEATHSUMMON, monster->GetAccountID(), monster->GetAccountID(), 0, true);
			}
		}
	}
	m_npcStateUpdater.Disappear(1, killer , in_unknown1, in_unknown2);
	// The base sends CM_KILLED to the killer (receiverAID overload), not to the NPC itself.
	CCharacterMgr::GetObj()->SendMsg(this, killer, CM_KILLED, (int)this, 0, 0, MSGpar::CVar());
	m_npcSkill.DestroyPlayingSkill();
	ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
	ResetAllEffectTargets();
	if (killer && m_characterInfo.job == JT_EMPELIUM)
	{
		if (m_mapRes->IsAgit() != true)
			return;  // 0x542085: an emperium outside of a castle isn't counted
		static_cast<CAgitMapRes*>(m_mapRes)->ChangeOwner(killer);
	}
	CCountSummonMgr::GetObj()->MobDead(m_characterInfo.mapID, m_characterInfo.job, m_pathInfo.m_moveInfo.xPos,
		m_pathInfo.m_moveInfo.yPos);  // 0x4234f2
}

void TransformFloatPosCellPos(float in_Pos, int& out_Cell, int& out_Sub);
  // PC.cpp

// StartPath: CPCPacketHandler's move request, for an NPC (CNPCUpdater and OnMove call it)
// OFFSET: 0x00544F38
// FUNCTION: fn_06851
int CNPC::StartPath(PACKET_CZ_REQUEST_MOVE* packet, unsigned long time)
{
	float x;
	float y;
	int dir;
	int destX;
	int destY;
	int destDir;
	DecodePosDir(packet->dest, destX, destY, destDir);
	if (m_mapRes->IsMovableCell(destX, destY) != 0)
	{
		if (m_pathInfo.m_moveInfo.state == 0)
			m_pathInfo.GetPos(GetSpeed(), time, x, y, dir);
		else
		{
			x = (float)m_pathInfo.m_moveInfo.xPos;
			y = (float)m_pathInfo.m_moveInfo.yPos;
		}
		if (m_characterInfo._class == 1 && m_mapRes->IsMovableCell((int)x, (int)y) == 0)
			return 0;
		if (x == (float)destX && y == (float)destY)
			return 0;
		int x0;
		int y0;
		int sx0;
		int sy0;
		TransformFloatPosCellPos(x, x0, sx0);
		TransformFloatPosCellPos(y, y0, sy0);
		const int startX = x0;
		if (GetHealthState() & HEALTHSTATE_CONFUSION)
		{
			destX = startX;
			destY = y0;
			m_mapRes->GetRandomPosByRange(destX, destY, 7, 7, 0);
		}
		int speed = GetSpeed();
		if (m_mapRes->FindPath(time, startX, y0, sx0, sy0, destX, destY, speed, &m_pathInfo) == 0)
			return 0;
		m_pathInfo.m_moveInfo.state = 0;
		m_pathInfo.m_moveInfo.dxPos = destX;
		m_pathInfo.m_moveInfo.LastTime = time;
		m_pathInfo.m_moveInfo.dyPos = destY;
		return 1;
	}
	return 0;
}

// the constructor: the members build in declaration order (the lists and maps by their own constructors), then the
// tomb record, the map and the type are set and the eating-item pool gets its ten entries
// OFFSET: 0x0053DE9B
// FUNCTION: fn_06668
CNPC::CNPC()
{
	m_type = 1;
	m_mapRes = NULL;
	m_nBanTime = 0;
	m_eatingItemMPool.Init(10);
	m_myParentGID = 0;
}

#pragma pack(push, 1)
struct AegisNpcAccountNamePacket
{
	unsigned short PacketType;  // 0x95
	unsigned long AID;
	char name[0x18];
};
struct AegisNpcNamePacketAsb7
{
	unsigned short PacketType;  // 0xadf
	unsigned long AID;
	int overBMP;
	char name[0x18];
	char secondName[0x18];
};
#pragma pack(pop)

// the damage packets (with PACKET_ZC_NOTIFY_ACT2) CNPC::OnMsg hides the damage of (fields it doesn't read as in the client's packets)
#pragma pack(push, 1)
struct NPC_PACKET_ZC_NOTIFY_ACT  // 0x8a
{
	short PacketType;
	unsigned long GID;
	unsigned long targetGID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	short damage;
	short count;
	unsigned char action;
	short leftDamage;
};

struct NPC_PACKET_ZC_NOTIFY_SKILL2  // 0x1de
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	unsigned long targetID;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	int damage;
	short level;
	short count;
	unsigned char action;
};
#pragma pack(pop)


// OFFSET: 0x00542161
// FUNCTION: fn_06808
int CNPC::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
	MSGpar::CVar var)
{
	// logic-checked against the cut (own/NPC.obj 0x9ea-0xfca); the calling conventions are LTCG.
	AegisNpcNamePacketAsb7 namePacket;
	switch (msgID)
	{
	case CM_MAPMOVE:
		OnTeleportCharacter(par1, par2, par3);
		break;
	case CM_REQ_NAME:
	{
		namePacket.PacketType = 0xadf;
		namePacket.AID = GetAccountID();
		namePacket.overBMP = m_characterInfo.overBMP;
		strncpy_s(namePacket.name, sizeof(namePacket.name), m_characterInfo.accountName, _TRUNCATE);
		strncpy_s(namePacket.secondName, sizeof(namePacket.secondName), m_characterInfo.secondName, _TRUNCATE);
		InstanceCCharacterMgr()->SendMsg(receiver, sender, CM_SEND_PACKET, sizeof(namePacket), (int)&namePacket, 0, MSGpar::CVar());
		break;
	}
	case CM_INIT_CACHEINFO_THEPC:
		InitThePCCacheInfo(par1);
		break;
	case CM_NOTIFY_INFOTOSECTION:
		NotifyInfoToSection();
		break;
	case CM_ADD_EXP:
	case CM_SHARE_EXP:
		InstanceCCharacterMgr()->SendMsg(sender, (unsigned long)GetParentAID(), msgID, par1, par2, par3, var);
		break;
	case CM_TOUCHED_SKILLOBJECT:
		// Senders put the AID in par1 and the skill info in par2; the base passes them in that order.
		OnTouchedSkillObject(par1, par2, par3);
		break;
	case CM_MOVE_STOP:
		OnMoveStop(par1, par2, par3, false);
		break;
	case CM_MOVE_STOP_FORCE:
		OnMoveStop(par1, par2, par3, true);
		break;
	case CM_MYMONSTER_DEAD:
		OnMyMonsterDead(par1, par2);
		break;
	case CM_ADD_MYMOB:
		AddMYMob(par1);
		break;
	case CM_DISAPPEAR:
		m_npcStateUpdater.Disappear(par1, 0);
		break;
	case CM_ATTACKSKILL_TOCHARACTER:
	case CM_ATTSKILL_TOCHAR22_1:
	case CM_ATTSKILL_TOCHAR22_2:
		UseSkillToCharacter(par1, par2, par3);
		break;
	case CM_SPATTACKSKILL_TOCHARACTER:
	case CM_SPATTSKILL_TOCHAR22_2:
		SPAttackSkillToCharacter(par1, par2, par3);
		break;
	case CM_OPERATIONSKILL_TOCHARACTER:
	case CM_OPERSKILL_TOCHAR22_1:
	case CM_OPERSKILL_TOCHAR22_2:
		OperationSkillToCharacter(par1, par2, par3);
		break;
	case CM_OPERATIONSKILL_TOSELF:
	case CM_OPERSKILL_TOSELF22_1:
	case CM_OPERSKILL_TOSELF22_2:
		OperationSkillToSelf(par1, par2, par3);
		break;
	case CM_NOTIFY_GROUNDSKILL:
		// base: x and y are the two words of par3 (+0, +4); the level is not used by the callee
		NotifyGroundSkillUsing((unsigned short)par1, (short)par2, (short)*(unsigned short*)par3, (short)*(unsigned short*)((char*)par3 + 8), timeGetTime());
		break;
	case CM_SETEFFECTIVE:
		SetEffective(par1, par2, par3, 0, 0, 0);
		break;
	case CM_RESETEFFECTIVE:
		ResetEffective(par1, 0);
		break;
	case CM_SKILL_GROUNDTYPE:
	case CM_SKILL_GROUNDTYPE22_1:
	case CM_SKILL_GROUNDTYPE22_2:
		OnGroundSkill(par1, par2, par3);
		break;
	case CM_RESET_EFFECTSTATE:
		ResetEffectState(par1);
		break;
	case CM_MODIFY_SKILLCOUNT:
		OnCM_MODIFY_SKILLCOUNT(sender);
		break;
	case CM_SET_ATKPERCENT:
		SetATKPercentInfo(par1, par2, par3);
		break;
	case CM_SET_DEFPERCENT:
		SetDEFPercentInfo(par1, par2, par3);
		break;
	case CM_EMOTION:
		OnEmotion(par1);
		break;
	case CM_CHANGE_SPRITE:
		m_characterInfo.job = (short)par1;
		ChangeSprite(par1);
		break;
	case CM_SEND_DAMAGEPACKET:
	{
		if (IsItPossible(0x1c) == 1)
		{
			short packetType;
			memcpy_s(&packetType, sizeof(packetType), (void*)par2, sizeof(packetType));
			switch (packetType)
			{
			case 0x8a:
			{
				NPC_PACKET_ZC_NOTIFY_ACT packet = { 0 };
				memcpy_s(&packet, sizeof(packet), (void*)par2, par1);
				if (packet.damage != 0)
					packet.damage = -29999;
				MultiCast((char*)&packet, par1);
				return 0;
			}
			case 0x1de:
			{
				NPC_PACKET_ZC_NOTIFY_SKILL2 packet = { 0 };
				memcpy_s(&packet, sizeof(packet), (void*)par2, par1);
				if (packet.damage != 0)
					packet.damage = -29999;
				MultiCast((char*)&packet, par1);
				return 0;
			}
			case 0x2e1:
			{
				PACKET_ZC_NOTIFY_ACT2 packet = { 0 };
				memcpy_s(&packet, sizeof(packet), (void*)par2, par1);
				if (packet.damage != 0)
					packet.damage = -29999;
				MultiCast((char*)&packet, par1);
				return 0;
			}
			default:
				MultiCast((char*)par2, par1);
				break;
			}
		}
		else
			MultiCast((char*)par2, par1);
		break;
	}
	case CM_GET_ENEMYAID:
		return m_npcStateUpdater.m_npcStateInfo.enemyAID;
	case CM_MOVE:
		OnMove((PACKET_CZ_REQUEST_MOVE*)par1);
		break;
	case CM_STOP:
		m_npcUpdater.Stop();
		break;
	case CM_MOVETO_MYOWNER:
		m_npcStateUpdater.OnMoveToMyOwner(par1);
		break;
	case CM_ATTACK_ENEMY:
	{
		CCharacter* ch = InstanceCCharacterMgr()->FastFindCharacter(par1);
		if (ch != 0 && IsRechargeTime())
			return m_npcStateUpdater.RevengeEnemy(ch, 7);
		break;
	}
	case CM_KNOCKBACK:
		OnCM_KNOCKBACK(par1, par2, par3 != 0, false);
		break;
	case CM_KNOCKBACK_FORCE:
		OnCM_KNOCKBACK(par1, par2, par3 != 0, true);
		break;
	case CM_THIRDJOB_SKILL_ATTACK_TOCHARACTER:  // 0x4ef7cd
		UseSkillToCharacter(par1, par2, par3);
		break;
	case CM_SET_EFFECTSTATE:
		SetEffectState(par1);
		break;
	case CM_ADD_SPECIALZONELIST:
		m_specialZoneList.push_back((unsigned long)par1);
		break;
	case CM_DEL_SPECIALZONELIST:
		DelSpecialZoneList();
		break;
	case CM_SET_MDEFPERCENT:
		SetMDEFPercentInfo(par1, par2, par3);
		break;
	case CM_RESET_DEFPERCENT:
		ResetDEFPercentInfo(par1);
		break;
	case CM_RESET_MDEFPERCENT:
		ResetMDEFPercentInfo(par1);
		break;
	case CM_NPC_FORCE_USE_SKILL:
		m_npcSkill.ForceUseSkill((unsigned short)((CMsg*)par1)->par2, (int)((CMsg*)par1)->par3,
			(int)((CMsg*)par1)->par4, (int)((CMsg*)par1)->par5);
		break;
	case CM_PROGRESSBAR:
		NotifyProgress(par1, par2);
		break;
	default:
		return CCharacter::OnMsg(sender, receiver, msgID, par1, par2, par3, var);
	}
	return 0;
}

// IsMovableAround (cut 0x985, logic-checked; the cut takes `this` in eax, an LTCG convention, and does not use the range):
// 1 when all 5x5 cells around the NPC can be walked on, 0 when there is no map.
// OFFSET: 0x0054160F
// FUNCTION: fn_06785
int CNPC::IsMovableAround(int in_Range)
{
	CMapRes* mapRes = m_mapRes;
	if (mapRes == NULL)
		return 0;
	int x = m_pathInfo.m_moveInfo.xPos;  // +0x5d4
	int y = m_pathInfo.m_moveInfo.yPos;  // +0x5d8
	for (int dy = -in_Range; dy <= in_Range; ++dy)
	{
		for (int dx = -in_Range; dx <= in_Range; ++dx)
		{
			if (!m_mapRes->IsMovableCell(m_pathInfo.m_moveInfo.xPos + dx, m_pathInfo.m_moveInfo.yPos + dy))
				return 0;
		}
	}
	return 1;
}

// The timed percent lists (map<int, AMOUNT_INFO> at +0x628 ATK, +0x638 DEF, +0x648 MATK, +0x658 MDEF; the totals are
// m_characterInfo's ATKPercent, DEFPercent, MATKPercent and MDEFPercent). Each checked against the cut (npc65, npc67).
// The base build folded the lists' operator[] into CPCBattle's EFST map's (same 8-byte value).

// SetATKPercentInfo (cut 0x4638): time 9999 means no end; id -2 also sends CM_LUK_CHANGE with -Luk.
// OFFSET: 0x00543AE5
// FUNCTION: fn_06829
void CNPC::SetATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_ATKPercentList.find(in_ID);
	if (iter != m_ATKPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		const int percent = abs(in_Percent);
		if (percent < abs(info.amount))
			return;
		m_characterInfo.ATKPercent -= info.amount;
	}
	if (m_characterInfo.ATKPercent + in_Percent < 0)
		in_Percent = -m_characterInfo.ATKPercent;
	m_characterInfo.ATKPercent += in_Percent;
	unsigned long expire = (in_Time == 9999) ? 9999 : timeGetTime() + in_Time;
	AMOUNT_INFO info;
	info.time = expire;
	info.amount = in_Percent;
	m_ATKPercentList[in_ID] = info;
	UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
	if (in_ID == -2)
		g_characterMgr.SendMsg(this, this, CM_LUK_CHANGE, -m_characterInfo.Luk, expire, 0 , MSGpar::CVar());
}

// ResetATKPercentInfo (cut 0x47b8)
// OFFSET: 0x00542E17
// FUNCTION: fn_06822
void CNPC::ResetATKPercentInfo(int in_ID)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_ATKPercentList.find(in_ID);
	if (iter != m_ATKPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		m_characterInfo.ATKPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
		UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
	}
}

// SetMATKPercentInfo (cut 0x58ab): the base build drops the time argument and always uses 30 s.
// OFFSET: 0x005449E6
// FUNCTION: fn_06841
void CNPC::SetMATKPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_MATKPercentList.find(in_ID);
	if (iter != m_MATKPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		const int percent = abs(in_Percent);
		if (percent < abs(info.amount))
			return;
		m_characterInfo.MATKPercent -= info.amount;
	}
	if (m_characterInfo.MATKPercent + in_Percent < 0)
		in_Percent = -m_characterInfo.MATKPercent;
	m_characterInfo.MATKPercent += in_Percent;
	unsigned long expire = in_Time == 9999 ? 9999 : timeGetTime() + in_Time;  // 0x5449e6 uses the time argument
	AMOUNT_INFO& info = m_MATKPercentList[in_ID];
	info.time = expire;
	info.amount = in_Percent;
}

// SetDEFPercentInfo (cut 0x471e): time 9999 means no end.
// OFFSET: 0x00543DA4
// FUNCTION: fn_06835
void CNPC::SetDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_DEFPercentList.find(in_ID);
	if (iter != m_DEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		const int percent = abs(in_Percent);
		if (percent < abs(info.amount))
			return;
		m_characterInfo.DEFPercent -= info.amount;
	}
	if (m_characterInfo.DEFPercent + in_Percent < 0)
		in_Percent = -m_characterInfo.DEFPercent;
	m_characterInfo.DEFPercent += in_Percent;
	unsigned long expire = (in_Time == 9999) ? 9999 : timeGetTime() + in_Time;
	AMOUNT_INFO& info = m_DEFPercentList[in_ID];
	info.time = expire;
	info.amount = in_Percent;
}

// ResetDEFPercentInfo (cut 0x4804)
// OFFSET: 0x00542E68
// FUNCTION: fn_06823
void CNPC::ResetDEFPercentInfo(int in_ID)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_DEFPercentList.find(in_ID);
	if (iter != m_DEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		m_characterInfo.DEFPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
	}
}

// SetMDEFPercentInfo (cut 0x593c): time 9999 means no end.
// OFFSET: 0x00544A90
// FUNCTION: fn_06842
void CNPC::SetMDEFPercentInfo(int in_ID, unsigned long in_Time, int in_Percent)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_MDEFPercentList.find(in_ID);
	if (iter != m_MDEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		const int percent = abs(in_Percent);
		if (percent < abs(info.amount))
			return;
		m_characterInfo.MDEFPercent -= info.amount;
	}
	if (m_characterInfo.MDEFPercent + in_Percent < 0)
		in_Percent = -m_characterInfo.MDEFPercent;
	m_characterInfo.MDEFPercent += in_Percent;
	unsigned long expire = (in_Time == 9999) ? 9999 : timeGetTime() + in_Time;
	AMOUNT_INFO& info = m_MDEFPercentList[in_ID];
	info.time = expire;
	info.amount = in_Percent;
}

// ResetMDEFPercentInfo (cut 0x59d6)
// OFFSET: 0x00543A8B
// FUNCTION: fn_06827
void CNPC::ResetMDEFPercentInfo(int in_ID)
{
	std::map<int, AMOUNT_INFO>::iterator iter = m_MDEFPercentList.find(in_ID);
	if (iter != m_MDEFPercentList.end())
	{
		AMOUNT_INFO& info = iter->second;
		m_characterInfo.MDEFPercent -= info.amount;
		info.time = 0;
		info.amount = 0;
	}
}



// CClient::Send: inline in Gravity's Client.h; its out-of-line copy for CClient's vftable lands in NPC.obj
// OFFSET: 0x0042B9B6
// FUNCTION: fn_01378
void CClient::Send(int len, const char* buf)
{
	m_asyncStream->Send(len, buf);
}

// GetDexValue: ICF-folded with CNpcHomun::GetDexValue in the base build
// OFFSET: 0x0053FE43
// FUNCTION: fn_06748
short CNPC::GetDexValue()
{
	return (short)(m_characterInfo.Dex + m_characterInfo.DexAmount);
}

// IsSiegeMode: ICF-folded with CCharacter::IsSiegeMode (the map's siege property)
// OFFSET: 0x0048DAA0
// FUNCTION: fn_04054
int CNPC::IsSiegeMode()
{
	return IsItPossible(9);  // MAPPROPERTY_SIEGE
}

// Send: an NPC has no client; ICF-folded with an empty two-argument body
// FOLDED: fn_01349
void CNPC::Send(const int len, char* buf)
{
}

// GetSKLevel: an NPC knows no skill levels; ICF-folded with a one-argument return 0
// FOLDED: fn_00180
int CNPC::GetSKLevel(int skill) const
{
	return 0;
}

// OFFSET: 0x00541B7C
// FUNCTION: fn_06797
void CNPC::NotifyStatusAmount(unsigned short id, int amount)
{
	ApplyStatusAmount(id, amount);
}

// IsMovable: no move while one of the effects that hold a character is on, dead, in a body state that holds, or
// burrowed, or while a move block is set
// OFFSET: 0x005414AF
// FUNCTION: fn_06784
int CNPC::IsMovable()
{
	if (GetEffective(EFST_NOACTION, 0) != 0 || GetEffective(EFST_AUTOCOUNTER, 0) != 0 || GetEffective(EFST_BLADESTOP, 0) != 0 || GetEffective(EFST_STOP, 0) != 0
		|| GetEffective(EFST_KG_KAGEHUMI, 0) != 0 || GetEffective(EFST_SPIDERWEB, 0) != 0 || GetEffective(EFST_DA_SPACE, 0) != 0
		|| GetEffective(EFST_DEATHBOUND, 0) != 0 || GetEffective(EFST_ELECTRICSHOCKER, 0) != 0 || GetEffective(EFST_WUGBITE, 0) != 0
		|| GetEffective(EFST_DISABLEMOVE, 0) != 0)
		return 0;
	if (GetState() == CHARACTER_STATE_DEAD)
		return 0;
	if (GetEffective(EFST_ANKLESNARE, 0) != 0)
		return 0;
	int body = m_characterPInfo.bodyState;
	if (body == 2 || body == 1 || body == 4 || body == 3 || body == 8)
		return 0;
	if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
		return 0;
	if ((int)m_InstantVar(CInstantVar::MOVEBLOCK) > 0)
		return 0;
	if (m_fvarb_MoveBlock())
		return 0;
	return 1;
}

// OFFSET: 0x005420FC
// FUNCTION: fn_06806
int CNPC::OnMove(PACKET_CZ_REQUEST_MOVE* packet)
{
	int movable = IsMovable();
	if (movable == 0)
		return movable;
	return StartPath(packet, timeGetTime());
}

#pragma pack(push, 1)
struct AegisNpcVanish
{
	short PacketType;
	unsigned long AID;
	unsigned char type;
};
struct AegisNpcEffect2
{
	short PacketType;
	unsigned long AID;
	int effectID;
};
struct AegisNpcEffect3
{
	short PacketType;
	unsigned long AID;
	int effectID;
	int numdata;
};
#pragma pack(pop)


// DisappearBossTomb: the tomb leaves the sight of everyone around (vanish type 1)
// OFFSET: 0x0053F6AC
// FUNCTION: fn_06730
void CNPC::DisappearBossTomb()
{
	AegisNpcVanish packet;
	packet.PacketType = HEADER_ZC_NOTIFY_VANISH;
	packet.AID = GetAccountID();
	packet.type = 1;
	MultiCast((char*)&packet, 7 , 25);
}

// OFFSET: 0x0053FD4A
// FUNCTION: fn_06742
short CNPC::GetAvoidPercent_Client()
{
	unsigned short base = (unsigned short)(m_characterInfo.Agi + m_characterInfo.clevel);
	int avoid = base;
	avoid += GetEffective(EFST_HFLI_SPEED, 0);  // EFST_HFLI_SPEED
	avoid += m_charBuff2.GetParameterValue(VAR_BASICAVOIDANCE);  // VAR_BASICAVOIDANCE
	return (short)avoid;
}

// OFFSET: 0x00542957
// FUNCTION: fn_06813
void CNPC::OnShowEffect(int effect)
{
	AegisNpcEffect2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_EFFECT2;
	packet.AID = GetAccountID();
	packet.effectID = effect;
	MultiCast((char*)&packet, 10);
}

// OFFSET: 0x00542909
// FUNCTION: fn_06812
void CNPC::OnShowEffect3(int effect, __int64 numdata)
{
	AegisNpcEffect3 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_EFFECT3;
	packet.AID = GetAccountID();
	packet.effectID = effect;
	packet.numdata = numdata;
	MultiCast((char*)&packet, 14);
}

#pragma pack(push, 1)
struct PACKET_ZC_SHOWSCRIPT
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
};
#pragma pack(pop)


// OnShowScript: the script text over the NPC's head, at most 128 bytes
// OFFSET: 0x0054299F
// FUNCTION: fn_06814
void CNPC::OnShowScript(const char* script)
{
	CVarLenPacketPtr<PACKET_ZC_SHOWSCRIPT, 128> packet;
	packet->PacketType = HEADER_ZC_SHOWSCRIPT;
	packet->AID = GetAccountID();
	unsigned int len = strlen(script) + 1;
	if (len >= 128)
		packet.add((unsigned char*)script, 128);
	else
		packet.add((unsigned char*)script, len);
	packet->PacketLength = packet.size();
	Send(packet->PacketLength, packet);
	MultiCast(packet, packet->PacketLength);
}

// ProcessGroundEffective: a ground effect ends (or, on its own skill, lasts 20 s more) when its skill is gone
// OFFSET: 0x00542C06
// FUNCTION: fn_06819
void CNPC::ProcessGroundEffective(int a, int b, bool c)
{
	if (CCharacterMgr::GetObj()->GetSkill(b, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes) != NULL)
		return;
	if (c)
		UpdateEffectiveTime(a, 20000);
	else
		ResetEffective(a, 0);
}

// IsGroundEffective: the ground skills an NPC stands in; a homunculus or mercenary also feels Sanctuary and
// Volcano... (8, 211)
// OFFSET: 0x00541403
// FUNCTION: fn_06782
bool CNPC::IsGroundEffective(int a, int& b, bool& c)
{
	b = 0;
	c = false;
	int type = GetType();
	if (a == 0x51e)  // 0x541403; the songs 0x47 and 0x4e don't come from the ground any more
		return true;
	if (type == NPC_HO_TYPE || type == NPC_MERSOL_TYPE)
	{
		switch (a)
		{
		case 211:
			b = 538;
			return true;
		case 8:
			b = 92;
			return true;
		}
	}
	return CActor::IsGroundEffective(a, b, c);
}

// OnMoveStop: a monster, homunculus or mercenary stops where it is told, unless the map forbids knockback or it is a
// boss (class 1)
// OFFSET: 0x00542121
// FUNCTION: fn_06807
void CNPC::OnMoveStop(int in_xPos, int in_yPos, int in_dir, bool in_bNotify)
{
	if (GetType() != NPC_MOB_TYPE && GetType() != NPC_HO_TYPE && GetType() != NPC_MERSOL_TYPE)
		return;
	MoveStop(in_xPos, in_yPos, in_dir, in_bNotify);
}

// OFFSET: 0x00541A8B
// FUNCTION: fn_06794
void CNPC::MoveStop(int in_xPos, int in_yPos, int in_dir, bool in_bNotify)
{
	if (IsItPossible(29))  // MAPPROPERTY_DISABLE_KNOCKBACK
		return;
	if (m_characterInfo._class == 1)
		return;
	m_npcUpdater.StopMove((short)in_xPos, (short)in_yPos, in_dir, in_bNotify);
}

// OFFSET: 0x0053F8C6
// FUNCTION: fn_06734
unsigned long CNPC::FindMyMobAID(const char* name)
{
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
	{
		CNPC* mob = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(it->AID, NPC_TYPE);
		if (mob != NULL && strcmp(name, mob->m_characterInfo.accountName) == 0)
			return mob->GetAccountID();
	}
	return (unsigned long)-1;
}

// OFFSET: 0x00540315
// FUNCTION: fn_06756
int CNPC::GetMyMobHP(std::string name)
{
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
	{
		CNPC* mob = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(it->AID, NPC_TYPE);
		if (mob != NULL && name == mob->m_characterInfo.accountName)
		{
			return __max(0, mob->m_characterInfo.hp);
		}
	}
	return 0;
}

// OFFSET: 0x00540392
// FUNCTION: fn_06757
CNPC* CNPC::FindMyMob(std::string name)
{
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
	{
		CNPC* mob = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(it->AID, NPC_TYPE);
		if (mob != NULL && name == mob->m_characterInfo.accountName)
			return mob;
	}
	return NULL;
}

#pragma pack(push, 1)
struct PACKET_ZC_PROGRESS_ACTOR  // 0x9d1
{
	short PacketType;
	unsigned long AID;
	int color;
	int time;
};
#pragma pack(pop)

// OFFSET: 0x00541BE3
// FUNCTION: fn_06800
void CNPC::NotifyProgress(int color, int time)
{
	PACKET_ZC_PROGRESS_ACTOR packet = { 0 };
	packet.PacketType = 0x9d1;
	packet.AID = GetAccountID();
	packet.color = color;
	packet.time = time;
	MultiCast((char*)&packet, sizeof(packet));
}

// OnMsgFromItemServer: an item's handicap state (15) or the attack speed change (17, 18: the same taken away)
// OFFSET: 0x0054276D
// FUNCTION: fn_06809
void CNPC::OnMsgFromItemServer(unsigned long par1, CITZMsg* msg)
{
	switch (msg->m_command)
	{
	case 15:
	{
		const int time = msg->m_statusID == 9999 ? 9999 : msg->m_statusID * 1000;
		switch (msg->m_pad0)
		{
		case 1:
		case 2:
		case 3:
		case 4:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
			SetHandicapState((int)msg->m_pad0, this, msg->m_amount, 0, time, 0, 0);
			break;
		}
		break;
	}
	case 18:
		msg->m_amount = -msg->m_amount;
		// fall through
	case 17:
		if (msg->m_statusID == VAR_PLUSASPDPERCENT)  // VAR_PLUSASPDPERCENT
			UpdateParameterValue((unsigned short)msg->m_statusID, msg->m_amount);
		break;
	}
}

// OnResetMyMob: the summoned monsters disappear with their summoner
// OFFSET: 0x005428CD
// FUNCTION: fn_06811
void CNPC::OnResetMyMob()
{
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
		CCharacterMgr::GetObj()->SendMsg(this, it->AID, CM_DISAPPEAR, 1, 0, 0, MSGpar::CVar());
	m_myMobList.clear();
}

// OFFSET: 0x00541B24
// FUNCTION: fn_06796
void CNPC::NotifyInfoToSection()
{
	if (m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 18, &result);
	for (int i = 0; i < 4; ++i)
	{
		if (result.section[i] != NULL)
			m_npcUpdater.UpdateCharacter(result.section[i]);
	}
}

// OFFSET: 0x00542EAB
// FUNCTION: fn_06824
void CNPC::ResetEffectState(int state)
{
	std::map<int, unsigned long>::iterator it = m_effectStateTimeL.find(state);
	if (it != m_effectStateTimeL.end())
		m_effectStateTimeL.erase(it);
	m_characterPInfo.effectState &= ~state;
	switch (state)
	{
	case 2:
		ResetEffective(EFST_HIDING, 0);
		break;
	case 4:
		ResetEffective(EFST_CLOAKING, 0);
		ResetEffective(EFST_CLOAKINGEXCEED, 0);
		break;
	}
	MultiCastStateInfo();
}

// SetEffectState: hide (2) and cloak (4) are refused while Kagehumi holds the user; 0 clears the three state bits and
// their effectives, any other value sets its bit
// OFFSET: 0x00543E4E
// FUNCTION: fn_06836
void CNPC::SetEffectState(int state)
{
	if ((state == 2 || state == 4) && GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
		return;
	if (state == 0)
	{
		m_characterPInfo.effectState &= ~(EFFECTSTATE_SIGHT | EFFECTSTATE_BURROW | EFFECTSTATE_HIDING);
		ResetEffective(EFST_HIDING, 0);
		ResetEffective(EFST_CLOAKING, 0);
		ResetEffective(EFST_CLOAKINGEXCEED, 0);
	}
	else
		m_characterPInfo.effectState |= state;
	MultiCastStateInfo();
}

// SetEffectStateTimeInfo: the end time is now plus the duration, unless the duration is the 9999 marker; then the
// state's slot is told
// OFFSET: 0x00543ECC
// FUNCTION: fn_06837
void CNPC::SetEffectStateTimeInfo(unsigned long time, int state)
{
	unsigned long end = (time != 9999) ? timeGetTime() + time : 9999;
	m_effectStateTimeL[state] = end;
	SetEffectState(state);
}

// GetSpeed: siege mode is 1000; the speed potion's percent, then the defender's floor of 200, then a timed change
// OFFSET: 0x00540983
// FUNCTION: fn_06766
int CNPC::GetSpeed()
{
	if (GetEffective(EFST_SIEGEMODE, 0) != 0)
		return 1000;
	int speed = m_characterInfo.speed;
	int result = speed;
	if (m_characterTimeInfo.SpeedMount != 100)
		result = (int)((float)m_characterTimeInfo.SpeedMount / 100.0 * (float)speed);
	if (GetEffective(EFST_DEFENDER, 0) != 0 && result < 200)
		result = 200;
	if (m_characterTimeInfo.ChangeSpeedTime != 0 && m_characterTimeInfo.ChangeSpeed != 0)
		result = (int)(result * AEGIS_F7(100.0) / m_characterTimeInfo.ChangeSpeed);
	return result;
}

// SetHealthState: 0 clears them all (and the poison's DEF drop); heavy poison takes 10% HP and, like poison, the DEF;
// blindness narrows the sights to 1; a curse slows
// OFFSET: 0x00544935
// FUNCTION: fn_06840
void CNPC::SetHealthState(short state)
{
	if (state == 0)
	{
		if (m_characterPInfo.healthState & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON))
			ResetDEFPercentInfo(-1);
		m_characterPInfo.healthState = 0;
	}
	else
	{
		m_characterPInfo.healthState |= state;
		switch (state)
		{
		case 0x80:
			UpdateParameterValue(VAR_HP, m_characterInfo.maxhp * -10 / 100);
			// fall through
		case 1:
			SetDEFPercentInfo(-1, 30000 - m_characterInfo.Vit * 30000 / 100, -25);
			break;
		case 0x10:
			m_characterInfo.attackSight = 1;
			m_characterInfo.expelSight = 1;
			break;
		case 2:
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			break;
		}
	}
	MultiCastStateInfo();
}

// a monster never hunts itself
// OFFSET: 0x00544915
// FUNCTION: fn_06839
void CNPC::SetEnemyAID(unsigned long in_AID)
{
	if (in_AID == GetAccountID())
		in_AID = 0;
	m_npcStateUpdater.m_npcStateInfo.enemyAID = in_AID;
}

// OFFSET: 0x005439BC
// FUNCTION: fn_06826
void CNPC::ResetHealthState(short state)
{
	m_characterPInfo.healthState &= ~(int)state;
	std::vector<int> list = HELP_HEALTHSTATE::GetMyHealthStateList(state);
	for (std::vector<int>::iterator it = list.begin(); it != list.end(); ++it)
	{
		int index = GetIndexFromBitFlag(*it);
		m_HealthStateTime[index][0] = 0;
		m_HealthStateTime[index][1] = 0;
	}
	switch (state)
	{
	case 0x10:
		m_characterInfo.attackSight = m_characterInfo.srcAttackSight;
		m_characterInfo.expelSight = m_characterInfo.srcExpelSight;
		break;
	case 1:
		ResetDEFPercentInfo(-1);
		break;
	case 2:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		ResetStatusAmount(0, 0x12);  // 0x543a5a
		break;
	case 0x40:
		ResetEffective(EFST_BLOODING, 0);  // EFST_BLOODING
		break;
	}
	MultiCastStateInfo();
}

// CheckCondition: the body and health states whose time is up start (the delayed ones) or end
// OFFSET: 0x0053F30A
// FUNCTION: fn_06725
void CNPC::CheckCondition(unsigned long time)
{
	if (m_BodyStateTime[0] != 0 && time > m_BodyStateTime[0])
	{
		SetBodyState((short)m_BodyStateValue);
		m_BodyStateTime[0] = 0;
	}
	unsigned long end = m_BodyStateTime[1];
	if (end != 0 && end != 9999 && time > end)
	{
		m_BodyStateTime[1] = 0;
		m_BodyStateTime[2] = 0;
		m_BodyStateValue = 0;
		SetBodyState(BODYSTATE_NORMAL);
		SetCurrentFSMState(0);
	}
	for (int i = 0; i < 9; ++i)
	{
		if (m_HealthStateTime[i][0] != 0 && time > m_HealthStateTime[i][0])
		{
			SetHealthState((short)m_HealthStateValue[i]);
			m_HealthStateTime[i][0] = 0;
		}
		if (m_HealthStateTime[i][1] != 0 && m_HealthStateTime[i][1] != 9999 && time > m_HealthStateTime[i][1])
		{
			ResetHealthState((short)(1 << i));
			m_HealthStateTime[i][1] = 0;
		}
	}
}

// SetCurrentFSMState: an NPC without a place to stand cannot go idle (the others log it, kept waiting to be placed: 11); idle
// forgets the enemy and leaves siege mode
// OFFSET: 0x00543CF7
// FUNCTION: fn_06833
void CNPC::SetCurrentFSMState(unsigned long state)
{
	if (state == m_currentState)
		return;
	m_asDelta = 0;
	if (!m_npcUpdater.IsValid() && state == 0 && m_pathInfo.m_moveInfo.state == 5)
	{
		m_currentState = DEAD_ST;
		return;
	}
	if (state == 11)
	{
		m_pathInfo.m_moveInfo.state = 5;
	}
	else if (state == 0)
	{
		SetEnemyAID(0);
		m_npcStateUpdater.m_npcStateInfo.waitStartTime = timeGetTime();
		if (GetEffective(EFST_SIEGEMODE, 0) != 0)
			ResetEffective(EFST_SIEGEMODE, 0);
	}
	m_currentState = state;
}

// OFFSET: 0x00544DF9
// FUNCTION: fn_06850
int CNPC::SpawnMyMob(unsigned long job)
{
	if (GetType() == NPC_PET_TYPE)  // 0x544e13
		return 0;
	MONSPAWN_SETINFO* info = g_monParameter.GetMonSpawnInfo(job);
	if (info == NULL)
		return 0;
	const char* name = g_monParameter.GetMonsterName(info->spriteType);
	if (name == NULL)
		return 0;
	PACKET_NZ_NEWNPC packet = { 0 };
	packet.NAID = 0;
	packet.xSize = 0;
	packet.ySize = 0;
	packet.force = true;
	packet.direction = 0;
	packet.RegenMinTime = 1;
	packet.RegenMaxTime = 1;
	packet.RegenType = 0;
	for (int i = 0; i < info->count; ++i)
	{
		packet.xPos = (short)m_pathInfo.m_moveInfo.xPos;
		packet.yPos = (short)m_pathInfo.m_moveInfo.yPos;
		packet.spriteType = (short)info->spriteType;
		packet.npcType = (unsigned char)info->npcType;
		memcpy_s(packet.mapName, 16, m_characterInfo.mapName, 16);
		packet.mapName[15] = 0;
		memcpy_s(packet.NPCName, 24, name, 24);
		packet.NPCName[23] = 0;
		CNPC* mob = CCharacterMgr::GetObj()->AddNPC(&packet, GetAccountID(), 0);
		if (mob != NULL && info->npcType == 0x1d)
			mob->SetSpeed(GetSpeed());
	}
	return 1;
}

// InitTimeInfo: the stat, body and health state times cleared; the regeneration clocks start now
// OFFSET: 0x00541241
// FUNCTION: fn_06776
void CNPC::InitTimeInfo()
{
	unsigned long now = timeGetTime();
	memset(&m_characterTimeInfo, 0, sizeof(m_characterTimeInfo));
	m_BodyStateValue = 0;
	m_BodyStateTime[0] = 0;
	m_BodyStateTime[1] = 0;
	m_BodyStateTime[2] = 0;
	m_effectStateTimeL.clear();
	for (int i = 0; i < 9; ++i)
	{
		m_HealthStateTime[i][0] = 0;
		m_HealthStateTime[i][1] = 0;
		m_HealthStateValue[i] = 0;
	}
	m_characterTimeInfo.HPHealVelocity = 2000;
	m_characterTimeInfo.HPLastHealTime = now;
	m_characterTimeInfo.SPLastHealTime = now;
	m_characterTimeInfo.SpeedMount = 100;
	m_invincibleInfo.erase(m_invincibleInfo.begin(), m_invincibleInfo.end());
	m_emoticonTM.Init(now, 2250);
	m_characterTimeInfo.ChangeSpeedTime = 0;
	m_characterTimeInfo.ChangeSpeed = 100;
}

// SetParameter: a monster's (mob, pet, homunculus, mercenary...) values from its MonParameter row; other NPCs get a
// row of zeros at speed 300. A missing row fails, except for a homunculus.
// OFFSET: 0x00544B5C
// FUNCTION: fn_06845
int CNPC::SetParameter()
{
	MONPARAMETER none;
	memset(&none, 0, sizeof(none));
	none.mSpeed = 300;
	MONPARAMETER* par;
	switch (GetType())
	{
	case NPC_MOB_TYPE: case NPC_PET_TYPE:
	case 9: case 10:
	case NPC_ABR_TYPE:
		par = g_monParameter.GetMonParameter(m_characterInfo.job);
		if (par == NULL)
			return 0;
		break;
	case 8:
		par = g_monParameter.GetMonParameter(m_characterInfo.job);
		if (par == NULL)
			par = &none;
		break;
	default:
		par = &none;
		break;
	}
	m_characterInfo.attackRange = (short)par->aRan;
	m_characterInfo.srcAttackSight = (short)par->as;
	m_characterInfo.srcExpelSight = (short)par->es;
	m_characterInfo.attackSight = (short)par->as;
	m_characterInfo.expelSight = (short)par->es;
	m_characterInfo.hp = par->HP;
	m_characterInfo.maxhp = par->HP;
	m_characterInfo.reChargeTime = par->rechargeTime;
	m_characterInfo.attackedMT = (short)par->attackedMT;
	m_characterInfo.attackMT = (short)par->attackMT;
	m_characterInfo.clevel = (short)par->LV;
	m_characterInfo.sp = par->SP;
	m_characterInfo.maxsp = par->SP;
	m_characterInfo.Str = par->str;
	m_characterInfo.Int = par->Int;
	m_characterInfo.Vit = par->vit;
	m_characterInfo.Dex = par->dex;
	m_characterInfo.Agi = par->agi;
	m_characterInfo.Luk = par->luk;
	m_characterInfo.atk1 = par->atk1;
	m_characterInfo.atk2 = par->atk2;
	m_characterInfo.def = (short)par->def;
	m_characterInfo.exp = par->exp;
	m_characterInfo.jexp = par->jexp;
	m_characterInfo.inc = (short)par->inc;
	m_characterInfo.speed = par->mSpeed;
	m_characterInfo.scale = par->scale;
	m_characterInfo._class = par->_class;
	m_characterInfo.race = par->race;
	m_characterInfo.mdef = par->mdef;
	m_characterPInfo.armor = par->property;
	m_characterPInfo.currentProperty = par->property;
	if (par->race == RACETYPE_UNDEAD)
		m_characterPInfo.bodyState = BODYSTATE_UNDEAD;
	m_characterInfo.attr = par->attr;
	return 1;
}

// OFFSET: 0x00541131
// FUNCTION: fn_06773
void CNPC::InitCore()
{
	InitTimeInfo();
	for (std::list<COMMAND_QUEUE>::iterator iter = m_commandQueue.begin(); iter != m_commandQueue.end(); ++iter)
		iter->executionTime = 0;
	m_currentState = IDLE_ST;
	m_dwErrorCount = 0;
	m_isSkilledFromCrucis = 0;
	m_myParentAID = 0;
	m_isFSMDependent = 1;
	m_characterPInfo.bodyState = BODYSTATE_NORMAL;
	m_characterPInfo.armor = 0;
	m_characterPInfo.attack = 0;
	m_characterPInfo.currentProperty = 0;
	m_characterPInfo.healthState = 0;
	m_characterPInfo.effectState = 0;
	m_characterInfo.ATKPercent = 100;
	m_characterInfo.DEFPercent = 100;
	m_characterInfo.MATKPercent = 100;
	m_characterInfo.MDEFPercent = 100;
	m_characterInfo.virtue = 0;
	m_isMagicLocked = 0;
	m_isRangeAttacked = 0;
	m_isRudeAttacked = 0;
	m_attackedSkillID = 0;
	m_asDelta = 0;
	m_statusEffInfo.clear();
	DelSpecialZoneList();
	m_charBuff2.Init(this);
	m_Scheduler.Init();
	m_InstantVar.Init();
}

// OFFSET: 0x00540B8E
// FUNCTION: fn_06770
void CNPC::Init()
{
	CActor::Init();
	m_mapRes = NULL;
	m_npcType = 0xff;
	m_npcUpdater.SetMyOwner(this);
	m_npcUpdater.ResetAttackPCList();
	m_npcStateUpdater.SetMyOwner(this);
	m_npcStateUpdater.Init();
	m_npcSkill.m_npc = this;
	m_npcSkill.Init();
	m_neighborCache.Init();
	m_eatingItemMPool.Reset();
	m_eatingItem.clear();
	m_pathInfo.Reset();
	m_myMobList.clear();
	m_effectiveList.clear();
	m_ATKPercentList.clear();
	m_DEFPercentList.clear();
	m_MATKPercentList.clear();
	m_MDEFPercentList.clear();
	memset(&m_characterInfo, 0, sizeof(m_characterInfo));
	m_characterInfo.IsRegen = 1;
	m_characterInfo.headerDir = 0;
	m_characterInfo.head = 0;
	m_characterInfo.isValid = 0;
	SecureZeroMemory(m_characterInfo.secondName, sizeof(m_characterInfo.secondName));
	m_characterInfo.overBMP = 0;
	m_npcStateUpdater.Reset(timeGetTime());
	m_isDynamic = false;
	m_isDynamicInUse = false;
	InitCore();
}

// 0x544d7b: an empty name changes nothing
// OFFSET: 0x00544D7B
// FUNCTION: fn_06847
void CNPC::SetSecondName(const char* in_name)
{
	if (in_name == NULL)
		return;
	if (std::string(in_name).length() == 0)
		return;
	strncpy_s(m_characterInfo.secondName, sizeof(m_characterInfo.secondName), in_name, _TRUNCATE);
}

// 0x543bc7: takes away what is not a digit and reads the rest as a number.
// Original bug 290: a text without a digit makes std::stoi throw
// OFFSET: 0x00543BC7
// FUNCTION: fn_06830
void CNPC::SetOverBMP(const char* in_number)
{
	if (in_number == NULL)
		return;
	std::string number(in_number);
	if (number.length() > 0)
	{
		std::regex pattern("[^0-9]");
		std::string replacement("");
		number = std::regex_replace(number, pattern, replacement);
		m_characterInfo.overBMP = std::stoi(number);  // 0x543c71: throws when the text has no digit
	}
}

// OFFSET: 0x00541117
// FUNCTION: fn_06772
void CNPC::Reappear()
{
	m_neighborCache.Init();
	m_pathInfo.m_moveInfo.state = 3;
}

// Reset: a monster back to its job's look, name, AI and parameters, waiting to be placed
// OFFSET: 0x00542CC0
// FUNCTION: fn_06821
void CNPC::Reset()
{
	m_npcUpdater.ResetAttackPCList();
	m_npcStateUpdater.Reset(timeGetTime());
	m_npcSkill.Init();
	m_neighborCache.Init();
	m_eatingItemMPool.Reset();
	m_eatingItem.clear();
	m_pathInfo.Reset();
	m_myMobList.clear();
	m_effectiveList.clear();
	m_ATKPercentList.clear();
	m_DEFPercentList.clear();
	m_MATKPercentList.clear();
	m_MDEFPercentList.clear();
	m_characterInfo.StrAmount = 0;
	m_characterInfo.AgiAmount = 0;
	m_characterInfo.VitAmount = 0;
	m_characterInfo.IntAmount = 0;
	m_characterInfo.DexAmount = 0;
	m_characterInfo.LukAmount = 0;
	m_characterInfo.GuildID = 0;
	m_characterInfo.job = m_characterInfo.originalJob;
	const char* name = g_monParameter.GetMonsterName(m_characterInfo.job);
	if (name != NULL)
	{
		memset(m_characterInfo.accountName, 0, sizeof(m_characterInfo.accountName));
		memcpy_s(m_characterInfo.accountName, 24, name, 24);
		m_characterInfo.accountName[23] = 0;
		m_npcType = (unsigned char)g_monParameter.GetMonsterType(m_characterInfo.job);
		m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_npcType));
	}
	InitCore();
	SetParameter();
	RecycleInit();
	SetCurrentFSMState(11);
}

// ApplyStatusAmount: a stat change, never below 0, kept in the stat and its change amount; a mercenary's AGI also
// refreshes its attack speed
static __forceinline void AegisNpcApplyStat(int& stat, short& amount, int& value)
{
	if (value + stat < 0)
		value = -stat;
	const int before = stat;
	amount += (short)value;
	stat = before + value;
}

// OFFSET: 0x0053EE43
// FUNCTION: fn_06721
bool CNPC::ApplyStatusAmount(unsigned short id, int& value)
{
	switch (id)
	{
	case VAR_STR:
		AegisNpcApplyStat(m_characterInfo.Str, m_characterInfo.StrAmount, value);
		return true;
	case VAR_AGI:
		AegisNpcApplyStat(m_characterInfo.Agi, m_characterInfo.AgiAmount, value);
		if (GetType() == NPC_MERSOL_TYPE)
			UpdateParameterValue(VAR_AGI, 0);
		return true;
	case VAR_VIT:
		AegisNpcApplyStat(m_characterInfo.Vit, m_characterInfo.VitAmount, value);
		return true;
	case VAR_INT:
		AegisNpcApplyStat(m_characterInfo.Int, m_characterInfo.IntAmount, value);
		return true;
	case VAR_DEX:
		AegisNpcApplyStat(m_characterInfo.Dex, m_characterInfo.DexAmount, value);
		return true;
	case VAR_LUK:
		AegisNpcApplyStat(m_characterInfo.Luk, m_characterInfo.LukAmount, value);
		return true;
	}
	return false;
}

// OFFSET: 0x0053F3EE
// FUNCTION: fn_06726
void CNPC::CheckSpecialState(unsigned long time)
{
	CActor::ProcessAllEffective();

	for (std::map<int, AMOUNT_INFO>::iterator it = m_ATKPercentList.begin(); it != m_ATKPercentList.end(); )
	{
		if (it->second.time == 0)
		{
			it = m_ATKPercentList.erase(it);
			continue;
		}
		if (it->second.time != 9999 && time > it->second.time)
			ResetATKPercentInfo(it->first);
		++it;
	}

	for (std::map<int, AMOUNT_INFO>::iterator it = m_DEFPercentList.begin(); it != m_DEFPercentList.end(); )
	{
		if (it->second.time == 0)
		{
			it = m_DEFPercentList.erase(it);
			continue;
		}
		if (it->second.time != 9999 && time > it->second.time)
			ResetDEFPercentInfo(it->first);
		++it;
	}

	if (m_emoticonTM.CheckTimeout(time))
	{
		if (GetEffective(EFST_MAGICMUSHROOM, 0))
			OnEmotion(ET_SMILE);
		else if (GetEffective(EFST_OBLIVIONCURSE, 0))
			OnEmotion(ET_QUESTION);
		else if (GetEffective(EFST_SIREN, 0))
			OnEmotion(ET_THROB);
	}

	CActor::ProcessStatusAmount();
}

// OFFSET: 0x0053E735
// FUNCTION: fn_06693
CNPC::~CNPC()
{
}

// OFFSET: 0x0053F97B
// FUNCTION: fn_06736
int CNPC::GetATKHasteVal2()
{
	fatsovector<int> values(20);
	values.push_back(GetEffective(EFST_ATTHASTE_INFINITY, 0));
	values.push_back(GetEffective(EFST_ADRENALINE, 0));
	values.push_back(GetEffective(EFST_TWOHANDQUICKEN, 0));
	values.push_back(GetEffective(EFST_HFLI_FLEET, 0));
	values.push_back(GetEffective(EFST_INVINCIBLE, 0) != 0 ? 70 : 0);
	values.push_back(GetEffective(EFST_ASSASSINCROSS, 0));
	std::map<int, int>& hasteList = m_AspdHastePercentEfstList;
	for (std::map<int, int>::const_iterator it = hasteList.begin(); it != hasteList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	return *std::max_element(values.begin(), values.end());
}

// GetAttackSlowValue: the base build keeps the largest list it has seen (max, .data, 11 at start) to reserve the next one.
// OFFSET: 0x0053FAE6
// FUNCTION: fn_06740
int CNPC::GetAttackSlowValue()
{
	static unsigned int max = 11;
	std::vector<int> values;
	values.reserve(max);
	values.push_back(-GetEffective(EFST_DONTFORGETME, 0));
	values.push_back(GetEffective(EFST_STEELBODY, 0) != 0 ? -25 : 0);
	int value = 0;
	int quagmire = GetEffective(EFST_JOINTBEAT, 0);
	if (quagmire & 2)
		value = -25;
	if (quagmire & 4)
		value -= 10;
	values.push_back(value);
	values.push_back(GetEffective(EFST_SLOWDOWN, 0) != 0 ? -75 : 0);
	values.push_back(-GetEffective(EFST_GRAVITATION, 0));
	values.push_back(-GetEffective(EFST_NPC_HALLUCINATIONWALK_POSTDELAY, 0));  // EFST_NPC_HALLUCINATIONWALK_POSTDELAY
	values.push_back(-GetEffective(EFST_HALLUCINATIONWALK_POSTDELAY, 0));
	values.push_back(GetEffective(EFST_FROSTMISTY, 0) != 0 ? -30 : 0);
	values.push_back(GetEffective(EFST_NPC_ICEEXPLO, 0) != 0 ? -30 : 0);
	values.push_back(-GetEffective(EFST_BODYPAINT, 0));
	values.push_back(-GetEffective(EFST_GROOMY, 1));
	values.push_back(-GetEffective(EFST_GLOOMYDAY, 2));
	std::map<int, int>& slowList = m_AspdSlowPercentEfstList;
	for (std::map<int, int>::const_iterator it = slowList.begin(); it != slowList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	if (values.size() > max)
		max = values.size();
	return *std::min_element(values.begin(), values.end());
}

// OFFSET: 0x00540036
// FUNCTION: fn_06755
int CNPC::GetMoveSlowValue()
{
	std::vector<int> values(15);
	values.push_back(GetEffective(EFST_DEC_AGI, 0) != 0 ? -25 : 0);
	values.push_back(GetEffective(EFST_QUAGMIRE, 0));
	values.push_back(-GetEffective(EFST_DONTFORGETME, 1));
	values.push_back(GetEffective(EFST_NPC_DEFENDER, 0) != 0 ? -100 : 0);
	int value = 0;
	int quagmire = GetEffective(EFST_JOINTBEAT, 0);
	if (quagmire & 1)
		value = -50;
	if (quagmire & 4)
		value -= 30;
	values.push_back(value);
	int healthState = m_characterPInfo.healthState;
	values.push_back(((char)(healthState & HEALTHSTATE_CURSE)) ? -300 : 0);
	values.push_back(GetEffective(EFST_SLOWDOWN, 0) != 0 ? -75 : 0);
	values.push_back(GetEffective(EFST_NJ_SUITON, 0));
	values.push_back(GetEffective(EFST_SWOO, 0));
	values.push_back(-GetEffective(EFST_MOVESLOW_POTION, 0));
	values.push_back(-GetEffective(EFST_HALLUCINATIONWALK_POSTDELAY, 0));
	values.push_back(-GetEffective(EFST_NPC_HALLUCINATIONWALK_POSTDELAY, 0));  // EFST_NPC_HALLUCINATIONWALK_POSTDELAY
	values.push_back(GetEffective(EFST_FROSTMISTY, 0) != 0 ? -70 : 0);
	values.push_back(GetEffective(EFST_NPC_ICEEXPLO, 0) != 0 ? -70 : 0);
	values.push_back(-SK_WL_MARSHOFABYSS::GetMoveSlowPercent(GetEffective(EFST_MARSHOFABYSS, 0)));
	values.push_back(GetEffective(EFST_STOMACHACHE, 0) != 0 ? -50 : 0);
	std::map<int, int>& slowList = m_MspdSlowPercentEfstList;
	for (std::map<int, int>::const_iterator it = slowList.begin(); it != slowList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	values.push_back(-m_fvarm_Move_Speed_DEC_Percent());
	return *std::min_element(values.begin(), values.end());
}

// ASB7 0x53f10e: takes at most five due commands out of the queue, then runs them all
// OFFSET: 0x0053F10E
// FUNCTION: fn_06724
void CNPC::CheckCommandQueue()
{
	std::vector<COMMAND_QUEUE> commands;
	std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin();
	while (it != m_commandQueue.end())
	{
		const COMMAND_QUEUE& command = *it;
		if (command.executionTime == 0)
		{
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
			it = next;
		}
		else if (command.executionTime <= timeGetTime())
		{
			commands.push_back(command);
			if (commands.size() >= 5)
				break;  // the fifth stays in the queue too, as in the exe
			std::list<COMMAND_QUEUE>::iterator next = m_commandQueue.erase(it);
			it = next;
		}
		else
			++it;
	}

	for (std::vector<COMMAND_QUEUE>::iterator command = commands.begin(); command != commands.end(); ++command)
	{
		if (command->commandID == USE_SKILL_IN)
		{
			if (CCharacterMgr::GetObj()->FastFindCharacter(command->par2) != NULL)
				m_npcStateUpdater.ProcessInput(NULL, command->commandID, (int)&*command);
			else
				m_npcSkill.EndUseSkill((unsigned short)command->par1);
		}
		else if (command->commandID == USE_GROUNDSKILL_IN)
			m_npcStateUpdater.ProcessInput(NULL, command->commandID, (int)&*command);
		else if (command->commandID == USE_EFST_IN)
			SetEffective(command->par1, command->par2, command->par3, command->par4, command->par5, 0);
		else if (command->commandID == KNUCKBACKED_IN)
		{
			if (m_mapRes != NULL && m_mapRes->IsMovableCell(command->par2, command->par3))
				CCharacterMgr::GetObj()->SendMsg(this, command->par1, CM_KNOCKBACK, command->par2, command->par3, 1,
					MSGpar::CVar());
		}
		else if (command->commandID == EFFECT_TARGET_ADD_IN)
			AddEffectTarget(command->par1, command->par2);
		else if (command->commandID == EFFECT_TARGET_REMOVE_IN)
			RemoveEffectTarget(command->par1, command->par2);
		else if (command->commandID == EFFECT_RESET_ALL_IN)
			ResetEffective(command->par1, 0);
		else if (command->commandID == EFFECT_RESET_LEAVE_IN)
			ResetEffective(command->par1, 0);
		else if (command->commandID == EFFECT_RESET_MAPMOVE_IN)
			ResetEffective(command->par1, 0);
		else if (command->commandID == EFFECT_RESET_IN)
			ResetEffective(command->par1, 0);
		else
		{
			CCharacter* sender = CCharacterMgr::GetObj()->FastFindCharacter(command->sender);
			if (sender != NULL)
			{
				switch (sender->GetType())
				{
				case PC_TYPE:
				case NPC_MOB_TYPE:
				case NPC_HO_TYPE:
				case NPC_MERSOL_TYPE:
				case NPC_ELEMENTAL_TYPE:
				case NPC_ABR_TYPE:
					m_npcStateUpdater.ProcessInput(sender, command->commandID, (int)&*command);
					break;
				}
			}
		}
	}
}

namespace
{
// OFFSET: 0x0053F860
// FUNCTION: fn_06732
std::pair<int, int> EXCEPTION_IsTarget_CheckHomunOwner(CNPC* in_cpNPC, CCharacter* in_cpTarget, unsigned long in_Flag)
{
	if (in_cpNPC->m_myParentAID != 0)
	{
		CCharacter* owner = CCharacterMgr::GetObj()->FindCharacter(in_cpNPC->m_myParentAID, 1);
		if (owner != NULL && owner->GetType() == NPC_HO_TYPE)
			return std::pair<int, int>(1, owner->IsTarget(in_cpTarget, in_Flag));
	}
	return std::pair<int, int>(0, 0);
}
}
  // namespace

// OFFSET: 0x00541773
// FUNCTION: fn_06791
int CNPC::IsTarget(CCharacter* ch, unsigned long flag)
{
	if (ch == NULL)
		return 0;
	if (m_type != 5 && m_type != 10)
		return 0;

	// 0x541773: a monster with a creator hurts players and what they own only in a siege, on a PK map or in a battle
	// field, and never the creator's group
	if (GetMyCreatorPCAID() != 0)
	{
		switch (ch->GetType())
		{
		case PC_TYPE:
		case NPC_HO_TYPE:
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:
		{
			if (!IsSiegeMode() && !IsItPossible(0) && !IsBattleFieldMode())  // MAPPROPERTY_PK
				return 0;
			CPC* targetPC;
			if (ch->GetType() == PC_TYPE)
				targetPC = static_cast<CPC*>(ch);
			else if (ch->GetType() == NPC_HO_TYPE)
				targetPC = static_cast<CNpcHomun*>(ch)->GetOwner();
			else
				targetPC = static_cast<CPC*>(static_cast<CNPC*>(ch)->GetMyOwner());
			if (targetPC != NULL)
			{
				const unsigned long creatorAID = GetMyCreatorPCAID();
				if (std::find(targetPC->m_groupMember.begin(), targetPC->m_groupMember.end(), creatorAID) != targetPC->m_groupMember.end())
					return 0;
			}
			break;
		}
		}
	}
	if (ch->GetType() == PC_TYPE && m_characterInfo.job == JT_KO_KAGE)
	{
		const unsigned long creatorAID = GetMyCreatorPCAID();
		if (ch->GetAccountID() == creatorAID)
			return 0;
		CCharacter* creator = CCharacterMgr::GetObj()->FindCharacter(creatorAID, 0);
		if (creator != NULL)
			return creator->IsTarget(ch, flag);
	}

	if (GetEffective(EFST_DA_SPACE, 0) != 0)
		return 0;
	if (GetEffective(EFST_MANHOLE, 0) != 0)
		return 0;
	if (ch->GetEffective(EFST_MANHOLE, 0) != 0)
		return 0;
	if (m_characterInfo._class == 2 && m_mapRes->IsAgit() == true && static_cast<CAgitMapRes*>(m_mapRes)->IsPKTime() == 0)
		return 0;  // the siege isn't on
	if ((flag & 8) && ch->GetType() == NPC_MOB_TYPE)
		return 0;

	int isEnemy = 0;
	if (IsTargetInBattleField(ch, flag, isEnemy) == true)
		return isEnemy;
	std::pair<int, int> result = EXCEPTION_IsTarget_CheckHomunOwner(this, ch, flag);
	if (result.first == 1)
		return result.second;
	const int markerAID = ch->GetEffective(EFST_SIREN, 1);
	if ((int)GetAccountID() == markerAID)
		return 0;

	if (!(flag & 4))
	{
		int GDID = 0;
		switch (ch->GetType())
		{
		case PC_TYPE:
			ch->GetParameterValue(VAR_GDID, GDID);
			break;
		case NPC_HO_TYPE:
		{
			CPC* owner = static_cast<CNpcHomun*>(ch)->GetOwner();
			if (owner != NULL)
				owner->GetParameterValue(VAR_GDID, GDID);
			break;
		}
		case NPC_MERSOL_TYPE:
		case NPC_ELEMENTAL_TYPE:
		case NPC_ABR_TYPE:
		{
			if (m_characterInfo.job == JT_EMPELIUM)
				return 0;
			if (m_characterInfo._class == 4)
				return 0;
			CCharacter* owner = static_cast<CNPC*>(ch)->GetMyOwner();
			if (owner != NULL)
				owner->GetParameterValue(VAR_GDID, GDID);
			break;
		}
		}
		if (GDID != 0 && IsSameGuild(GDID))
			return 0;
		if ((flag & 1) && m_characterInfo._class == 1)
			return 0;
	}
	return 1;
}

// OFFSET: 0x00541DBA
// FUNCTION: fn_06803
void CNPC::OnChangeStatusAmount(int in_SKID, unsigned short in_Type, unsigned long in_Time, int in_Amount)
{
	unsigned long endTime = in_Time != 9999 ? timeGetTime() + in_Time : 9999;
	typedef std::map<unsigned short, AmountValue> AMOUNTMAP;
	std::map<int, AMOUNTMAP>::iterator iter = m_statusEffInfo.find(in_SKID);
	if (iter == m_statusEffInfo.end())
	{
		NotifyStatusAmount(in_Type, in_Amount);
		AMOUNTMAP amounts;
		amounts.insert(std::pair<unsigned short, AmountValue>(in_Type, AmountValue(endTime, in_Amount)));
		m_statusEffInfo.insert(std::make_pair(in_SKID, amounts));
		return;
	}

	AMOUNTMAP& amounts = iter->second;
	AMOUNTMAP::iterator found = amounts.find(in_Type);
	if (found == iter->second.end())
	{
		NotifyStatusAmount(in_Type, in_Amount);
		amounts.insert(std::pair<unsigned short, AmountValue>(in_Type, AmountValue(endTime, in_Amount)));
		return;
	}
	if (abs(in_Amount) >= abs(found->second.resetAmount))
	{
		int undo = -found->second.resetAmount;
		ApplyStatusAmount(in_Type, undo);
		NotifyStatusAmount(in_Type, in_Amount);
		found->second.time = endTime;
		found->second.resetAmount = in_Amount;
	}
}

// OFFSET: 0x00542A51
// FUNCTION: fn_06816
void CNPC::OnUseSkill(unsigned short skill, int level, int targetAID, int x, int y)
{
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(targetAID);
	if (target != NULL)
	{
		CSkillTypeInfo* info = g_skillTypeInfoMgr.SearchSkillTypeInfo(skill);
		if (info != NULL
			&& (info->GetType() != SKILLTYPE_TOCHARACTER || (IsMyArea(target, 15) && !target->GetEffective(EFST_STEALTHFIELD, 0)))
			&& !(GetHealthState() & HEALTHSTATE_SILENCE)
			&& IsAttackable()
			&& (!GetEffective(EFST_WUGBITE, 0) || (skill != SKID_TF_HIDING && skill != SKID_AS_CLOAKING)))
		{
			if (info->GetType() == SKILLTYPE_TOCHARACTER)
			{
				if (target->GetEffective(EFST_FOGWALL, 0) != 0 && GetServerRandom(0, 20000) % 100 < 75)
				{
					m_npcSkill.EndUseSkill(skill);
					return;
				}
			}
			ResetEffective(EFST_CURSEDCIRCLE_ATKER, 0);
			ResetEffectOfTargets(EFST_CURSEDCIRCLE_TARGET);
			m_npcSkill.OnUseSkill(skill, level, targetAID, x, y);
			return;
		}
	}
	m_npcSkill.EndUseSkill(skill);
}

// OFFSET: 0x00540411
// FUNCTION: fn_06760
int CNPC::GetParameterValue(unsigned short id, int& value)
{
	switch (id)
	{
	case VAR_CURDIR: value = m_pathInfo.m_moveInfo.dir; break;
	case 188: value = GetMagicAttPower(); break;
	case VAR_CURRENTSTATE: value = GetCurrentState(); break;
	case VAR_STR:
	case VAR_STANDARD_STR: value = m_characterInfo.Str; break;
	case VAR_CLEVEL: value = m_characterInfo.clevel; break;
	case VAR_AGI: value = m_characterInfo.AgiAmount + m_characterInfo.Agi; break;
	case VAR_STANDARD_AGI: value = m_characterInfo.Agi; break;
	case VAR_VIT:
	case VAR_STANDARD_VIT: value = m_characterInfo.Vit; break;
	case VAR_INT:
	case VAR_STANDARD_INT: value = m_characterInfo.Int; break;
	case VAR_DEX:
	case VAR_STANDARD_DEX: value = m_characterInfo.Dex; break;
	case VAR_LUK:
	case VAR_STANDARD_LUK: value = m_characterInfo.Luk; break;
	case VAR_SPEED: value = GetSpeed(); break;
	case VAR_EXP: value = m_characterInfo.exp; break;
	case VAR_HP: value = m_characterInfo.hp; break;
	case VAR_MAXHP: value = GetMaxHP(); break;
	case VAR_SP: value = m_characterInfo.sp; break;
	case VAR_MAXSP: value = GetMaxSP(); break;
	case VAR_POINT: value = m_characterInfo.jobpoint; break;
	case VAR_JOB: value = m_characterInfo.job; break;
	case VAR_SEX: value = m_characterInfo.sex; break;
	case VAR_ATTACKMT: value = GetAttackMotionTime(); break;
	case VAR_ATTACKEDMT: value = GetAttackedMotionTime(); break;
	case VAR_ITEMDEFPOWER: value = GetDefencePoint(); break;
	case VAR_CURXPOS: value = m_pathInfo.m_moveInfo.xPos; break;
	case VAR_CURYPOS: value = m_pathInfo.m_moveInfo.yPos; break;
	case VAR_MAPID: value = m_characterInfo.mapID; break;
	case VAR_STATE: value = m_pathInfo.m_moveInfo.state; break;
	case VAR_MOVEREQTIME: value = m_pathInfo.m_moveInfo.LastTime; break;
	case VAR_BODYSTATE: value = GetBodyState(); break;
	case VAR_HEALTHSTATE: value = GetHealthState(); break;
	case VAR_EFFECTSTATE: value = GetEffectState(); break;
	case VAR_SIGHTRANGE: value = m_characterTimeInfo.SightRange; break;
	case VAR_SIGHTPLUSATTPOWER: value = m_characterTimeInfo.SightplusAttackPower; break;
	case VAR_STRAMOUNT: value = m_characterInfo.StrAmount; break;
	case VAR_AGIAMOUNT: value = m_characterInfo.AgiAmount; break;
	case VAR_VITAMOUNT: value = m_characterInfo.VitAmount; break;
	case VAR_INTAMOUNT: value = m_characterInfo.IntAmount; break;
	case VAR_DEXAMOUNT: value = m_characterInfo.DexAmount; break;
	case VAR_LUKAMOUNT: value = m_characterInfo.LukAmount; break;
	case VAR_SPEEDAMOUNT: value = m_characterTimeInfo.SpeedMount; break;
	case VAR_AVOIDABLESUCCESSPERCENT: value = GetAvoidableSuccessPercent(); break;
	case VAR_STATUSDEFPOWER: value = GetStatusDef(); break;
	case VAR_MAGICITEMDEFPOWER: value = GetItemMagicDef(); break;
	case VAR_MAGICSTATUSDEFPOWER: value = GetStatusMagicDef(); break;
	case VAR_CLASS: value = m_characterInfo._class; break;
	case VAR_ISLUCKY: value = IsLucky(); break;
	case VAR_STORMGUSTCNT: value = m_npcSkill.m_stormGustCnt; break;
	case VAR_MYMOBCOUNT: value = (int)m_myMobList.size(); break;
	case VAR_GDID: value = m_characterInfo.GuildID; break;
	case VAR_NPCXSIZE: value = m_characterInfo.xSize; break;
	case VAR_NPCYSIZE: value = m_characterInfo.ySize; break;
	case VAR_RACE: value = m_characterInfo.race; break;
	case VAR_SCALE: value = m_characterInfo.scale; break;
	case VAR_PROPERTY: value = m_characterPInfo.currentProperty; break;
	case VAR_ARMORPROPERTY: value = m_characterPInfo.armor; break;
	case VAR_ISMAGICIMMUNE:
	{
		value = 0;
		int percent = m_charBuff2.m_immuneMagic.percent;
		if (percent != 0 && GetServerRandom(0, 20000) % 100 < percent)
			value = 1;
		break;
	}
	case VAR_CRITICAL_DEF: value = m_characterInfo.clevel / 15 + 2 * m_characterInfo.Luk; break;
	default:
		value = 0;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0053F922
// FUNCTION: fn_06735
int CNPC::GetATKHasteVal1()
{
	if (GetEffective(EFST_ATTHASTE_POTION3, 0))
		return GetEffective(EFST_ATTHASTE_POTION3, 0);
	if (GetEffective(EFST_ATTHASTE_POTION2, 0))
		return GetEffective(EFST_ATTHASTE_POTION2, 0);
	if (GetEffective(EFST_ATTHASTE_POTION1, 0))
		return GetEffective(EFST_ATTHASTE_POTION1, 0);
	return 0;
}

// OFFSET: 0x0053FEC4
// FUNCTION: fn_06754
int CNPC::GetMoveHasteValue()
{
	if (GetEffective(EFST_MARSHOFABYSS, 0) != 0)
		return 0;
	if (GetEffective(EFST_BANDING_DEFENCE, 0) != 0)
		return 0;

	fatsovector<int> values(30);
	values.push_back(GetEffective(EFST_INC_AGI, 0) != 0 ? 25 : 0);
	values.push_back(GetEffective(EFST_AGIUP, 0) != 0 ? 50 : 0);
	values.push_back(GetEffective(EFST_HLIF_AVOID, 0));
	values.push_back(GetEffective(EFST_INVINCIBLE, 0) != 0 ? 50 : 0);
	values.push_back(GetEffective(EFST_CLOAKINGEXCEED, 2));
	std::map<int, int>& hasteList = m_MspdHastePercentEfstList;
	for (std::map<int, int>::const_iterator it = hasteList.begin(); it != hasteList.end(); ++it)
		values.push_back(GetEffective(it->first, it->second));
	values.push_back(m_fvarm_Move_Speed_INC_Percent());
	return *std::max_element(values.begin(), values.end());
}

// The guardians' and the emperium's base hp, def and mdef (the base build's table$007b2ac8 in NPC.obj's .data, read
// from the cut).
struct AGIT_GUARD_BASE
{
	int hp;
	short def;
	int mdef;
};
static AGIT_GUARD_BASE s_agitGuardBase[4] = {
	{28634, 35, 60},  // 1285
	{30214, 55, 30},  // 1286
	{15670, 35, 0},  // 1287
	{700, 40, 50},  // 1288: the emperium
};

extern int g_empelium_hp;
  // defined in ZoneProcess2nd.cpp (CIL.obj .data in the base build), set from AGIT_EMPLIUM_HP_SETTING

// OnChangeDefense (cut 0x4458): the agit's defense level sets a guardian's or the emperium's max hp, def and mdef;
// in_flag also refills hp. A guardian of a guild with GD_GUARDUP gets its attack bonus.
// OFFSET: 0x00541C3D
// FUNCTION: fn_06801
void CNPC::OnChangeDefense(int in_defense, int in_flag)
{
	int index;
	switch (m_characterInfo.job)
	{
	case JT_ARCHER_GUARDIAN:
		index = 0;
		break;
	case JT_KNIGHT_GUARDIAN:
		index = 1;
		break;
	case JT_SOLDIER_GUARDIAN:
		index = 2;
		break;
	case JT_EMPELIUM:
		index = 3;
		break;
	default:
		return;
	}

	m_characterInfo.maxhp = in_defense * 1000 + s_agitGuardBase[index].hp;
	if (in_flag != 0)
	{
		if (index == 3)
		{
			m_characterInfo.maxhp = in_defense / 5 * 50 + s_agitGuardBase[index].hp;
			m_characterInfo.maxhp *= g_empelium_hp;
		}
		m_characterInfo.hp = m_characterInfo.maxhp;
	}

	if (m_characterInfo._class == 2 && m_characterInfo.GuildID != 0)
	{
		int level = g_ZGuildMgr.GetGuildSkillLevel(m_characterInfo.GuildID, SKID_GD_GUARDUP);
		int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_GUARDUP, SM_GETINFO_SKILL, level, 0, 0 , MSGpar::CVar());
		if (percent != 0)
		{
			SetATKPercentInfo(SKID_GD_GUARDUP, 9999, percent);
			int haste = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_GUARDUP, SM_GETINFO_SKILL1, level, 0, 0 , MSGpar::CVar());
			SetEffective(EFST_ATTHASTE_INFINITY, 9999, haste, 0, 0, 0);
		}
	}

	int bonus = (in_defense + 2) / 3;
	m_characterInfo.def = s_agitGuardBase[index].def + (short)bonus;
	m_characterInfo.mdef = s_agitGuardBase[index].mdef + bonus;
}

#pragma pack(push, 1)
struct PACKET_ZC_CHANGE_GUILD
{
	short PacketType;
	unsigned long AID;
	unsigned long GDID;
	short emblemVersion;
};
#pragma pack(pop)


// OFFSET: 0x00541D7B
// FUNCTION: fn_06802
void CNPC::OnChangeGuildID()
{
	if (m_characterInfo.isValid == 0 || !IsEnable())
		return;
	// 0x541d7b: packet 0xb47; a castle that lost its guild sends nothing
	CZGuildInfo* const guildInfo = static_cast<CZGuildInfo*>(g_ZGuildMgr.SearchGuild(m_characterInfo.GuildID));
	if (guildInfo != NULL)
		guildInfo->NotifyEmblem(this, m_characterInfo.GuildID, guildInfo->GetEmblemVersion());
	return;
	unsigned long guildID = m_characterInfo.GuildID;
	short emblemVersion = 0;
	unsigned long gdid = 0;
	if (guildID != 0)
	{
		CGuild* guild = g_ZGuildMgr.SearchGuild(guildID);
		if (guild != NULL)
		{
			emblemVersion = (short)guild->GetEmblemVersion();
			gdid = guildID;
		}
	}
	PACKET_ZC_CHANGE_GUILD packet;
	packet.PacketType = HEADER_ZC_CHANGE_GUILD;
	packet.AID = GetAccountID();
	packet.GDID = gdid;
	packet.emblemVersion = emblemVersion;
	MultiCast((char*)&packet, sizeof(packet));
}

// OFFSET: 0x005450EE
// FUNCTION: fn_06852
int CNPC::UpdateParameterValue(unsigned short id, PARAMVALUE value)
{
	switch (id)
	{
	case VAR_CLEVEL:
		m_characterInfo.clevel = m_characterInfo.clevel + value < 0 ? 0 : static_cast<short>(m_characterInfo.clevel + value);
		break;
	case VAR_STR:
		m_characterInfo.Str = m_characterInfo.Str + value < 0 ? 0 : static_cast<int>(m_characterInfo.Str + value);
		break;
	case VAR_AGI:
		m_characterInfo.Agi = m_characterInfo.Agi + value < 0 ? 0 : static_cast<int>(m_characterInfo.Agi + value);
		break;
	case VAR_VIT:
		m_characterInfo.Vit = m_characterInfo.Vit + value < 0 ? 0 : static_cast<int>(m_characterInfo.Vit + value);
		break;
	case VAR_INT:
		m_characterInfo.Int = m_characterInfo.Int + value < 0 ? 0 : static_cast<int>(m_characterInfo.Int + value);
		break;
	case VAR_DEX:
		m_characterInfo.Dex = m_characterInfo.Dex + value < 0 ? 0 : static_cast<int>(m_characterInfo.Dex + value);
		break;
	case VAR_LUK:
		m_characterInfo.Luk = m_characterInfo.Luk + value < 0 ? 0 : static_cast<int>(m_characterInfo.Luk + value);
		break;
	case VAR_SPEED:
		m_characterInfo.speed = m_characterInfo.speed + value < 0 ? 0 : static_cast<int>(m_characterInfo.speed + value);
		break;
	case VAR_MAXHP:
		m_characterInfo.maxhp = m_characterInfo.maxhp + value < 0 ? 0 : static_cast<int>(m_characterInfo.maxhp + value);
		UpdateParameterValue(VAR_HP, 0);
		break;
	case VAR_MAXSP:
		UpdateParameterValue(VAR_SP, 0);
		break;
	case VAR_POINT:
		m_characterInfo.jobpoint = m_characterInfo.jobpoint + value < 0 ? 0 : static_cast<int>(m_characterInfo.jobpoint + value);
		break;
	case VAR_EXP:
		m_characterInfo.exp = m_characterInfo.exp + value < 0 ? 0 : static_cast<int>(m_characterInfo.exp + value);
		break;
	case VAR_ASPD:
	{
		MONPARAMETER* mon = g_monParameter.GetMonParameter(m_characterInfo.job);
		if (mon == NULL)
		{
			m_characterInfo.attackMT = 100;
			break;
		}
		int amotion = m_InstantVar(CInstantVar::NPC_SPECIAL_ASPD);
		if (amotion == 0)
			amotion = mon->attackMT;
		int haste = GetAttackSlowValue() + GetATKHasteVal2() + GetATKHasteVal1();
		haste += m_charBuff2.GetParameterValue(VAR_PLUSASPDPERCENT);
		if (GetEffective(EFST_BERSERK, 0) > 0)
			haste += 30;
		amotion += haste * amotion / -100;
		if (GetEffective(EFST_DEFENDER, 0))
			amotion += (5 - GetEffective(EFST_DEFENDER, 0)) * 50;
		if (amotion < 100)
			amotion = 100;
		m_characterInfo.attackMT = (short)amotion;
		break;
	}
	case VAR_SP:
	case 203:
	{
		m_characterInfo.sp = m_characterInfo.sp + value < 0 ? 0 : static_cast<int>(m_characterInfo.sp + value);
		const int maxSP = GetMaxSP();
		if (m_characterInfo.sp > maxSP)
			m_characterInfo.sp = maxSP;
		break;
	}
	case VAR_HP:
	case 202:
	{
		m_characterInfo.hp = m_characterInfo.hp + value < 0 ? 0 : static_cast<int>(m_characterInfo.hp + value);
		const int maxHP = GetMaxHP();
		if (m_characterInfo.hp > maxHP)
			m_characterInfo.hp = maxHP;
		m_npcUpdater.NotifyHPBar();
		break;
	}
	case VAR_JOB:
		break;
	case VAR_CURDIR:
		m_pathInfo.m_moveInfo.dir = (char)value;
		break;
	case VAR_HEAD:
		m_characterInfo.head = (short)value;
		break;
	case VAR_DAMAGENOMOTIONTIME:
		m_characterTimeInfo.DamageNoMotionTime = value;
		break;
	case VAR_BODYSTATE:
		SetBodyState((short)value);
		break;
	case VAR_HEALTHSTATE:
		SetHealthState((short)value);
		break;
	case VAR_RESETHEALTHSTATE:
		ResetHealthState((short)value);
		break;
	case VAR_CURRENTSTATE:
		SetCurrentState((short)value);
		break;
	case VAR_RESETEFFECTIVE:
		ResetEffective(value, 0);
		break;
	case VAR_EFFECTSTATE:
		SetEffectState(value);
		break;
	case VAR_SIGHTRANGE:
		m_characterTimeInfo.SightRange = value;
		break;
	case VAR_SIGHTPLUSATTPOWER:
		m_characterTimeInfo.SightplusAttackPower = value;
		break;
	case VAR_STRAMOUNT:
		m_characterInfo.StrAmount += value;
		break;
	case VAR_AGIAMOUNT:
		m_characterInfo.AgiAmount += value;
		break;
	case VAR_VITAMOUNT:
		m_characterInfo.VitAmount += value;
		break;
	case VAR_INTAMOUNT:
		m_characterInfo.IntAmount += value;
		break;
	case VAR_DEXAMOUNT:
		m_characterInfo.DexAmount += value;
		break;
	case VAR_LUKAMOUNT:
		m_characterInfo.LukAmount += value;
		break;
	case VAR_SPEEDAMOUNT:
		m_characterTimeInfo.SpeedMount = 100 - GetMoveHasteValue() - GetMoveSlowValue();
		break;
	case VAR_ATTACKPROPERTY:
		m_characterPInfo.attack = value;
		break;
	case VAR_STORMGUSTCNT:
		m_npcSkill.m_stormGustCnt += value;
		break;
	case VAR_GDID:
		if (m_characterInfo.GuildID != value)
		{
			m_characterInfo.GuildID = value;
			OnChangeGuildID();
		}
		break;
	case VAR_PLUSASPDPERCENT:
		m_charBuff2.UpdateParameterValue(VAR_PLUSASPDPERCENT, value);
		break;
	case VAR_CHANGESPEED:
		if (value > 0)
			m_characterTimeInfo.ChangeSpeed = value;
		else
			m_characterTimeInfo.ChangeSpeed = 1;
		break;
	case VAR_CHANGESPEEDTIME:
		m_characterTimeInfo.ChangeSpeedTime = value < 0 ? 0 : static_cast<int>(value);
		break;
	case 210:
		m_characterInfo.atk1 = m_characterInfo.atk1 + value < 0 ? 0 : static_cast<int>(m_characterInfo.atk1 + value);
		break;
	case 211:
		m_characterInfo.atk2 = m_characterInfo.atk2 + value < 0 ? 0 : static_cast<int>(m_characterInfo.atk2 + value);
		break;
	default:
		return 0;
	}
	return 1;
}

// ==== InitByPacket (NPC.cpp) ====
// OFFSET: 0x00540CBE
// FUNCTION: fn_06771
int CNPC::InitByPacket(void* p)
{
	if (m_characterInfo.isValid)
		return 0;

	PACKET_NZ_NEWNPC* packet = (PACKET_NZ_NEWNPC*)p;
	int xPos = packet->xPos;
	int yPos = packet->yPos;
	m_npcType = packet->npcType;
	m_isDynamic = packet->isDynamic;
	m_characterInfo.job = packet->spriteType;
	m_characterInfo.sex = 0;
	m_characterInfo.xSize = packet->xSize;
	m_characterInfo.ySize = packet->ySize;
	m_characterInfo.head = 0;
	m_characterInfo.weapon = 0;
	m_characterInfo.accessory = 0;
	m_characterInfo.RegenMinTime = packet->RegenMinTime;
	m_characterInfo.RegenMaxTime = packet->RegenMaxTime;
	m_characterInfo.RegenType = packet->RegenType;
	m_characterInfo.revivalXPos = xPos;
	m_characterInfo.revivalYPos = yPos;
	m_characterInfo.revivalXRange = packet->xSize;
	m_characterInfo.revivalYRange = packet->ySize;
	memcpy_s(m_characterInfo.mapName, sizeof(m_characterInfo.mapName), packet->mapName, sizeof(packet->mapName));
	memcpy_s(m_characterInfo.accountName, sizeof(m_characterInfo.accountName), packet->NPCName, sizeof(packet->NPCName));
	m_characterInfo.accountName[23] = '\0';
	m_characterInfo.originalJob = m_characterInfo.job;

	m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_npcType));
	if (m_npcStateUpdater.GetFSM() == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\npc.cpp", 0xce7, "map: %s, x: %d y: %d name : %s job :%d spriteType:%d, npcType:%d FSM is NULL\n",
			m_characterInfo.mapName, xPos, yPos, m_characterInfo.accountName, m_characterInfo.job, packet->spriteType, m_npcType);
		return 0;
	}

	if (!SetParameter())
	{
		return 0;
	}

	m_mapRes = InstanceCMapResMgr()->GetMapRes(m_characterInfo.mapName);
	if (m_mapRes == NULL)
	{
		return 0;
	}
	m_characterInfo.mapID = m_mapRes->GetID();

	int isRegistered = 1;
	if (m_mapRes->IsAgit() == true)
	{
		CAgitMapRes* agit = (CAgitMapRes*)m_mapRes;
		int result = 1;
		switch (m_characterInfo.job)
		{
		case JT_1_M_JOBTESTER:
			result = agit->RegisterNPC(1, this, &isRegistered);
			break;
		case JT_4_F_KAFRA1:
			result = agit->RegisterNPC(3, this, &isRegistered);
			break;
		case JT_ARCHER_GUARDIAN:
		case JT_KNIGHT_GUARDIAN:
		case JT_SOLDIER_GUARDIAN:
			result = agit->RegisterNPC(0, this, &isRegistered);
			break;
		case JT_EMPELIUM:
			result = agit->RegisterNPC(2, this, &isRegistered);
			break;
		default:
			if (1324 <= m_characterInfo.job && m_characterInfo.job <= 1363)
				result = agit->RegisterNPC(4, this, &isRegistered);
			switch (m_characterInfo.job)
			{
			case JT_TREASURE_BOX41: case JT_TREASURE_BOX42: case JT_TREASURE_BOX43: case JT_TREASURE_BOX44: case JT_TREASURE_BOX45: case JT_TREASURE_BOX46: case JT_TREASURE_BOX47: case JT_TREASURE_BOX48: case JT_TREASURE_BOX49:
			case JT_TREASURE_BOX_TE: case JT_TREASURE_BOX_TE_1: case JT_TREASURE_BOX_TE_2: case JT_TREASURE_BOX_TE_3: case JT_TREASURE_BOX_TE_4: case JT_TREASURE_BOX_TE_5: case JT_TREASURE_BOX_TE_6: case JT_TREASURE_BOX_TE_7: case JT_TREASURE_BOX_TE_8: case JT_TREASURE_BOX_TE_9: case JT_TREASURE_BOX_TE_10:
			case JT_WA_TREASURE:
				result = agit->RegisterNPC(4, this, &isRegistered);
				break;
			}
			break;
		}
		if (!result)
			return 0;
	}

	if (isRegistered)
	{
		if (xPos == 0 || yPos == 0)
		{
			if (!m_mapRes->GetRandomPos(xPos, yPos))
				return 0;
		}
		else
		{
			if (GetType() == 6 && m_npcType == 46 && !m_mapRes->IsMovableCell(xPos, yPos))
			{
				if (!m_mapRes->GetRandomPosByRange(xPos, yPos, 10, 10, GetAccountID())
					&& !m_mapRes->GetRandomPos(xPos, yPos))
					return 0;
			}
			if (GetType() == 5)
			{
				if (!packet->force)
				{
					if (!m_mapRes->GetRandomPosByRange(xPos, yPos, packet->xSize, packet->ySize, GetAccountID())
						&& !m_mapRes->GetRandomPos(xPos, yPos))
						return 0;
				}
				else if (packet->xSize != 0 && packet->ySize != 0)
				{
					m_mapRes->GetRandomPosByRange(xPos, yPos, packet->xSize, packet->ySize, GetAccountID());
				}
			}
		}

		if (!m_npcUpdater.InitPosition(xPos, yPos, packet->direction))
			return 0;

		m_characterInfo.isValid = 1;
		if (GetParentAID() != 0)
			CCharacterMgr::GetObj()->SendMsg(this, GetParentAID(), CM_ADD_MYMOB, GetAccountID(), 0, 0 , MSGpar::CVar());
		SpawnMyMob(packet->spriteType);
	}
	else
	{
		// a castle's NPC the castle doesn't take yet: it waits, hidden, to regenerate
		m_characterInfo.RegenType = 2;
		SetCurrentFSMState(11);
	}

	InitSkill();
	if (m_characterInfo.isValid)
		m_npcUpdater.CheckMove();
	if (m_characterInfo.job == JT_WARPNPC)
		CCharacterMgr::GetObj()->AddWarpNpcList(m_mapRes, this);
	return 1;
}

// the 8 directions' offsets, as the base build's CIL.obj holds them (linker/CIL.obj)
int g_backpedalTable[8][2] = { { 0, 1 }, { -1, 1 }, { -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 1, 0 }, { 1, 1 } };


// remembers a monster this NPC summoned
// OFFSET: 0x0053EE25
// FUNCTION: fn_06720
void CNPC::AddMYMob(unsigned long aid)
{
	{ MYMOBDATA d; d.AID = aid; m_myMobList.push_back(d); }
}

// tells the special zones this NPC made that it is gone
// OFFSET: 0x0053F621
// FUNCTION: fn_06728
void CNPC::DelSpecialZoneList()
{
	std::list<unsigned long>::iterator it = m_specialZoneList.begin();
	while (it != m_specialZoneList.end())
	{
		CSkill* skill = (CSkill*)CCharacterMgr::GetObj()->FindCharacter(*it, 3);
		if (skill != NULL && skill->GetCreatorAID() == GetAccountID())
			CCharacterMgr::GetObj()->SendMsg(this, skill, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		it = m_specialZoneList.erase(it);
	}
	m_specialZoneList.clear();
}

// X position of one of this NPC's monsters, or -1
// OFFSET: 0x00542B88
// FUNCTION: fn_06817
int CNPC::OnWhereMyMob_XPos(const char* in_mobName)
{
	unsigned long aid = FindMyMobAID(in_mobName);
	if (aid >= 1)
	{
		CCharacter* mob = CCharacterMgr::GetObj()->FindCharacter(aid, 1);
		if (mob != NULL)
		{
			int x = 0;
			mob->GetParameterValue(VAR_CURXPOS, x);
			return x;
		}
	}
	return -1;
}

// Y position of one of this NPC's monsters, or -1
// OFFSET: 0x00542BC7
// FUNCTION: fn_06818
int CNPC::OnWhereMyMob_YPos(const char* in_mobName)
{
	unsigned long aid = FindMyMobAID(in_mobName);
	if (aid >= 1)
	{
		CCharacter* mob = CCharacterMgr::GetObj()->FindCharacter(aid, 1);
		if (mob != NULL)
		{
			int y = 0;
			mob->GetParameterValue(VAR_CURYPOS, y);
			return y;
		}
	}
	return -1;
}

// a player came into view: tell the neighbor cache (only for a valid NPC)
// OFFSET: 0x00541225
// FUNCTION: fn_06775
void CNPC::InitThePCCacheInfo(int aid)
{
	if (m_characterInfo.isValid != 0)
		m_neighborCache.InitThePCCacheInfo(aid);
}

// a knockback ends the same way as a stop
// OFFSET: 0x00541B92
// FUNCTION: fn_06798
void CNPC::OnCM_KNOCKBACK(int x, int y, bool a, bool b)
{
	if (IsPushable(0))
	OnMoveStop(x, y, a, b);
}

// OFFSET: 0x00541461
// FUNCTION: fn_06783
bool CNPC::IsPushable(int in_Flag)
{
	if (m_characterInfo.attr & 0x20)
		return false;
	if (GetType() != NPC_MOB_TYPE && GetType() != NPC_HO_TYPE && GetType() != NPC_MERSOL_TYPE)
		return false;
	if (IsItPossible(29) != 0)
		return false;
	if (m_characterInfo._class == 1)
		return false;
	return true;
}

// the player's skill count changed: forget the skill it was playing
// OFFSET: 0x00541BC0
// FUNCTION: fn_06799
void CNPC::OnCM_MODIFY_SKILLCOUNT(CCharacter* ch)
{
	if (ch != NULL)
		m_npcSkill.DeletePlayingSkill(ch->GetAccountID());
}

// OnUseGroundSkill: the skill object does it
// OFFSET: 0x00542A42
// FUNCTION: fn_06815
void CNPC::OnUseGroundSkill(int skill, int in_xPos, int in_yPos, int a, int b)
{
	m_npcSkill.OnUseGroundSkill(skill, in_xPos, in_yPos, a, b);
}

// RegistBattleFiledNpc: the battlefield map "<name>.gat" takes this NPC
// OFFSET: 0x00542C58
// FUNCTION: fn_06820
bool CNPC::RegistBattleFiledNpc(const char* mapName)
{
	char name[50] = "";
	wsprintfA(name, "%s.gat", mapName);
	CBattleFieldMapRes* res = (CBattleFieldMapRes*)InstanceCMapResMgr()->GetMapRes(name);
	if (res != NULL)
	{
		res->RegisterNpc(this);
		return true;
	}
	return false;
}

// KVM_Npc_Noti: the NPC's own battlefield map gets the switch text
// OFFSET: 0x00541A48
// FUNCTION: fn_06792
void CNPC::KVM_Npc_Noti(const char* in_str)
{
	CBattleFieldMapRes* res = (CBattleFieldMapRes*)InstanceCMapResMgr()->GetMapRes(m_characterInfo.mapName);
	if (res != NULL)
		res->SetNpcNotify_Switch(in_str);
}

// OFFSET: 0x00541A6D
// FUNCTION: fn_06793
void CNPC::KVM_StartAliveCheck()
{
	CBattleFieldMapRes* res = (CBattleFieldMapRes*)InstanceCMapResMgr()->GetMapRes(m_characterInfo.mapName);
	if (res != NULL)
		res->StartAliveCheck();
}

// OFFSET: 0x0053FDAD
// FUNCTION: fn_06745
int CNPC::GetBattleFieldAliveMemberCount(char campID)
{
	CBattleFieldMapRes* res = (CBattleFieldMapRes*)InstanceCMapResMgr()->GetMapRes(m_characterInfo.mapName);
	if (res != NULL)
		return res->GetAliveMemberCount(campID);
	return 0;
}

// one of this NPC's monsters died: forget it and tell the NPC server
// OFFSET: 0x00542808
// FUNCTION: fn_06810
void CNPC::OnMyMonsterDead(unsigned long mobAID, unsigned long receiverAID)
{
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); )
	{
		if (mobAID == it->AID)
			it = m_myMobList.erase(it);
		else
			++it;
	}

	CZNPC2Msg msg;
	msg.SetMsgID(ZNPC2MSG_CALLEVENT);
	msg.par1 = 4;
	int eventNo = g_npcSvr.SendMsg(receiverAID, GetAccountID(), &msg);
	if (eventNo != 0)
	{
		CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(receiverAID, 0);
		if (pc != NULL)
		{
			if (pc->m_eventNo != 0)
				g_npcSvr.CancelEvent(pc->m_eventNo);
			pc->m_eventNo = eventNo;
		}
	}
	msg.par1 = 0xe;
	g_npcSvr.SendMsg(GetAccountID(), GetAccountID(), &msg);
}

// OFFSET: 0x0053F514
// FUNCTION: fn_06727
CItem* CNPC::CreateItemOnMap(ITEMID item, int count, int x, int y)
{
	CITP* itp = g_itpMgr.GetITP(item);
	if (itp == NULL) return NULL;
	if (m_mapRes == NULL) return NULL;
	ITEM_INFO info;
	memset(&info, 0, sizeof(info));
	info.mapRes = m_mapRes;
	info.IsDamaged = false;
	info.RefiningLevel = 0;
	CopyEquipItemSlotInfo((EQUIPSLOTINFO*)&info.slot, NULL);
	m_mapRes->GetEmptyPosition(GetAccountID(), x, y);
	info.xPos = x;
	info.yPos = y;
	if (itp->IsApparel())
	{
		info.count = 1;
		info.IsIdentified = false;
		info.unique_identity_numberV2 = CUIDGenerator::GetObj()->Get();
	}
	else
	{
		info.count = (unsigned short)count;
		info.IsIdentified = true;
	}
	return CCharacterMgr::GetObj()->CreateItem(itp, &info);
}


namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_MSG_STATE_CHANGE2_NPC
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
	bool state;
	unsigned long RemainMS;
	int val[3];
};
#pragma pack(pop)
}


// OFFSET: 0x00543F16
// FUNCTION: fn_06838
bool CNPC::SetEffective(int index, int time, int val1, int val2, int val3, bool isSendClient , bool in_isEnter, int in_TotalMS)
{
	int flag = 1;
	if (IsItPossible(37) && m_mapRes->IsPropertyBlockBuff(index) == true)
		return 0;

	switch (index)
	{
	case EFST_ENDURE:
	case EFST_ENDURE_MDEF:
	{
		EFFECTIVE_INFO* info = GetEffectiveInfo(index);
		if (info == NULL)
			break;
		if (info->time == 9999)
		{
			if (time == 9999)
				++info->val[2];
			return 0;
		}
		if (time != 9999)
			break;
		ResetEffective(index, 0);
		break;
	}
	case EFST_BLESSING:
	case EFST_INC_AGI:
		if (GetType() == NPC_MERSOL_TYPE && val1 < GetEffective(index, 0))
			return 0;
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_WEAPONPROPERTY, 0);
		break;
	case EFST_ASSASSINCROSS:
		if (GetEffective(EFST_TWOHANDQUICKEN, 0))
			return 0;
		if (GetEffective(EFST_ADRENALINE, 0))
			return 0;
		if (GetEffective(EFST_ASSASSINCROSS, 0))
		{
			if (GetEffective(EFST_ASSASSINCROSS, 0) >= val1)
				return 0;
			ResetEffective(EFST_ASSASSINCROSS, 0);
		}
		break;
	case EFST_HLIF_AVOID:
	case EFST_ORATIO:
	{
		int current = GetEffective(index, 0);
		if (current == 0)
			break;
		if (val1 > current)
			ResetEffective(index, 0);
		else
			return false;
		break;
	}
	case EFST_EXPUP:
		if (GetEffective(index, 0))
			flag = 0;
		break;
	case EFST_MER_FLEE:
	case EFST_MER_ATK:
	case EFST_MER_HP:
	case EFST_MER_SP:
	case EFST_MER_HIT:
		if (GetEffective(index, 0) >= val1)
			return 0;
		ResetEffective(index, 0);
		break;
	case EFST_INVINCIBLE:
		ResetEffective(EFST_INVINCIBLE, 0);
		break;
	default:
		flag = SetEffectiveCheckup(index, time, val1, val2, val3);
		break;
	}
	if (flag == 0)
		return false;

	bool bForceSend = false;
	unsigned int attr = 0;
	ESTATE* estate = EStateTypeInfoMgr::GetObj()->GetPtr(index);
	if (estate != NULL)
	{
		attr = ((estate->m_isSendMultiCast | estate->m_isActorAppearance) ? 2 : 0)
		     | ((estate->m_isSend | estate->m_isActorAppearance) ? 1 : 0);
	}

	EFFECTIVE_INFO info;
	info.time = (time == 9999) ? 9999 : timeGetTime() + time;
	info.val[0] = val1;
	info.val[1] = val2;
	info.val[2] = val3;
	info.Attr = attr;
	std::map<int, EFFECTIVE_INFO>& effectiveList = m_effectiveList;
	effectiveList[index] = info;
	EStateTypeInfoMgr::GetObj()->RunScript(GetAccountID(), 2, index);

	switch (index)
	{
	case EFST_ENDURE:
		m_characterTimeInfo.DamageNoMotionTime = (time == 9999) ? 9999 : timeGetTime() + time;
		break;
	case EFST_TWOHANDQUICKEN:
	case EFST_ADRENALINE:
	case EFST_ATTHASTE_INFINITY:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_ATTHASTE_POTION1:
	case EFST_ATTHASTE_POTION2:
	case EFST_ATTHASTE_POTION3:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_QUAGMIRE:
		ResetEffective(EFST_MAGNETICFIELD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_BLESSING:
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_STR, time, val1);
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_INT, time, val1);
		OnChangeStatusAmount(SKID_AL_BLESSING, VAR_DEX, time, val1);
		break;
	case EFST_INC_AGI:
		ResetEffective(EFST_DEC_AGI, 0);
		if (GetType() == NPC_MERSOL_TYPE)
			OnChangeAGI(val1 + 2, time, 29);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_DEC_AGI:
		ResetEffective(EFST_INC_AGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_IMPOSITIO:
	{
		const int attackPoint = GetAttackPoint(NULL, 0, 0);
		NotifyParameter(VAR_ATTPOWER, attackPoint);
	}
		break;
	case EFST_ASPERSIO:
		ResetEffective(EFST_ENCHANTPOISON, 0);
		ResetEffective(EFST_WEAPONPROPERTY, 0);
		ResetEffective(EFST_PROPERTYDARK, 0);
		ResetEffective(EFST_PROPERTYTELEKINESIS, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 6);
		break;
	case EFST_BARRIER:
		if (GetEffective(EFST_ASSUMPTIO, 0) && GetType() != NPC_MOB_TYPE)
			ResetEffective(EFST_ASSUMPTIO, 0);
		ResetEffective(EFST_ASSUMPTIO2, 0);
		break;
	case EFST_DEFENDER:
		UpdateParameterValue(VAR_ASPD, 0);
		NotifyParameter(VAR_SPEED, GetSpeed());
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_ASPERSIO, 0);
		ResetEffective(EFST_ENCHANTPOISON, 0);
		ResetEffective(EFST_PROPERTYDARK, 0);
		ResetEffective(EFST_PROPERTYTELEKINESIS, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, val1);
		break;
	case EFST_ASSASSINCROSS:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_BLADESTOP:
		m_characterInfo.virtue |= 0x20;
		break;
	case EFST_STEELBODY:
		m_characterInfo.virtue |= 0x10;
		break;
	case EFST_PROPERTYFIRE:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 3);
		break;
	case EFST_PROPERTYWATER:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 1);
		break;
	case EFST_PROPERTYWIND:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 4);
		break;
	case EFST_PROPERTYGROUND:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 2);
		break;
	case EFST_PROPERTYUNDEAD:
		OnShowEffect(655);
		m_characterInfo.virtue |= 0x10000;
		break;
	case EFST_AGIUP:
		ResetEffective(EFST_DEC_AGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_BERSERK:
		if (val1 >= 0)
		{
			m_charBuff2.UpdateParameterValue(VAR_MAXHPPERCENT, val1);
			UpdateParameterValue(VAR_HP, GetMaxHP());
			UpdateParameterValue(VAR_ASPD, 0);
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			m_characterInfo.virtue |= 0x80;
		}
		break;
	case EFST_JOINTBEAT:
		if (val1 & 1)
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		if (val1 & 2)
			UpdateParameterValue(VAR_ASPD, 0);
		if (val1 & 4)
		{
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			UpdateParameterValue(VAR_ASPD, 0);
		}
		if (val1 & 8)
			SetDEFPercentInfo(399, time, -20);
		if (val1 & 0x10)
		{
			SetDEFPercentInfo(399, time, -25);
			SetATKPercentInfo(399, time, -25);
		}
		break;
	case EFST_SWOO:
		ResetEffective(EFST_INC_AGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		m_characterInfo.virtue |= 2;
		break;
	case EFST_SKE:
		m_characterInfo.virtue |= 4;
		break;
	case EFST_SLOWDOWN:
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_HLIF_AVOID:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_HFLI_FLEET:
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		break;
	case EFST_HFLI_SPEED:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		break;
	case EFST_RG_CCONFINE_S:
		SetEffective(EFST_DISABLEMOVE, time, 1, 0, 0, 0);
		OnShowEffect(604);
		break;
	case EFST_NJ_SUITON:
		OnChangeAGI(info.val[1], time, 538);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_DA_SPACE:
		m_characterInfo.virtue |= 0x8000;
		break;
	case EFST_DA_EGUARDIAN:
		m_charBuff2.UpdateParameterValue(VAR_MAXHPPERCENT, 200);
		break;
	case EFST_MER_FLEE:
		m_charBuff2.UpdateParameterValue(VAR_BASICAVOIDANCE, val1);
		bForceSend = true;
		break;
	case EFST_MER_ATK:
		m_charBuff2.UpdateParameterValue(VAR_ATTPOWER, val1);
		bForceSend = true;
		break;
	case EFST_MER_HP:
		m_charBuff2.UpdateParameterValue(VAR_MAXHPPERCENT, val1);
		bForceSend = true;
		break;
	case EFST_MER_SP:
		m_charBuff2.UpdateParameterValue(VAR_MAXSPPERCENT, val1);
		bForceSend = true;
		break;
	case EFST_MER_HIT:
		m_charBuff2.UpdateParameterValue(VAR_HITSUCCESSVALUE, val1);
		bForceSend = true;
		break;
	case EFST_NPC_DEFENDER:
		ResetEffective(EFST_INC_AGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_INVINCIBLE:
		SetATKPercentInfo(685, time, 100);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		info.val[1] = m_characterInfo.def;
		info.val[2] = m_characterInfo.mdef;
		m_characterInfo.attr |= 0x17;
		break;
	case EFST_ENDURE_MDEF:
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		break;
	case EFST_ORATIO:
		m_resistByProperty.Set(6, -(val1));
		break;
	default:
		SetEffectiveComplete(index, time, val1, val2, val3);
		break;
	}

	if (index < 43 || bForceSend || isSendClient)
		attr |= 3;

#pragma pack(push, 1)
	struct PACKET_ZC_EFST_SET_ENTER
	{
		short PacketType;
		unsigned long AID;
		short index;
		int RemainMS;
		int val[3];
	};
#pragma pack(pop)
	if (in_isEnter == true)
	{
		PACKET_ZC_EFST_SET_ENTER enter = { 0 };
		enter.PacketType = HEADER_ZC_EFST_SET_ENTER;
		enter.AID = m_characterInfo.accountID;
		enter.index = (short)index;
		enter.RemainMS = time;
		enter.val[0] = info.val[0];
		enter.val[1] = info.val[1];
		enter.val[2] = info.val[2];
		if (attr & 1)
			Send(sizeof(enter), (char*)&enter);
		if (attr & 2)
			MultiCast((char*)&enter, sizeof(enter));
	}
	else
	{
	PACKET_ZC_MSG_STATE_CHANGE2_NPC packet = { 0 };
	packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE2;
	packet.index = (unsigned short)index;
	packet.RemainMS = time;
	packet.AID = m_characterInfo.accountID;
	packet.state = true;
	packet.val[0] = info.val[0];
	packet.val[1] = info.val[1];
	packet.val[2] = info.val[2];
	if (attr & 1)
		Send(sizeof(packet), (char*)&packet);
	if (attr & 2)
		MultiCast((char*)&packet, sizeof(packet));
	}
	return 1;
}


int GetIndexFromBitFlag(int);

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_MSG_STATE_CHANGE_NPC  // 0x196
{
	short PacketType;
	unsigned short index;
	unsigned long AID;
	bool state;
};

struct PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC  // 0x28a
{
	short PacketType;
	unsigned long AID;
	int effectState;
	int level;
	int showEFST;
};
#pragma pack(pop)
}


// OFFSET: 0x00542F29
// FUNCTION: fn_06825
void CNPC::ResetEffective(int in_index, int defaultValue)
{
	int index = in_index;
	std::map<int, EFFECTIVE_INFO>::iterator it = m_effectiveList.find(index);
	if (it == m_effectiveList.end())
		return;
	EFFECTIVE_INFO* info = &it->second;
	EStateTypeInfoMgr::GetObj()->RunScript(GetAccountID(), 4, index);

	switch (index)
	{
	case EFST_ENDURE:
	case EFST_ENDURE_MDEF:
		if (info->time == 9999 && info->val[2] > 0)
		{
			--info->val[2];
			return;
		}
		break;
	case EFST_SPLASHER:
		if (timeGetTime() >= info->time)
			CCharacterMgr::GetObj()->SendMsg(NULL, (unsigned long)info->val[0], CM_SKILL_BANUMSPLASHER, GetAccountID(), info->val[1], 0,
			                                 MSGpar::CVar());
		break;
	default:
		if (!ResetEffectiveCheckup(index, defaultValue, info))
			return;
		break;
	}

	int old1 = info->val[0];
	int old2 = info->val[1];
	int old3 = info->val[2];
	info->val[0] = defaultValue;
	info->val[1] = defaultValue;
	info->val[2] = defaultValue;
	if (defaultValue == 0)
		info->time = 0;
	int attr = info->Attr;

	switch (index)
	{
	case EFST_PROVOKE:
		ResetATKPercentInfo(0x2028);
		ResetDEFPercentInfo(0x2028);
		break;
	case EFST_ENDURE:
		m_characterTimeInfo.DamageNoMotionTime = 0;
		if (GetEffective(EFST_ENDURE_MDEF, 0))
			ResetEffective(EFST_ENDURE_MDEF, 0);
		break;
	case EFST_TWOHANDQUICKEN:
	case EFST_ADRENALINE:
	case EFST_ATTHASTE_POTION1:
	case EFST_ATTHASTE_POTION2:
	case EFST_ATTHASTE_POTION3:
	case EFST_ASSASSINCROSS:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_ATTHASTE_INFINITY:
		UpdateParameterValue(VAR_ASPD, 0);
		break;
	case EFST_ENCHANTPOISON:
	case EFST_ASPERSIO:
	case EFST_PROPERTYFIRE:
	case EFST_PROPERTYWATER:
	case EFST_PROPERTYWIND:
	case EFST_PROPERTYGROUND:
		UpdateParameterValue(VAR_ATTACKPROPERTY, 0);
		break;
	case EFST_QUAGMIRE:
		m_characterInfo.AgiAmount = 0;
		m_characterInfo.DexAmount = 0;
		
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_SLOWDOWN:
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_BLESSING:
		ResetStatusAmount(SKID_AL_BLESSING, 0);
		break;
	case EFST_INC_AGI:
		if (GetType() == NPC_MERSOL_TYPE)
			ResetStatusAmount(SKID_AL_INCAGI, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_DEC_AGI:
	case EFST_AGIUP:
	case EFST_HLIF_AVOID:
	case EFST_NPC_DEFENDER:
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_IMPOSITIO:
		NotifyParameter(VAR_ATTPOWER, GetAttackPoint(NULL, 0, 0));
		break;
	case EFST_BENEDICTIO:
		SetCurrentState((short)m_characterPInfo.armor);
		break;
	case EFST_AUTOCOUNTER:
	case EFST_DEATHBOUND:
		CancelNPCSkill();
		break;
	case EFST_DEFENDER:
		ResetEffective_after_EFST_DEFENDER();
		break;
	case EFST_WEAPONPROPERTY:
		ResetEffective(EFST_PROPERTYFIRE, 0);
		ResetEffective(EFST_PROPERTYWATER, 0);
		ResetEffective(EFST_PROPERTYWIND, 0);
		ResetEffective(EFST_PROPERTYGROUND, 0);
		UpdateParameterValue(VAR_ATTACKPROPERTY, 0);
		break;
	case EFST_SPECIALZONE:
	{
		int amount = old1 >> 4;
		if (amount == 0)
			break;
		if (old1 & 1)
		{
			UpdateParameterValue(VAR_ATTPOWER, -amount);  // 0x542f29: an NPC changes nothing for these two
			UpdateParameterValue(200, -amount);
		}
		else if (old1 & 2)
		{
			int value;
			GetParameterValue(VAR_MAXHP, value);
			MONPARAMETER* par = g_monParameter.GetMonParameter(m_characterInfo.job);
			if (par != NULL)
				m_characterInfo.maxhp = par->HP;
		}
		else if (old1 & 4)
		{
			m_characterInfo.Agi -= amount;
		}
		break;
	}
	case EFST_BLADESTOP:
		m_characterInfo.virtue &= ~0x20;
		if (old1 != 0)
		{
			CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old1, 0);
			if (other != NULL && other->GetEffective(EFST_BLADESTOP, 0) > 0)
				other->ResetEffective(EFST_BLADESTOP, 0);
		}
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_STEELBODY:
		m_characterInfo.virtue &= ~0x10;
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_STOP:
	{
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old1, 0);
		if (other != NULL && other->GetEffective(EFST_STOP, 0))
			other->ResetEffective(EFST_STOP, 0);
		break;
	}
	case EFST_PROPERTYUNDEAD:
		m_characterInfo.virtue &= ~0x10000;
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_BERSERK:
		if (old1 > 0)
		{
			UpdateParameterValue(VAR_MAXHPPERCENT, -old1);
			UpdateParameterValue(VAR_ASPD, 0);
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			if (GetEffective(EFST_ENDURE, 0))
				ResetEffective(EFST_ENDURE, 0);
			m_characterInfo.virtue &= ~0x80;
			{
				PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
				packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
				packet.AID = GetAccountID();
				packet.showEFST = m_characterInfo.virtue;
				packet.effectState = m_characterPInfo.effectState;
				packet.level = m_characterInfo.clevel;
				MultiCast((char*)&packet, sizeof(packet));
			}
		}
		break;
	case EFST_ASSUMPTIO:
		SetOffShowEFST(0x800);
		if (GetType() == NPC_MERSOL_TYPE)
		{
			PACKET_ZC_MSG_STATE_CHANGE_NPC packet;
			packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE;
			packet.index = 0x6e;
			packet.AID = m_characterInfo.accountID;
			packet.state = false;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_JOINTBEAT:
		if (old1 & 1)
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		if (old1 & 2)
			UpdateParameterValue(VAR_ASPD, 0);
		if (old1 & 4)
		{
			UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
			UpdateParameterValue(VAR_ASPD, 0);
		}
		if (old1 & 8)
			ResetDEFPercentInfo(399);
		if (old1 & 0x10)
		{
			ResetDEFPercentInfo(399);
			ResetATKPercentInfo(399);
		}
		break;
	case EFST_FOGWALL:
		if (GetHealthState() & HEALTHSTATE_BLIND)
		{
			ResetHealthState(0x10);
			index = GetIndexFromBitFlag(0x10);  // as in the original: the packet below then carries this index
			m_HealthStateTime[index][1] = 0;
			m_HealthStateTime[index][0] = 0;
		}
		break;
	case EFST_SPIDERWEB:
	{
		CCharacter* other = CCharacterMgr::GetObj()->FindCharacter((unsigned long)old2, 4);
		if (other != NULL)
			static_cast<CActor*>(other)->InsertRemoveEffectTarget(EFST_SPIDERWEB, GetAccountID());
		break;
	}
	case EFST_AUTOBERSERK:
		ResetEffective(EFST_PROVOKE, 0);
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_SWOO:
		m_characterInfo.virtue &= ~2;
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_SKE:
		m_characterInfo.virtue &= ~4;
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_EMOTION:
		if (defaultValue == 0)
		{
			SetEffective(EFST_EMOTION, 2000, old1, 0, 0, 0);
			OnEmotion(old1);
		}
		else
		{
			info->val[0] = 0;
			info->val[1] = 0;
			info->time = 0;
		}
		break;
	case EFST_HFLI_FLEET:
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_STATUSATTACKPOWER, 0);
		break;
	case EFST_HFLI_SPEED:
		UpdateParameterValue(VAR_BASICAVOIDANCE, 0);
		break;
	case EFST_HLIF_CHANGE:
		if (m_characterInfo.hp > 10)
			UpdateParameterValue(VAR_HP, 10 - m_characterInfo.hp);
		if (m_characterInfo.sp > 10)
			UpdateParameterValue(VAR_SP, 10 - m_characterInfo.sp);
		break;
	case EFST_RG_CCONFINE_S:
		ResetEffective(EFST_DISABLEMOVE, 0);
		OnShowEffect(605);
		break;
	case EFST_NJ_SUITON:
		ResetStatusAmount(SKID_NJ_SUITON, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		break;
	case EFST_DA_SPACE:
		m_characterInfo.virtue &= ~0x8000;
		{
			PACKET_ZC_NPC_SHOWEFST_UPDATE_NPC packet;
			packet.PacketType = HEADER_ZC_NPC_SHOWEFST_UPDATE;
			packet.AID = GetAccountID();
			packet.showEFST = m_characterInfo.virtue;
			packet.effectState = m_characterPInfo.effectState;
			packet.level = m_characterInfo.clevel;
			MultiCast((char*)&packet, sizeof(packet));
		}
		break;
	case EFST_DA_BLACK:
	{
		int maxhp;
		GetParameterValue(VAR_MAXHP, maxhp);
		int damage = maxhp * old1 / 100;
		UpdateParameterValue(VAR_HP, -damage);
		OnShowEffect3(659, damage);
		int hp;
		GetParameterValue(VAR_HP, hp);
		if (hp > 0)
			SetEffective(EFST_DA_BLACK, 2000, old1, 0, 0, 1);
		else
			OnDead(0);
		break;
	}
	case EFST_DA_EGUARDIAN:
		m_charBuff2.UpdateParameterValue(VAR_MAXHPPERCENT, -200);
		break;
	case EFST_MER_FLEE:
		m_charBuff2.UpdateParameterValue(VAR_BASICAVOIDANCE, -old1);
		attr |= 1;
		break;
	case EFST_MER_ATK:
		m_charBuff2.UpdateParameterValue(VAR_ATTPOWER, -old1);
		attr |= 1;
		break;
	case EFST_MER_HP:
		m_charBuff2.UpdateParameterValue(VAR_MAXHPPERCENT, -old1);
		attr |= 1;
		break;
	case EFST_MER_SP:
		m_charBuff2.UpdateParameterValue(VAR_MAXSPPERCENT, -old1);
		attr |= 1;
		break;
	case EFST_MER_HIT:
		m_charBuff2.UpdateParameterValue(VAR_HITSUCCESSVALUE, -old1);
		attr |= 1;
		break;
	case EFST_INVINCIBLE:
	{
		ResetATKPercentInfo(685);
		UpdateParameterValue(VAR_SPEEDAMOUNT, 0);
		UpdateParameterValue(VAR_ASPD, 0);
		MONPARAMETER* par = g_monParameter.GetMonParameter(m_characterInfo.job);
		if (par == NULL)
			return;
		if (!(par->attr & 1))
			m_characterInfo.attr &= ~1;
		if (!(par->attr & 2))
			m_characterInfo.attr &= ~2;
		if (!(par->attr & 4))
			m_characterInfo.attr &= ~4;
		if (!(par->attr & 0x10))
			m_characterInfo.attr &= ~0x10;
		break;
	}
	case EFST_ENDURE_MDEF:
		UpdateParameterValue(VAR_MDEFPOWER, 0);
		break;
	case EFST_ORATIO:
		m_resistByProperty.Set(6, old1);
		break;
	default:
		ResetEffectiveComplete(index, old1, old2, old3);
		break;
	}

	if (attr & 3)
	{
		PACKET_ZC_MSG_STATE_CHANGE_NPC packet;
		packet.PacketType = HEADER_ZC_MSG_STATE_CHANGE;
		packet.index = (unsigned short)index;
		packet.AID = m_characterInfo.accountID;
		packet.state = false;
		if (attr & 1)
			Send(sizeof(packet), (char*)&packet);
		if (attr & 2)
			MultiCast((char*)&packet, sizeof(packet));
	}
}


// OFFSET: 0x0054089D
// FUNCTION: fn_06761
PARAMVALUE CNPC::GetParameterValue64(unsigned short id)
{
	switch (id)
	{
	case VAR_EXP: return m_characterInfo.exp;
	case VAR_MAXHP: return GetMaxHP();
	case VAR_ITEMDEFPOWER: return GetDefencePoint();
	case VAR_STATUSDEFPOWER: return GetStatusDef();
	case VAR_MAGICITEMDEFPOWER: return GetItemMagicDef();
	case VAR_MAGICSTATUSDEFPOWER: return GetStatusMagicDef();
	case 188: return GetMagicAttPower();
	}
	int value = 0;
	GetParameterValue(id, value);
	return value;
}
