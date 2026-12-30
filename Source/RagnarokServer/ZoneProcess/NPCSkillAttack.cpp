// CNPC's skill attacks (NPCSkillAttack.cpp, base build): the monster's skill effects, splash attacks and notifications.
#include "AegisChanges.h"
#include "GameNames.h"
#include "AegisBuilds.h"
#include <winsock2.h>
#include <windows.h>
#include <math.h>
#include <string.h>
#include <mmsystem.h>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "NPC.h"
#include "CharacterMgr.h"
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "IVItItem.h"
#include "MapRes.h"
#include "FSMMgr.h"
#include "ZoneEnums.h"
#include "MSGpar.h"
#include "SectionMgr.h"
#include "MapResMgr.h"
#include "BattleFieldMapRes.h"
#include "SkillID.h"
#include "PC.h"
#include "ActorFormula_CommonSupport.h"
#include "PartyBookingPacket.h"
#define g_characterMgr (*CCharacterMgr::GetObj())
#include "SKILLATTACK_MSG.h"
#include <memory>
#include <new>
#include "ActorScheduler.h"
#include "ESTATE_FROSTMISTY.h"
#include "Skills/SK_WL_EARTHSTRAIN.h"
#include "SkillOperationAsb7.h"
#include "Skills/SkillTypeInfoAsb6.h"
#include "NPCSkillAttackAsb6.h"

extern int g_backpedalTable[][2];
int GetDirectionX(const int in_Dir);  // PC.cpp
int GetDirectionY(const int in_Dir);

/* new file-local helper struct (same as in PCPacketHandler.cpp) */
#pragma pack(push, 1)
struct PACKET_ZC_USESKILL_ACK
{
	short PacketType;
	unsigned long AID;
	unsigned long targetID;
	short xPos;
	short yPos;
	unsigned short SKID;
	unsigned long property;
	unsigned long delayTime;
};
#pragma pack(pop)



int CNPC::GetFireWallNeighborCells(short x, short y, int toX, int toY, int *out)
{
	float slope = (float)(toY - y) / (float)(toX - x);
	if (fabs(slope) <= 0.3333333333333333)
	{
		out[0] = toX;
		out[1] = toY - 1;
		out[2] = toX;
		out[3] = toY + 1;
		return 2;
	}
	if (fabs(slope) >= 3.0)
	{
		out[0] = toX - 1;
		out[1] = toY;
		out[2] = toX + 1;
		out[3] = toY;
		return 2;
	}
	if (slope < 0)
	{
		out[0] = toX - 1;
		out[1] = toY - 1;
		out[2] = toX + 1;
		out[3] = toY + 1;
		out[4] = toX;
		out[5] = toY - 1;
		out[6] = toX + 1;
		out[7] = toY;
		return 4;
	}
	else
	{
		out[0] = toX + 1;
		out[1] = toY - 1;
		out[2] = toX - 1;
		out[3] = toY + 1;
		out[4] = toX;
		out[5] = toY - 1;
		out[6] = toX - 1;
		out[7] = toY;
		return 4;
	}
}

// OFFSET: 0x005503CF
// FUNCTION: fn_07162
void GetIceWallNeighborCells(short x, short y, int toX, int toY, int half, PosInfo *out)
{
	float slope;
	int stepX = x - toX > 0 ? 1 : -1;
	int stepY = y - toY > 0 ? 1 : -1;
	slope = (float)(toY - y) / (float)(toX - x);
	if (fabs(slope) <= 0.3333333333333333)
	{
		int idx = 0;
		for (int i = -half; i <= half; i++, idx++)
		{
			out[idx].x = toX;
			out[idx].y = toY + i * stepX;
		}
	}
	else if (fabs(slope) >= 3.0)
	{
		int idx = 0;
		for (int i = -half; i <= half; i++, idx++)
		{
			out[idx].x = toX + i * stepY;
			out[idx].y = toY;
		}
	}
	else
	{
		int idx = 0;
		for (int i = -half; i <= half; i++, idx++)
		{
			out[idx].x = toX - i * stepX;
			out[idx].y = toY + i * stepY;
		}
	}
}

// OFFSET: 0x00550305
// FUNCTION: fn_07161
int GetGrandCrossPos(int x, int y, int range, PosInfo *out)
{
	int n = 0;
	for (int dx = -range; dx <= range; dx++)
	{
		for (int dy = -range; dy <= range; dy++)
		{
			if (abs(dy) + abs(dx) <= range)
			{
				out[n].x = x + dx;
				out[n].y = dy + y;
				n++;
			}
		}
	}
	out[n].x = x - range - 1;
	out[n].y = y;
	n++;
	out[n].x = x + range + 1;
	out[n].y = y;
	n++;
	out[n].x = x;
	out[n].y = y - range - 1;
	n++;
	out[n].x = x;
	out[n].y = y + range + 1;
	n++;
	return n;
}

// OFFSET: 0x0055CA14
// FUNCTION: fn_07271
void CNPC::SetRangedAttacked(bool on, unsigned long enemy)
{
	m_isRangeAttacked = on;
	m_npcSkill.m_rangeAttackEnemyID = enemy;
}

// OFFSET: 0x0055CA2E
// FUNCTION: fn_07272
void CNPC::SetRudeAttacked(bool on, unsigned long enemy)
{
	m_isRudeAttacked = on;
	m_npcSkill.m_rudeAttackEnemyID = enemy;
}

// OFFSET: 0x005500C1
// FUNCTION: fn_07159
void CNPC::CancelNPCSkill()
{
	m_npcSkill.m_fsmReleaseTime = 0;
	m_isFSMDependent = 1;
	m_npcSkill.m_isSkillUsing = 0;
	m_npcSkill.m_isNoDispel = 0;
}

// OFFSET: 0x0055687F
// FUNCTION: fn_07251
void CNPC::NotifyUseSkill(unsigned short skill, unsigned long src, unsigned long dst, AEGIS_USESKILL_LEVEL level, bool success)
{
#pragma pack(push, 1)
	struct { short header; unsigned short skill; int level; unsigned long src; unsigned long dst; bool success; } packet;
#pragma pack(pop)
	packet.header = 0x9cb;
	packet.skill = skill;
	packet.src = src;
	packet.dst = dst;
	packet.level = level;
	packet.success = success;
	MultiCast((char*)&packet, sizeof(packet));
}

// FOLDED: fn_01344
static __declspec(noinline) bool IsGroundSkillLevelShown(int in_SKID)
{
	return false;
}

// OFFSET: 0x00556779
// FUNCTION: fn_07249
void CNPC::NotifyGroundSkillUsing(unsigned short skill, short level, short x, short y, unsigned long time)
{
#pragma pack(push, 1)
	struct { short header; unsigned short skill; unsigned long aid; short level; short x; short y; unsigned long time; } packet;
#pragma pack(pop)
	// base: +8 = -1, +0xa = x, +0xc = y; the level parameter is not read (LTCG drops it)
	packet.header = HEADER_ZC_NOTIFY_GROUNDSKILL;
	packet.skill = skill;
	packet.aid = m_characterInfo.accountID;
	packet.level = IsGroundSkillLevelShown(skill) ? level : -1;
	packet.x = x;
	packet.y = y;
	packet.time = time;
	MultiCast((char*)&packet, 18);
}

// OFFSET: 0x00550612
// FUNCTION: fn_07165
int CNPC::IsRechargeTime()
{
	int t = m_characterInfo.reChargeTime;
	t += GetATKHasteVal2() * t / -100;
	if (t < 100)
		t = 100;
	if ((unsigned int)t <= timeGetTime() - m_npcStateUpdater.m_npcStateInfo.reChargeTime)
		return 1;
	return 0;
}

// IsMustDamageOne (cut 0x95e5): the monster attribute bits that make every hit of this kind do 1 damage.
// The attribute bit per in_Type: 0 -> 0x10, 1 -> 0x4 for a ranged attack else 0x1, 2 -> 0x2.
// OFFSET: 0x005505CE
// FUNCTION: fn_07164
bool CNPC::IsMustDamageOne(int in_isRangeAttack, int in_Type) const
{
	return (m_characterInfo.attr & ((in_Type == 0 ? 0x10 : 0) | (in_Type == 1 ? (in_isRangeAttack ? 0x4 : 0x1) : 0)
		| (in_Type == 2 ? 0x2 : 0))) ? true : false;
}

// OFFSET: 0x005567F6
// FUNCTION: fn_07250
void CNPC::NotifyMissSkill(unsigned short skill, unsigned long src, unsigned long dst, int damage)
{
	struct { short header; unsigned short skill; unsigned long dst; unsigned long src; unsigned long time; int motion; int zero; int damage; short a; short b; char c; } msg;
	msg.header = HEADER_ZC_NOTIFY_SKILL2;
	msg.skill = skill;
	msg.dst = dst;
	msg.src = src;
	msg.time = timeGetTime();
	msg.motion = GetAttackMotionTime();
	msg.zero = 0;
	msg.damage = damage;
	msg.a = (short)-1;
	msg.b = 1;
	msg.c = 6;
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, this, CM_SEND_DAMAGEPACKET, 33, (int)&msg, 0, MSGpar::CVar());
}


#include "PACKET_ZC_NOTIFY_SKILL2.h"
#include "PACKET_NZ_NEWNPC.h"
#include "MonParameterMgr.h"
#include "Skill.h"
#include "PACKET_ZC_MONSTER_INFO.h"
#include "EStateTypeInfoUpperExtended_Kagerou_Oboro.h"
#include "SkillTypeInfoMgr.h"
#include "ZoneScript.h"
#include "ZoneProcessStuff.h"
#include "CharSkill.h"
#include "Skills/SK_RK_WINDCUTTER.h"
#include "Skills/SK_NPC_WIDEHEALTHFEAR.h"
#include "Skills/SK_NPC_WIDEBODYBURNNING.h"
#include "Skills/SK_NPC_WIDEFROSTMISTY.h"
#include "Skills/SK_NPC_WIDECOLD.h"
#include "Skills/SK_NPC_WIDE_DEEP_SLEEP.h"
#include "Skills/SK_NPC_WIDESIREN.h"
#include "Skills/SK_NPC_ASSASSINCROSS.h"
#include "Skills/SK_NPC_DISSONANCE.h"
#include "Skills/SK_NPC_UGLYDANCE.h"
#include "ESTATE_FROSTMISTY.h"
#include "EStateTypeInfo3rd2_blreo.h"
#include "Skills/SkillTypeInfoAsb7.h"

#pragma pack(push, 1)
struct PACKET_ZC_ACK_TOUSESKILL
{
	short PacketType;
	unsigned short SKID;
	int NUM;
	int ITID;  // 14 bytes in ASB7 (0x467054)
	bool result;
	unsigned char cause;
};
#pragma pack(pop)


// CPC's copy is folded into CNPC's (one body, the EH handler carries CPC's name)
// FOLDED: fn_04498
void CPC::NotifySkillAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, int damage, short count,
	short level, unsigned short skill, int in_unknown)
{
	if (attacker == NULL || sender == NULL || target == NULL)
		return;

	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.startTime = timeGetTime();
	packet.AID = sender->GetAccountID();
	packet.targetID = target->GetAccountID();
	if (attacker == target)
	{
		packet.action = ACTION_ATTACK_NOMOTION;
		packet.attackMT = 0;
	}
	else
	{
		packet.action = (count > 1) ? 8 : 6;
		attacker->GetParameterValue(VAR_ATTACKMT, packet.attackMT);
	}
	target->GetParameterValue(VAR_ATTACKEDMT, packet.attackedMT);
	packet.damage = damage;
	packet.level = level;
	packet.count = count;
	packet.SKID = skill;
	g_characterMgr.SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 0x21, (int)&packet, 0 , MSGpar::CVar());

	COMMAND_QUEUE command;
	command.commandID = ATTACKED_IN;
	command.executionTime = timeGetTime() + packet.attackMT;
	command.sender = attacker->GetAccountID();
	command.par1 = damage;
	command.par2 = count;
	command.par3 = 0;
	command.par4 = 0;
	command.par5 = skill;
	target->InsertCommand(&command);
}

// OFFSET: 0x004A7C3D
// FUNCTION: fn_04498
void CNPC::NotifySkillAction(CCharacter* attacker, CCharacter* sender, CCharacter* target, int damage, short count,
	short level, unsigned short skill, int in_unknown)
{
	if (attacker == NULL || sender == NULL || target == NULL)
		return;

	PACKET_ZC_NOTIFY_SKILL2 packet;
	packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
	packet.startTime = timeGetTime();
	packet.AID = sender->GetAccountID();
	packet.targetID = target->GetAccountID();
	if (attacker == target)
	{
		packet.action = ACTION_ATTACK_NOMOTION;
		packet.attackMT = 0;
	}
	else
	{
		packet.action = (count > 1) ? 8 : 6;
		attacker->GetParameterValue(VAR_ATTACKMT, packet.attackMT);
	}
	target->GetParameterValue(VAR_ATTACKEDMT, packet.attackedMT);
	packet.damage = damage;
	packet.level = level;
	packet.count = count;
	packet.SKID = skill;
	CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 0x21, (int)&packet, 0, MSGpar::CVar());

	COMMAND_QUEUE command;
	command.commandID = ATTACKED_IN;
	command.executionTime = timeGetTime() + packet.attackMT;
	command.sender = attacker->GetAccountID();
	command.par1 = damage;
	command.par2 = count;
	command.par3 = 0;
	command.par4 = 0;
	command.par5 = skill;
	target->InsertCommand(&command);
}

// OFFSET: 0x0055CA48
// FUNCTION: fn_07273
void CNPC::SkillUseAck(unsigned short a, unsigned short b, bool c, unsigned char d)
{
	if (d == 70)
		return;
	PACKET_ZC_ACK_TOUSESKILL packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_TOUSESKILL;
	packet.SKID = a;
	packet.NUM = b;
	packet.result = c;
	packet.cause = d;
	CCharacterMgr::GetObj()->SendMsg(this, GetParentAID(), CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
}

// OFFSET: 0x0055986C
// FUNCTION: fn_07255
bool CNPC::OpSKToChar_SKID_ML_DEVOTION(CCharacter* target, MSG_TYPE4_FIVEDWORD* data)
{
	return false;
}

// OFFSET: 0x005598B2
// FUNCTION: fn_07257
void CNPC::OpSKToSelf_SKID_ML_DEFENDER(int level)
{
	SetEffective(EFST_DEFENDER, 180000, level, 0, 0, 0);
}

// OFFSET: 0x00559871
// FUNCTION: fn_07256
void CNPC::OpSKToSelf_SKID_MER_AUTOBERSERK()
{
	if (GetEffective(EFST_AUTOBERSERK, 0))
		ResetEffective(EFST_AUTOBERSERK, 0);
	else
		SetEffective(EFST_AUTOBERSERK, 9999, 1, 0, 0, 1);
}

// OFFSET: 0x0054FE2D
// FUNCTION: fn_07157
CCharacter* CNPC::AddMonster(unsigned long job, int asSlave, int randomPos)
{
	PACKET_NZ_NEWNPC pkt = { 0 };
	pkt.NAID = 0;
	pkt.xSize = 0;
	pkt.ySize = 0;
	pkt.force = true;
	pkt.direction = 0;
	pkt.RegenMinTime = 1;
	pkt.RegenMaxTime = 1;
	pkt.RegenType = 0;
	pkt.spriteType = (short)job;
	unsigned long parentAID;
	if (asSlave != 0)
	{
		pkt.npcType = 29;
		parentAID = GetAccountID();
	}
	else
	{
		pkt.npcType = (unsigned char)g_monParameter.GetMonsterType(job);
		parentAID = 0;
	}
	int x = m_pathInfo.m_moveInfo.xPos;
	int y = m_pathInfo.m_moveInfo.yPos;
	if (randomPos != 0)
		m_mapRes->GetRandomPos(x, y, 1, 2, GetAccountID());
	pkt.xPos = (short)x;
	pkt.yPos = (short)y;
	memcpy_s(pkt.mapName, 16, m_characterInfo.mapName, 16);
	const char* name = g_monParameter.GetMonsterName(pkt.spriteType);
	if (name != NULL)
	{
		memcpy_s(pkt.NPCName, 24, name, 24);
		pkt.NPCName[23] = '\0';
		CNPC* mob = CCharacterMgr::GetObj()->AddNPC(&pkt, parentAID, 0);
		if (mob != NULL)
		{
			mob->SetSpeed(GetSpeed());
			return mob;
		}
	}
	return NULL;
}

// the percent starts at 0, so a call without a zone or a spider web leaves power at 0 (as in the base build)
// the later zones add the percents up and take them at the end, 2005 takes each at once
// OFFSET: 0x00550CFF
// FUNCTION: fn_07171
void CNPC::ModifyAttackPowerByEffective(CCharacter* target, int type, int& power)
{
	int percent = 0;
	int flags = GetEffective(EFST_SPECIALZONE, 0);
	if (flags != 0)
	{
		CSkill* skill = CCharacterMgr::GetObj()->GetSkill(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes);
		if (skill == NULL)
			ResetEffective(EFST_SPECIALZONE, 0);
		else if ((flags & 1) && type % 10 == 3)
		{
			if (skill->GetSKID() == SKID_SA_VOLCANO)
			{
				const int level = skill->m_level;
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VOLCANO, SM_GET_PLUSATTPOWER, level, 0, 0, MSGpar::CVar());
			}
		}
		else if ((flags & 2) && type % 10 == 1)
		{
			if (skill->GetSKID() == SKID_SA_DELUGE)
			{
				const int level = skill->m_level;
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_DELUGE, SM_GET_PLUSATTPOWER, level, 0, 0, MSGpar::CVar());
			}
		}
		else if ((flags & 4) && type % 10 == 4)
		{
			if (skill->GetSKID() == SKID_SA_VIOLENTGALE)
			{
				const int level = skill->m_level;
				percent = g_skillTypeInfoMgr.SendMsg(this, SKID_SA_VIOLENTGALE, SM_GET_PLUSATTPOWER, level, 0, 0, MSGpar::CVar());
			}
		}
	}
	if (type % 10 == 3 && target != NULL)
	{
		int web = EFST_SPIDERWEB;
		web = target->GetEffective(web, 0);
		if (web != 0)
		{
			percent += 200;
			target->ResetEffective(EFST_SPIDERWEB, 0);
			int x;
			int y;
			target->GetParameterValue(VAR_CURXPOS, x);
			target->GetParameterValue(VAR_CURYPOS, y);
			CSkill* wall = CCharacterMgr::GetObj()->GetSkill(SKID_PF_SPIDERWEB, x, y, m_mapRes);
			if (wall != NULL)
				CCharacterMgr::GetObj()->SendMsg(this, (CCharacter*)wall, CM_SKILL_EXPIRETIME, 500, 0, 0 , MSGpar::CVar());
		}
	}
	power = power * percent / 100;
}

// OFFSET: 0x00550A9E
// FUNCTION: fn_07170
void CNPC::Metamorphosis(SummonMobList* summonList)
{
	int first = 1;
	if (summonList == NULL)
		return;
	int num = summonList->num;
	int size = (int)summonList->summonMob.size();
	int done = 0;
	SummonMobList::MOB_LIST::iterator cur = summonList->summonMob.begin();
	SummonMobList::MOB_LIST::iterator next = cur;
	++next;	// kept one ahead of cur
	while (true)
	{
		int count;
		if (next != summonList->summonMob.end())
		{
			if (num == 1 && size > 1)
			{
				count = GetServerRandom(0, 20000) % size;
				if (count == 0)
				{
					++cur;
					++next;
					continue;
				}
			}
			else
			{
				count = GetServerRandom(0, 20000) % num;
				if (count == 0)
					count = 1;
			}
		}
		else
		{
			count = num - done;
		}
		if (count + done > num)
			count = num - done;
		unsigned long job = *cur;
		for (int i = 0; i < count; i++)
		{
			if (first)
			{
				const char* name = g_monParameter.GetMonsterName(job);
				if (name == NULL)
					return;
				CCharacterMgr::GetObj()->SendMsg(this, this, CM_CHANGE_SPRITE, job, 0, 0 , MSGpar::CVar());
				memcpy_s(m_characterInfo.accountName, 24, name, 24);
				m_characterInfo.accountName[23] = '\0';
#pragma pack(push, 1)
				struct PACKET_ZC_ACK_REQNAME
				{
					short PacketType;
					unsigned long AID;
					char CName[24];
				} packet;
#pragma pack(pop)
				packet.PacketType = HEADER_ZC_ACK_REQNAME;
				packet.AID = GetAccountID();
				memcpy_s(packet.CName, 24, m_characterInfo.accountName, 24);
				packet.CName[23] = '\0';
				MultiCast((char*)&packet, sizeof(packet));
				if (m_npcType != 29)
				{
					m_npcType = (unsigned char)g_monParameter.GetMonsterType(job);
					m_npcStateUpdater.SetFSM(g_fsmMgr.GetFSM(m_npcType));
					if (m_npcType == 11)
						SetCurrentFSMState(0);
				}
				ResetAllEffective(4);
				m_ATKPercentList.clear();
				m_DEFPercentList.clear();
				m_Scheduler.Init();
				m_InstantVar.Init();
				CCharacterMgr::GetObj()->SendMsg(this, this, CM_TIME_BODYSTATE, 0, 0, 0 , MSGpar::CVar());
				CCharacterMgr::GetObj()->SendMsg(this, this, CM_TIME_HEALTHSTATE, 0, 0, 0 , MSGpar::CVar());
				SetParameter();
				InitSkill();
				first = 0;
				m_characterInfo.GuildID = 0;
			}
			else
			{
				AddMonster(job, 0, 0);
			}
		}
		done += count;
		if (done >= num)
			return;
		++cur;
		++next;
	}
}

// OFFSET: 0x005500E0
// FUNCTION: fn_07160
void CNPC::DetectHidingCharacter(int range, SKILLATTACK_MSG* msg, int power, int offsetX, int offsetY)
{
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(offsetX + m_pathInfo.m_moveInfo.xPos,
		offsetY + m_pathInfo.m_moveInfo.yPos, range, &sections);
	for (int i = 0; i < 4; i++)
	{
		std::vector<CCharacter*>* list = sections.section[i];
		if (list == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = list->begin(); it != list->end(); ++it)
		{
			CCharacter* target = *it;
			if (target == NULL)
				continue;
			int mapID;
			int x;
			int y;
			target->GetParameterValue(VAR_MAPID, mapID);
			if (target->GetParameterValue(VAR_CURXPOS, x) != 0 && target->GetParameterValue(VAR_CURYPOS, y) != 0)
			{
				if (abs(offsetX - x + m_pathInfo.m_moveInfo.xPos) > range)
					continue;
				if (abs(offsetY - y + m_pathInfo.m_moveInfo.yPos) > range)
					continue;
				if (m_characterInfo.mapID != mapID)
					continue;
			}
			switch (target->GetType())
			{
			case PC_TYPE:
			case NPC_MOB_TYPE:
			{
				int found = 0;
				int state;
				target->GetParameterValue(VAR_EFFECTSTATE, state);
				if (state & 2)
				{
					found = 1;
					CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_RESET_EFFECTSTATE, 2, 0, 0, MSGpar::CVar());
				}
				if (state & 4)
				{
					if (target->GetEffective(EFST_CHASEWALK, 0) == 0)  // 0x550220
					{
						found = 1;
						CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_RESET_EFFECTSTATE, 4, 0, 0, MSGpar::CVar());
					}
					if (target->GetEffective(EFST_CLOAKINGEXCEED, 0))
					{
						found = 1;
						target->ResetEffective(EFST_CLOAKINGEXCEED, 0);
					}
				}
				if (found && msg != NULL)
				{
					msg->targetAID = target->GetAccountID();
					SkillAttack(msg, power, 100, false);
				}
				break;
			}
			case SKILL_TYPE:
			{
				int job;
				target->GetParameterValue(VAR_JOB, job);
				switch (job)
				{
				case JT_TRAP_BLASTMINE:
				case JT_TRAP_SKIDTRAP:
				case JT_TRAP_ANKLESNARE:
				case JT_TRAP_LANDMINE:
				case JT_TRAP_SHOCKWAVE:
				case JT_TRAP_SANDMAN:
				case JT_TRAP_FLASHER:
				case JT_TRAP_FREEZINGTRAP:
				case JT_TRAP_CLAYMORETRAP:
				case JT_TRAP_TALKIEBOX:
					if (((CSkill*)target)->m_trapState == TRAP_HIDDEN)
					{
						((CSkill*)target)->m_trapState = TRAP_NORMAL;
						((CSkill*)target)->NotifyUpdateSkillInfo();
					}
					break;
				}
				break;
			}
					}
				}
				}
			}

// the splash cells from the NPC's cell to in_To; a monster hits only players (all characters with skill 173),
// another NPC every character it may target

// ASB6 0x597ad5 (name ours); what it computes goes to SkillAttack's third parameter, as in ASB6
static bool NPC_JACKFROST_PreAttack(CNPC* const in_cpNPC, CCharacter* const in_cpTarget, SKILLATTACK_MSG& io_Msg, int& out_Percent)
{
	if (!in_cpTarget->IsTarget(in_cpNPC, 0))
		return false;
	int clevel = 0;
	in_cpNPC->GetParameterValue(VAR_CLEVEL, clevel);
	if (in_cpTarget->GetEffective(EFST_FROSTMISTY, 0) != 0)
		out_Percent = (int)((io_Msg.m_SKLevel * 300 + 1000) * (clevel / 100.0));
	else
		out_Percent = (int)((io_Msg.m_SKLevel + 5) * 100 * (clevel / 150.0));
	io_Msg.m_Flag = 1;
	return true;
}

// ASB6 0x597b5b (name ours): frozen for its VAL2
static void NPC_JACKFROST_PostAttack(CNPC* const in_cpNPC, const int in_SKLevel, CCharacter* const in_cpTarget)
{
	static CSkillTypeInfo2* cpSK_NPC_JACKFROST = static_cast<CSkillTypeInfo2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_JACKFROST));
	if (in_cpNPC->IsActor() == true)
	{
		const int attackMT = in_cpNPC->GetAttackMotionTime();
		in_cpNPC->SetHandicapState(BODY_FREEZING, in_cpTarget, 2000, attackMT, cpSK_NPC_JACKFROST->GetData(0x271a, in_SKLevel), 1, 0);
	}
}


// SearchCommand: the base build keeps it in this unit (0x4e560a, after SetRangedAttacked); its ICF folds it with
// CPC::SearchCommand, the name the cut gives it.
// OFFSET: 0x0049E5B1
// FUNCTION: fn_04281
COMMAND_QUEUE* CNPC::SearchCommand(unsigned long commandID)
{
	for (std::list<COMMAND_QUEUE>::iterator it = m_commandQueue.begin(); it != m_commandQueue.end(); ++it)
	{
		if (it->commandID == commandID)
			return &*it;
	}
	return NULL;
}

namespace {
struct NPC_WIDEHEALTHFEARoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054FA21
	// FUNCTION: fn_07146
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		m_owner->SetHandicapState(HEALTH_FEAR, a, 1000, 0, 0, 0, 0);
	}
	explicit NPC_WIDEHEALTHFEARoperation(CNPC* owner) : m_owner(owner) {}
	CNPC* m_owner;
};
struct NPC_WIDEBODYBURNNINGoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054F8D9
	// FUNCTION: fn_07143
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		m_owner->SetHandicapState(BODY_BURNNING, a, 1000, 0, 0, 0, 0);
	}
	explicit NPC_WIDEBODYBURNNINGoperation(CNPC* owner) : m_owner(owner) {}
	CNPC* m_owner;
};
struct NPC_WIDEFROSTMISTYoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054F9DD
	// FUNCTION: fn_07145
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		a->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM((CCharacter*)a), 1, 0, 0, 0);
	}
	explicit NPC_WIDEFROSTMISTYoperation(CNPC* owner) : m_owner(owner) {}
	CNPC* m_owner;
};
struct NPC_WIDE_COLDoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054FC50
	// FUNCTION: fn_07151
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		a->SetEffective(EFST_COLD, m_life, 1, 0, 0, 0);
	}
	NPC_WIDE_COLDoperation(CNPC* owner, int life) : m_owner(owner), m_life(life) {}
	CNPC* m_owner;
	int m_life;
};
struct NPC_WIDE_DEEP_SLEEPoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054FC91
	// FUNCTION: fn_07152
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		a->SetHandicapState(HANDICAPSTATE_DEEPSLEEP, (CCharacter*)a, 1000, 0, m_life, 0, 0);
	}
	NPC_WIDE_DEEP_SLEEPoperation(CNPC* owner, int life) : m_owner(owner), m_life(life) {}
	CNPC* m_owner;
	int m_life;
};
struct NPC_WIDESIRENoperation : public SkillStuff::Operation_BT {
	// OFFSET: 0x0054FB64
	// FUNCTION: fn_07148
	virtual void operator()(CActor* a) const
	{
		if (a == (CActor*)m_owner || !a->IsTarget((CCharacter*)m_owner, 8))
			return;
		a->SetEffective(EFST_SIREN, ESTATE_SIREN::ModifyTime(m_efstLife, (CCharacter*)a), m_level, ((CCharacter*)m_owner)->GetAccountID(), 0, 0);
	}
	NPC_WIDESIRENoperation(CNPC* owner, int level, int efstLife) : m_owner(owner), m_level(level), m_efstLife(efstLife) {}
	CNPC* m_owner;
	int m_level;
	int m_efstLife;
};
}


// OFFSET: 0x00555867
// FUNCTION: fn_07235
void CNPC::NPC_WIDEHEALTHFEAR(int level)
{
	static SK_NPC_WIDEHEALTHFEAR* cp = (SK_NPC_WIDEHEALTHFEAR*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEHEALTHFEAR);
	int range = cp->GetSplashRange(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDEHEALTHFEARoperation(this));
}

// OFFSET: 0x0055525D
// FUNCTION: fn_07229
void CNPC::NPC_WIDEBODYBURNNING(int level)
{
	static SK_NPC_WIDEBODYBURNNING* cp = (SK_NPC_WIDEBODYBURNNING*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEBODYBURNNING);
	int range = cp->GetSplashRange(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDEBODYBURNNINGoperation(this));
}

// OFFSET: 0x005557A4
// FUNCTION: fn_07234
void CNPC::NPC_WIDEFROSTMISTY(int level)
{
	static SK_NPC_WIDEFROSTMISTY* cp = (SK_NPC_WIDEFROSTMISTY*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDEFROSTMISTY);
	int range = cp->GetSplashRange(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDEFROSTMISTYoperation(this));
}

// OFFSET: 0x00556218
// FUNCTION: fn_07244
void CNPC::NPC_WIDE_COLD(int level)
{
	static SK_NPC_WIDECOLD* cpNPC_WIDECOLD = (SK_NPC_WIDECOLD*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDECOLD);
	int range = cpNPC_WIDECOLD->GetSplashRange(level);
	int lifeTM = cpNPC_WIDECOLD->GetLifeTM(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDE_COLDoperation(this, lifeTM));
}

// OFFSET: 0x005562F4
// FUNCTION: fn_07245
void CNPC::NPC_WIDE_DEEP_SLEEP(int level)
{
	static SK_NPC_WIDE_DEEP_SLEEP* cpNPC_WIDE_DEEP_SLEEP = (SK_NPC_WIDE_DEEP_SLEEP*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDE_DEEP_SLEEP);
	int range = cpNPC_WIDE_DEEP_SLEEP->GetSplashRange(level);
	int lifeTM = cpNPC_WIDE_DEEP_SLEEP->GetLifeTM(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDE_DEEP_SLEEPoperation(this, lifeTM));
}

// OFFSET: 0x00555B96
// FUNCTION: fn_07238
void CNPC::NPC_WIDESIREN(int level)
{
	static SK_NPC_WIDESIREN* cpNPC_WIDESIREN = (SK_NPC_WIDESIREN*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_WIDESIREN);
	int range = cpNPC_WIDESIREN->GetSplashRange(level);
	int lifeTM = cpNPC_WIDESIREN->GetLifeTM(level);
	const int xPos = m_pathInfo.GetXPos();
	const int yPos = m_pathInfo.GetYPos();
	SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(GetMapRes(), xPos, yPos, range), NPC_WIDESIRENoperation(this, level, lifeTM));
}


// OFFSET: 0x005511FE
// FUNCTION: fn_07175
void CNPC::NPC_ASSASSINCROSS(int level, int)
{
	unsigned long expire = timeGetTime() + 0x1d4c0;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int dx = -3; dx <= 3; ++dx) {
		for (int dy = -3; dy <= 3; ++dy) {
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
				m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, 0xa8, GetAccountID(), expire, (short)level, SKID_NPC_ASSASSINCROSS, 1, 0, 1, -1);
			if (skill)
				m_npcSkill.AddPlayingSkill(skill->GetAccountID(), 0x9eb, dx, dy);
		}
	}
}

// OFFSET: 0x00551DA1
// FUNCTION: fn_07185
void CNPC::NPC_DISSONANCE(int level)
{
	unsigned long expire = timeGetTime() + 0x7530;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int dx = -3; dx <= 3; ++dx) {
		for (int dy = -3; dy <= 3; ++dy) {
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
				m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, 0xa6, GetAccountID(), expire, (short)level, SKID_NPC_DISSONANCE, 1, 0, 1, -1);
			if (skill)
				m_npcSkill.AddPlayingSkill(skill->GetAccountID(), 0x9ec, dx, dy);
		}
	}
}

// OFFSET: 0x00554B9A
// FUNCTION: fn_07224
void CNPC::NPC_UGLYDANCE(int level)
{
	unsigned long expire = timeGetTime() + 0x7530;
	unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int dx = -3; dx <= 3; ++dx) {
		for (int dy = -3; dy <= 3; ++dy) {
			CSkill* skill = CCharacterMgr::GetObj()->CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + dx,
				m_pathInfo.m_moveInfo.yPos + dy, m_mapRes, 0xab, GetAccountID(), expire, (short)level, SKID_NPC_UGLYDANCE, 1, 0, 1, -1);
			if (skill)
				m_npcSkill.AddPlayingSkill(skill->GetAccountID(), 0x9ed, dx, dy);
		}
	}
}

// OFFSET: 0x0055C359
// FUNCTION: fn_07266
void CNPC::SA_LANDPROTECTOR(int in_SKLevel, int in_xPos, int in_yPos, int in_Duration)
{
	ResetEffective(EFST_GROUNDMAGIC, 0);
	DelSpecialZoneList();
	static const int s_range[6] = { 0, 3, 3, 4, 4, 5 };  // table at 0x7b2c8c in the base exe, indexed by level
	int range = s_range[min(_countof(s_range) - 1, max(1, in_SKLevel))];
	int min = -range;
	unsigned int groupID = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
	for (int x = min; x <= range; x++)
	{
		for (int y = min; y <= range; y++)
		{
			CCharacterMgr::GetObj()->CreateSkill2(groupID, in_xPos + x, in_yPos + y, m_mapRes, 157, GetAccountID(),
				timeGetTime() + in_Duration, (short)in_SKLevel, SKID_SA_LANDPROTECTOR, 1, 0, 0, -1);
		}
	}
}

namespace {
// OFFSET: 0x0055050F
// FUNCTION: fn_07163
bool IsEnableStrip(CCharacter* in_cpTarget, int in_SKID)
{
	int efst;
	int resist;
	unsigned long location;
	switch (in_SKID)
	{
	case SKID_RG_STRIPWEAPON: efst = EFST_NOEQUIPWEAPON; resist = EFST_PROTECTWEAPON; location = LOCATION_RARM; break;
	case SKID_RG_STRIPSHIELD: efst = EFST_NOEQUIPSHIELD; resist = EFST_PROTECTSHIELD; location = LOCATION_LARM; break;
	case SKID_RG_STRIPARMOR: efst = EFST_NOEQUIPARMOR; resist = EFST_PROTECTARMOR; location = LOCATION_BODY; break;
	case SKID_RG_STRIPHELM: efst = EFST_NOEQUIPHELM; resist = EFST_PROTECTHELM; location = LOCATION_HEAD2; break;
	default: return false;
	}
	if (!in_cpTarget->GetEffective(efst, 0))
	{
		if (in_cpTarget->GetEffectState() & EFFECTSTATE_MADOGEAR)
			return false;
		if (in_cpTarget->GetEffective(resist, 0))
			return false;
		IVItEquipItem* item = static_cast<CPC*>(in_cpTarget)->GetEquipItem(location);
		if (item == NULL)
			return false;
		if (in_SKID == SKID_RG_STRIPSHIELD)
		{
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp == NULL || itp->IsWeapon())
				return false;
		}
		return true;
	}
	return false;
}
}


// base: the target (ecx/esi) is the stripped character, this is the source (edx/edi)
// OFFSET: 0x0055C283
// FUNCTION: fn_07265
bool CNPC::RG_STRIPWEAPON(CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData, bool in_bForce)
{
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (IsEnableStrip(in_cpTarget, SKID_RG_STRIPWEAPON))
		{
			int srcDex = 0;
			int targetDex = 0;
			GetParameterValue(VAR_DEX, srcDex);
			in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
			int rate;
			if (!in_bForce)
				rate = in_pData->data1 + 2 * (srcDex - targetDex);
			else
				rate = 1000;
			if (GetServerRandom(0, 20000) % 1000 < rate)
			{
				int time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
				reinterpret_cast<CPC*>(in_cpTarget)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_RARM);
				reinterpret_cast<CPC*>(in_cpTarget)->CheckWeaponState();
				CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x32, time, 1, MSGpar::CVar());
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x0055C1AD
// FUNCTION: fn_07264
bool CNPC::RG_STRIPSHIELD(CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData, bool in_bForce)
{
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (IsEnableStrip(in_cpTarget, SKID_RG_STRIPSHIELD))
		{
			int srcDex = 0;
			int targetDex = 0;
			GetParameterValue(VAR_DEX, srcDex);
			in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
			int rate;
			if (!in_bForce)
				rate = in_pData->data1 + 2 * (srcDex - targetDex);
			else
				rate = 1000;
			if (GetServerRandom(0, 20000) % 1000 < rate)
			{
				int time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
				reinterpret_cast<CPC*>(in_cpTarget)->TakeOffEquip(LOCATION_LARM);
				reinterpret_cast<CPC*>(in_cpTarget)->CheckWeaponState();
				reinterpret_cast<CPC*>(in_cpTarget)->SetEffective(EFST_NOEQUIPSHIELD, time, 1, 0, 0, 0);
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x0055BFFE
// FUNCTION: fn_07262
bool CNPC::RG_STRIPARMOR(CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData, bool in_bForce)
{
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (IsEnableStrip(in_cpTarget, SKID_RG_STRIPARMOR))
		{
			int srcDex = 0;
			int targetDex = 0;
			GetParameterValue(VAR_DEX, srcDex);
			in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
			int rate;
			if (!in_bForce)
				rate = in_pData->data1 + 2 * (srcDex - targetDex);
			else
				rate = 1000;
			if (GetServerRandom(0, 20000) % 1000 < rate)
			{
				int time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
				reinterpret_cast<CPC*>(in_cpTarget)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_BODY);
				reinterpret_cast<CPC*>(in_cpTarget)->CheckWeaponState();
				CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x34, time, 1, MSGpar::CVar());
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x0055C0D4
// FUNCTION: fn_07263
bool CNPC::RG_STRIPHELM(CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData, bool in_bForce)
{
	if (in_cpTarget->GetType() == PC_TYPE)
	{
		if (IsEnableStrip(in_cpTarget, SKID_RG_STRIPHELM))
		{
			int srcDex = 0;
			int targetDex = 0;
			GetParameterValue(VAR_DEX, srcDex);
			in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
			int rate;
			if (!in_bForce)
				rate = in_pData->data1 + 2 * (srcDex - targetDex);
			else
				rate = 1000;
			if (GetServerRandom(0, 20000) % 1000 < rate)
			{
				int time = ((in_pData->data5 + 4) * 30 - targetDex + srcDex) * 500;
				reinterpret_cast<CPC*>(in_cpTarget)->m_pcitemInventoryMgr.TakeOffEquip(LOCATION_HEAD2);
				reinterpret_cast<CPC*>(in_cpTarget)->CheckWeaponState();
				CCharacterMgr::GetObj()->SendMsg(NULL, in_cpTarget, CM_SETEFFECTIVE, 0x35, time, 1, MSGpar::CVar());
				return true;
			}
		}
	}
	return false;
}

// OFFSET: 0x0055C6DE
// FUNCTION: fn_07268
void CNPC::ST_FULLSTRIP(CCharacter* in_cpTarget, MSG_TYPE4_FIVEDWORD* in_pData)
{
	if (in_cpTarget->GetType() != PC_TYPE)
		return;
	int srcDex = 0;
	int targetDex = 0;
	GetParameterValue(VAR_DEX, srcDex);
	in_cpTarget->GetParameterValue(VAR_DEX, targetDex);
	int rate = in_pData->data1 + 2 * (srcDex - targetDex);
	if (rate < in_pData->data1)
		rate = in_pData->data1;
	if (GetServerRandom(0, 20000) % 1000 >= rate)
		return;
	RG_STRIPWEAPON(in_cpTarget, in_pData, true);
	RG_STRIPSHIELD(in_cpTarget, in_pData, true);
	RG_STRIPARMOR(in_cpTarget, in_pData, true);
	RG_STRIPHELM(in_cpTarget, in_pData, true);
}

// OFFSET: 0x0055BDFE
// FUNCTION: fn_07260
void CNPC::PA_PRESSURE(CCharacter* target, MSG_TYPE4_FIVEDWORD* msg)
{
	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return;
	int effectState;
	target->GetParameterValue(VAR_EFFECTSTATE, effectState);
	if ((effectState & (EFFECTSTATE_BURROW | EFFECTSTATE_SPECIALHIDING)) != 0)
		return;
	NotifySkillAction(this, this, target, msg->data1, 1, (short)msg->data5, SKID_PA_PRESSURE);
	if (target->GetType() == PC_TYPE)
	{
		int sp;
		target->GetParameterValue(VAR_SP, sp);
		sp = (msg->data5 + 3) * sp * 5 / 100;
		target->UpdateParameterValue(VAR_SP, -sp);
	}
}

// OFFSET: 0x0055D8BC
// FUNCTION: fn_07278
void CNPC::SummonMonster(SummonMobList* summonList, unsigned short skill, int a, int b)
{
	if (summonList->summonMob.size() == 0)
		return;
	const int num = summonList->num;
	SummonMobList::MOB_LIST::iterator it = summonList->summonMob.begin();
	for (int i = 1; i <= num; ++i)
	{
		// fewer kinds than monsters: start the list again
		if (it == summonList->summonMob.end())
			it = summonList->summonMob.begin();
		CCharacter* mob = AddMonster(*it, a, b);
		if (mob != NULL)
			NotifyUseSkill(skill, mob->GetAccountID(), mob->GetAccountID(), 0, true);
		++it;
	}
}

// SplashNapalmBeat: the neighbours the NPC has told about itself (a copy of its cache) that stand next to (x, y)
// take the beat. The range is 1 and the cut drops it.
// OFFSET: 0x0055D769
// FUNCTION: fn_07277
void CNPC::SplashNapalmBeat(SKILLATTACK_MSG* msg, short x, short y, int range, unsigned long exceptAID)
{
	std::vector<ClientCache*>& cache = m_neighborCache.GetListPoint();
	std::vector<ClientCache*>::iterator it = cache.begin();
	const int count = (int)cache.size();
	ClientCache* list = new ClientCache[count];
	int i = 0;
	for (; it != cache.end(); ++it)
	{
		memcpy_s(&list[i], sizeof(ClientCache), *it, sizeof(ClientCache));
		++i;
	}
	msg->actionType = ACTION_SPLASH;
	const int baseDamage = msg->par1;
	for (int i = 0; i < count; ++i)
	{
		CCharacter* target = CCharacterMgr::GetObj()->FindCharacterByIndex(list[i].AID, 0);
		if (target == NULL)
			continue;
		int tx, ty;
		target->GetParameterValue(VAR_CURXPOS, tx);
		target->GetParameterValue(VAR_CURYPOS, ty);
		if (target->GetAccountID() == exceptAID)
			continue;
		if (abs(x - tx) > range || abs(y - ty) > range)
			continue;
		msg->targetAID = target->GetAccountID();
		msg->par1 = baseDamage - GetModifiedTargetTotalMDEF(target);
		msg->par1 = msg->par1 <= 0 ? 1 : msg->par1;
		SkillAttack(msg, 100, 100, false);
	}
	delete[] list;
}

#pragma pack(push, 1)
struct NpcTeleportNotify
{
	unsigned short header;
	unsigned long AID;
	unsigned char type;
};
#pragma pack(pop)


// the eight-way direction code from a position step (the base inlines it into MO_EXTREMITYFIST)
static __forceinline int AegisNpcDirection(int dx, int dy)
{
	if (dx == 0)
		return dy >= 0 ? 4 : 0;
	if (dx > 0)
	{
		if (dy < 0)
			return 1;
		return dy == 0 ? 2 : 3;
	}
	if (dy < 0)
		return 7;
	return dy == 0 ? 6 : 5;
}

// FOLDED: fn_03959
void CNPC::GetPushedPosition2(int in_xPos, int in_yPos, int in_Dir, int in_Distance, PosInfo& out_Pos)
{
	if (m_mapRes == NULL)
	{
		out_Pos.x = in_xPos;
		out_Pos.y = in_yPos;
		return;
	}
	int i;
	for (i = 1; i <= in_Distance; ++i)
	{
		if (!m_mapRes->IsMovableCell(in_xPos - GetDirectionX(in_Dir) * i, in_yPos - GetDirectionY(in_Dir) * i))
			break;
	}
	out_Pos.x = in_xPos - GetDirectionX(in_Dir) * (i - 1);
	out_Pos.y = in_yPos - GetDirectionY(in_Dir) * (i - 1);
}

// MO_EXTREMITYFIST: the target takes the skill hit, then is pushed 3 cells away from the NPC.
// OFFSET: 0x00550972
// FUNCTION: fn_07169
void CNPC::MO_EXTREMITYFIST(CCharacter* target, SKILLATTACK_MSG* msg)
{
	int level = GetAttackPoint(target, 0x10f, 0);
	msg->par1 += (m_characterInfo.maxsp * level * 10) / 100 + level * 8;
	msg->par1 -= GetModifiedTargetTotalDEF(target);
	if (msg->par1 < 0)
		msg->par1 = 0;
	msg->msgtype = 1;
	SkillAttack(msg, 100, 100, 0);

	PosInfo targetPos;
	target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	target->GetParameterValue(VAR_CURYPOS, targetPos.y);
	int srcX = m_pathInfo.m_moveInfo.xPos;
	int dx = targetPos.x - srcX;
	int srcY = m_pathInfo.m_moveInfo.yPos;
	int dy = targetPos.y - srcY;
	int dir = AegisNpcDirection(dx, dy);
	PosInfo pos;
	GetPushedPosition2(srcX, srcY, dir, 3, pos);
	CCharacterMgr::GetObj()->SendMsg(this, this, CM_MOVE_STOP, pos.x, pos.y, 3, MSGpar::CVar());  // the NPC itself moves
}

// CR_ACIDDEMONSTRATION: the NPC's Acid Demonstration. Base enters with ecx = the target and the NPC
// as the first stack argument (LTCG convention), so the subjects are: the target's VIT (param 15),
// the NPC's attack and magic power against the target, the target's type and status, the NPC's
// SkillAttack, and the weapon/armor break goes to the target.
// OFFSET: 0x0054FF52
// FUNCTION: fn_07158
void CNPC::CR_ACIDDEMONSTRATION(CCharacter* target, const MSG_TYPE4_FIVEDWORD* const data, SKILLATTACK_MSG& msg)
{
	int vit = 0;
	const int skLevel = (int)data->data5;
	target->GetParameterValue(VAR_VIT, vit);
	int attack = GetAttackPoint(target, 490, 0);
	int magic = GetMagicAttackModifiedPower(target, 100, 100, 490, 0);
	msg.par1 = (magic + attack) * skLevel * vit * 7 / 100;  // ASB7 0x54ff52: in 32 bits, as before
	int defense = (GetModifiedTargetTotalDEF(target) + GetModifiedTargetTotalMDEF(target)) / 2;
	msg.par1 -= defense;
	if (msg.par1 < 0)
		msg.par1 = 0;
	if (target->GetType() == PC_TYPE)
		msg.par1 /= 2;
	if (target->GetEffective(EFST_DA_EARPLUG, 0) != 0)
		msg.par1 = msg.par1 * 7 / 20;
	msg.msgtype = 1;
	msg.m_Flag = 1;
	if (SkillAttack(&msg, 100, 100, false) != 0)
	{
		if (GetServerRandom(0, 20000) % 100 < data->data2)
		{
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0, MSGpar::CVar());
		}
	}
}

// MO_BALKYOUNG: the hit on the target, then every other character within 3 cells of it is pushed 5 cells away from
// the NPC and gets the stun state (3) for 700 ms.
// OFFSET: 0x00550733
// FUNCTION: fn_07168
void CNPC::MO_BALKYOUNG(CCharacter* target, int a, SKILLATTACK_MSG* msg)
{
	PosInfo myPos = { m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 0 };
	PosInfo targetPos = { 0 };
	target->GetParameterValue(VAR_CURXPOS, targetPos.x);
	target->GetParameterValue(VAR_CURYPOS, targetPos.y);

	if (SkillAttack(msg, a, 100, false) == 0)
		return;

	CMapRes* mapRes = target->m_mapRes;
	if (mapRes == NULL)
		return;

	NEIGHBORHOOD_SECTION result;
	result.section[0] = NULL;
	result.section[1] = NULL;
	result.section[2] = NULL;
	result.section[3] = NULL;
	mapRes->GetNeighborhoodSections(targetPos.x, targetPos.y, 3, &result);

	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = result.section[i];
		if (section == NULL)
			continue;

		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			CCharacter* ch = *it;
			if (ch == NULL || this == ch || ch == target)
				continue;

			if (ch->GetType() == NPC_MOB_TYPE)
				continue;
			if (ch->GetType() == PC_TYPE && ((CPC*)ch)->m_pcBattle.m_optionInfo.neverKnockBack > 0)
				continue;

			PosInfo chPos = { 0 };
			PosInfo pushed = { 0 };
			ch->GetParameterValue(VAR_CURXPOS, chPos.x);
			ch->GetParameterValue(VAR_CURYPOS, chPos.y);
			if (abs(targetPos.x - chPos.x) > 3 || abs(targetPos.y - chPos.y) > 3)
				continue;

			GetPushedPosition(myPos, chPos, 5, pushed);

			COMMAND_QUEUE command;
			command.commandID = KNUCKBACKED_IN;
			command.executionTime = timeGetTime() + 0x226;
			command.sender = m_characterInfo.accountID;
			command.par1 = ch->GetAccountID();
			command.par2 = pushed.x;
			command.par3 = pushed.y;
			InsertCommand(&command);

			SetHandicapState(BODY_STUN, ch, 0x2bc, 0x226, 0, 0, 0);
		}
	}
}

// OnTeleportCharacter: the NPC, then each mob it owns, moves to the spot (the one in info, or a random one on the
// map). info points at { int ?; short x; short y; char mapName[] } and c is not used.
// OFFSET: 0x00557D01
// FUNCTION: fn_07253
void CNPC::OnTeleportCharacter(__int64 info, int useInfo, int c)
{
	const char* teleport = (const char*)info;
	CMapRes* mapRes = m_mapRes;
	if (teleport != NULL)
	{
		if (strcmp(teleport + 8, mapRes->m_mapName) != 0)
		{
			mapRes = InstanceCMapResMgr()->GetMapRes(teleport + 8);
			if (mapRes == NULL)
				return;
		}
	}
	if (GetEffective(EFST_STOP, 0))
		ResetEffective(EFST_STOP, 0);
	NpcTeleportNotify notify;
	notify.header = 0x80;
	notify.AID = GetAccountID();
	notify.type = 3;
	MultiCast((char*)&notify, 7 , 25);
	int x, y;
	if (useInfo != 0)
	{
		x = *(const short*)(teleport + 4);
		y = *(const short*)(teleport + 6);
	}
	else if (!m_mapRes->GetRandomPos(x, y))
	{
		GetParameterValue(VAR_CURXPOS, x);
		GetParameterValue(VAR_CURYPOS, y);
	}
	m_npcUpdater.RemoveSectionMgr();
	m_mapRes = mapRes;
	m_characterInfo.mapID = mapRes->GetID();
	if (!m_npcUpdater.InitPosition(x, y, 0))
		CCharacterMgr::GetObj()->SendMsg(NULL, this, CM_DISAPPEAR, 0, 0, 0 , MSGpar::CVar());
	m_neighborCache.Reset();
	for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
	{
		CNPC* mob = (CNPC*)CCharacterMgr::GetObj()->FindCharacter(it->AID, 1);
		if (mob != NULL)
		{
			mob->SetCurrentFSMState(0);
			NpcTeleportNotify mobNotify;
			mobNotify.header = 0x80;
			mobNotify.AID = mob->GetAccountID();
			mobNotify.type = 3;
			mob->MultiCast((char*)&mobNotify, 7 , 25);
			mob->m_npcUpdater.RemoveSectionMgr();
			if (!mob->m_npcUpdater.InitPosition(x, y, 0))
				CCharacterMgr::GetObj()->SendMsg(NULL, mob, CM_DISAPPEAR, 0, 0, 0 , MSGpar::CVar());
			mob->m_neighborCache.Reset();
		}
	}
}

// The collide splash (the monster's version): the target is pushed one cell at a time in in_Dir. First the characters of
// the sections around the source are gathered in one list (each with its section). A character next to the new cell is
// hit too and pushed on in a random direction with one cell less. in_CollideMap counts each character's hits (at most 2).
// At the end the target gets the skill damage at its last cell.
void CNPC::CollideSplashAttack(int in_Damage, CCharacter* const in_cpSrc, CCharacter* const in_cpTarget, int in_Dir,
	unsigned short in_SKID, int in_Count, std::map<CCharacter*, CollideInfo>& in_CollideMap)
{
	if (m_mapRes == NULL || in_Count <= 0)
		return;
	int half = (in_Count + 1) / 2;
	PosInfo pos;
	in_cpTarget->GetParameterValue(VAR_CURXPOS, pos.x);
	in_cpTarget->GetParameterValue(VAR_CURYPOS, pos.y);
	std::vector<std::pair<std::vector<CCharacter*>*, CCharacter*> > list;
	PosInfo srcPos;
	in_cpSrc->GetParameterValue(VAR_CURXPOS, srcPos.x);
	in_cpSrc->GetParameterValue(VAR_CURYPOS, srcPos.y);
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->GetNeighborhoodSections(srcPos.x, srcPos.y, half, &sections);
	for (int i = 0; i < 4; ++i)
	{
		std::vector<CCharacter*>* section = sections.section[i];
		if (section == NULL)
			continue;
		for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
		{
			if (*it == NULL)
				continue;
			list.push_back(std::make_pair(section, *it));
		}
	}
	int hit = 0;
	for (int n = 0; n < half; ++n)
	{
		pos.x += g_backpedalTable[in_Dir][0];
		pos.y += g_backpedalTable[in_Dir][1];
		if (!m_mapRes->IsMovableCell(pos.x, pos.y))
		{
			pos.x -= g_backpedalTable[in_Dir][0];
			pos.y -= g_backpedalTable[in_Dir][1];
			break;
		}
		hit = 0;
		for (std::vector<std::pair<std::vector<CCharacter*>*, CCharacter*> >::iterator it = list.begin(); it != list.end(); ++it)
		{
			CCharacter* other = it->second;
			if (other == (CCharacter*)this || in_cpSrc == in_cpTarget)
				continue;
			if (!other->IsTarget((CCharacter*)this, 0))
				continue;
			PosInfo otherPos;
			other->GetParameterValue(VAR_CURXPOS, otherPos.x);
			other->GetParameterValue(VAR_CURYPOS, otherPos.y);
			if (abs(pos.x - otherPos.x) > 1 || abs(pos.y - otherPos.y) > 1)
				continue;
			std::map<CCharacter*, CollideInfo>::iterator found = in_CollideMap.find(other);
			if (found != in_CollideMap.end())
			{
				if (found->second.count >= 2)
					continue;
				found->second.count++;
				found->second.sectionList = it->first;
			}
			else
			{
				CollideInfo& info = in_CollideMap[other];
				info.sectionList = it->first;
				info.count = 1;
			}
			CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_KNOCKBACK, pos.x, pos.y, 0, MSGpar::CVar());
			this->CollideSplashAttack(in_Damage, in_cpTarget, other, GetServerRandom(0, 20000) % 8, in_SKID,
				in_Count - 1, in_CollideMap);
			hit++;
		}
		if (hit > 0)
			break;
	}
	SKILLATTACK_MSG msg;
	msg.SKID = in_SKID;
	msg.targetAID = in_cpTarget->GetAccountID();
	msg.actionType = ACTION_SPLASH;
	short level = (short)GetSKLevel(in_SKID);
	msg.m_SKLevel = level;
	msg.skLevel = level;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)pos.x;
	msg.m_Cell2 = (short)pos.y;
	if (static_cast<CActor*>(this)->SkillAttack(&msg, in_Damage, 100, false))
		CCharacterMgr::GetObj()->SendMsg(this, in_cpTarget, CM_KNOCKBACK, msg.m_Cell1, msg.m_Cell2, 0, MSGpar::CVar());
}

extern bool IsOn_SA_LANDPROTECTOR(CCharacter* in_cpCharacter);

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_USE_SKILL_ASB6
{
	short PacketType;
	unsigned short SKID;
	int level;
	unsigned long targetAID;
	unsigned long srcAID;
	unsigned char result;
};

struct PACKET_ZC_NOTIFY_GROUNDSKILL_ASB6
{
	short PacketType;
	unsigned short SKID;
	unsigned long AID;
	short level;
	short xPos;
	short yPos;
	unsigned long startTime;
};
#pragma pack(pop)

struct NPC_COMEToperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit NPC_COMEToperation(CNPC* in_cpNPC)
		: m_cpNPC(in_cpNPC)
	{
	}
	// OFFSET: 0x0054F12F
	// FUNCTION: fn_07129
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->IsTarget(m_cpNPC, 0) != 0 && in_cpActor->GetType() != NPC_MOB_TYPE
			&& !IsOn_SA_LANDPROTECTOR(in_cpActor))
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0055F5B7
	// FUNCTION: fn_07286
	void final(int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent1, int in_ATKPercent2, int in_ATKPercent3, int in_ATKPercent4) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_COMET;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_Cell1 = (short)in_xPos;
			msg.m_Cell2 = (short)in_yPos;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 20;
			msg.m_Flag = 1;
			msg.Property = -1;
			msg.bSilenceSkill = false;
			int xPos = 0;
			int yPos = 0;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			int percent = in_ATKPercent4;
			if (abs(in_xPos - xPos) <= 3 && abs(in_yPos - yPos) <= 3)
				percent = in_ATKPercent1;
			else if (abs(in_xPos - xPos) <= 5 && abs(in_yPos - yPos) <= 5)
				percent = in_ATKPercent2;
			else if (abs(in_xPos - xPos) <= 7 && abs(in_yPos - yPos) <= 7)
				percent = in_ATKPercent3;
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) != 0)
				m_cpNPC->SetHandicapState(BODY_BURNNING, target, 1000, 0, 0, 0, 0);
		}
	}
};

class CTask_NPC_PULSESTRIKE2 : public ActorScheduler::CTask
{
public:
	struct NPC_PULSESTRIKE2operation : public SkillStuff::Operation_BT
	{
		CNPC* m_cpNPC;
		mutable std::vector<CActor*> m_List;

		// INLINED
		explicit NPC_PULSESTRIKE2operation(CNPC* in_cpNPC)
			: m_cpNPC(in_cpNPC)
		{
		}
		// FOLDED: fn_02587
		virtual void operator()(CActor* in_cpActor) const
		{
			if (in_cpActor != m_cpNPC && in_cpActor->IsTarget(m_cpNPC, 0) != 0)
				m_List.push_back(in_cpActor);
		}
		// OFFSET: 0x0055F45D
		// FUNCTION: fn_07285
		void final(int in_ATKPercent, int in_Property) const
		{
			if (m_List.empty())
				return;
			for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			{
				CActor* target = *iter;
				SKILLATTACK_MSG msg;
				msg.SKID = SKID_NPC_PULSESTRIKE2;
				msg.srcAID = m_cpNPC->GetAccountID();
				msg.targetAID = target->GetAccountID();
				msg.m_HitCount = 1;
				msg.m_SKLevel = 1;
				msg.skLevel = 1;
				msg.Property = (char)in_Property;
				msg.msgtype = 1;
				msg.actionType = ACTION_SKILL;
				msg.par1 = m_cpNPC->m_characterInfo.atk1;
				PosInfo targetPos = { 0 };
				PosInfo pos = { 0 };
				PosInfo pushed = { 0 };
				m_cpNPC->GetParameterValue(VAR_CURXPOS, pos.x);
				m_cpNPC->GetParameterValue(VAR_CURYPOS, pos.y);
				target->GetParameterValue(VAR_CURXPOS, targetPos.x);
				target->GetParameterValue(VAR_CURYPOS, targetPos.y);
				m_cpNPC->GetPushedPosition(pos, targetPos, 3, pushed);
				const int& xPos = pushed.x;
				const int& yPos = pushed.y;
				msg.m_Cell1 = (short)xPos;
				msg.m_Cell2 = (short)yPos;
				if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
					CCharacterMgr::GetObj()->SendMsg(m_cpNPC, target, CM_KNOCKBACK, xPos, yPos, 1, MSGpar::CVar());
			}
		}
	};

	int m_Property;
	int m_ATKPercent;
	int m_AttackCount;
	int m_IntervalTM;
	int m_Count;

	// OFFSET: 0x0054EA38
	// FUNCTION: fn_07121
	CTask_NPC_PULSESTRIKE2() : CTask(99, timeGetTime()), m_Count(0)
	{
		// GLOBAL: gl_03638
		static SK_NPC_PULSESTRIKE2* cpSK_NPC_PULSESTRIKE2 = static_cast<SK_NPC_PULSESTRIKE2*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_PULSESTRIKE2));
		m_Property = cpSK_NPC_PULSESTRIKE2->GetProperty();
		m_ATKPercent = cpSK_NPC_PULSESTRIKE2->GetATKPercent(1);
		m_AttackCount = cpSK_NPC_PULSESTRIKE2->GetAttackCount();
		m_IntervalTM = cpSK_NPC_PULSESTRIKE2->GetIntervalTM();
		m_Time = timeGetTime() + 200;
	}
	// INLINED
	virtual ~CTask_NPC_PULSESTRIKE2() {}

	// OFFSET: 0x0054EC42
	// FUNCTION: fn_07124
	virtual bool operator()(CActor* in_cpActor)
	{
		CNPC* npc = (CNPC*)in_cpActor;
		NPC_PULSESTRIKE2operation op(npc);
		int xPos = 0;
		int yPos = 0;
		npc->GetParameterValue(VAR_CURXPOS, xPos);
		npc->GetParameterValue(VAR_CURYPOS, yPos);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(npc->GetMapRes(), xPos, yPos, 5), op);
		npc->NotifyGroundSkillUsing(SKID_NPC_PULSESTRIKE2, 1, (short)xPos, (short)yPos, timeGetTime());
		op.final(m_ATKPercent, m_Property);
		m_Time += m_IntervalTM;
		++m_Count;
		if (m_Count >= m_AttackCount)
			return true;
		return false;
	}
};

struct NPC_WIDEWEBoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;

	// INLINED
	explicit NPC_WIDEWEBoperation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	// OFFSET: 0x0054FBF4
	// FUNCTION: fn_07150
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->GetType() == PC_TYPE)
		{
			m_cpNPC->InsertAddEffectTarget(EFST_WIDEWEB, in_cpActor->GetAccountID());
			in_cpActor->SetEffective(EFST_WIDEWEB, 3000, m_cpNPC->GetAccountID(), 0, 0, 0);
		}
	}
};

struct NPC_WIDESUCKoperation : public SkillStuff::Operation_BT
{
	CActor* m_cpActor;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit NPC_WIDESUCKoperation(CActor* in_cpActor) : m_cpActor(in_cpActor) {}
	// OFFSET: 0x0054FBB9
	// FUNCTION: fn_07149
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpActor != in_cpActor && in_cpActor->GetType() == PC_TYPE && in_cpActor->GetState() != CHARACTER_STATE_DEAD)
			m_List.push_back((CPC*)in_cpActor);
	}
	// OFFSET: 0x0055F79A
	// FUNCTION: fn_07288
	void final(int in_Percent) const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CPC* target = (CPC*)*iter;
			int maxHP = 0;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			target->UpdateParameterValue(VAR_HP, (int)(maxHP * in_Percent / -100.0));
			int hp = 0;
			target->GetParameterValue(VAR_HP, hp);
			if (hp <= 0)
				target->m_pcClientUpdater.OnDead(m_cpActor->GetAccountID());
		}
	}
};

class CTask_NPC_WIDESUCK : public ActorScheduler::CTask
{
public:
	int m_SuckCount;
	int m_SuckPercent;
	int m_ApplyRange;
	int m_Count;

	// INLINED
	CTask_NPC_WIDESUCK(int in_SuckCount, int in_SuckPercent, int in_ApplyRange)
		: CTask(108, timeGetTime()), m_SuckCount(in_SuckCount), m_SuckPercent(in_SuckPercent), m_ApplyRange(in_ApplyRange), m_Count(0)
	{
		m_Time = timeGetTime();
	}
	// INLINED
	virtual ~CTask_NPC_WIDESUCK() {}

	// OFFSET: 0x0054ED18
	// FUNCTION: fn_07125
	virtual bool operator()(CActor* in_cpActor)
	{
		if (m_Count > m_SuckCount)
			return true;
		if (in_cpActor->GetType() != NPC_MOB_TYPE)
			return true;
		++m_Count;
		m_Time += 1000;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		{
			PACKET_ZC_NOTIFY_GROUNDSKILL_ASB6 packet;
			packet.PacketType = HEADER_ZC_NOTIFY_GROUNDSKILL;
			packet.SKID = SKID_NPC_WIDESUCK;
			packet.AID = in_cpActor->GetAccountID();
			packet.level = -1;
			packet.xPos = (short)xPos;
			packet.yPos = (short)yPos;
			packet.startTime = timeGetTime();
			in_cpActor->MultiCast((char*)&packet, sizeof(packet));
		}
		NPC_WIDESUCKoperation op(in_cpActor);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpActor->GetMapRes(), xPos, yPos, m_ApplyRange), op);
		op.final(m_SuckPercent);
		return false;
	}
};

struct NPC_FIRESTORMoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit NPC_FIRESTORMoperation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	// OFFSET: 0x0054F272
	// FUNCTION: fn_07132
	virtual void operator()(CActor* in_cpActor) const
	{
		CCharacter* target = in_cpActor;
		if (target != m_cpNPC && target->IsActor() && target->IsTarget(m_cpNPC, 8) != 0)
			m_List.push_back(static_cast<CActor*>(target));
	}
	// OFFSET: 0x0055BEB1
	// FUNCTION: fn_07261
	void final() const
	{
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			if (target == NULL)
				continue;
			// GLOBAL: gl_03642
			static SK_NPC_FIRESTORM* cpSK_NPC_FIRESTORM = static_cast<SK_NPC_FIRESTORM*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_FIRESTORM));
			PosInfo pos;
			target->GetParameterValue(VAR_CURXPOS, pos.x);
			target->GetParameterValue(VAR_CURYPOS, pos.y);
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_FIRESTORM;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)m_SKLevel;
			msg.actionType = ACTION_SPLASH;
			msg.m_HitCount = 1;
			msg.srcAID = m_cpNPC->GetAccountID();
			msg.m_Cell1 = (short)pos.x;
			msg.m_Cell2 = (short)pos.y;
			msg.Property = 3;
			msg.par1 = m_cpNPC->m_characterInfo.atk2;
			int percent = cpSK_NPC_FIRESTORM->GetATKPercent(m_SKLevel);
			static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false);
			target->SetEffective(EFST_BURNT, 10000, 1, 0, 0, 0);
		}
	}
};

class CTask_NPC_FIRESTORM : public ActorScheduler::CTask
{
public:
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_ApplyRange;
	int m_ATKPercent;
	int m_Count;

	// OFFSET: 0x0054E9CE
	// FUNCTION: fn_07120
	CTask_NPC_FIRESTORM(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_ApplyRange, int in_ATKPercent)
		: CTask(110, timeGetTime()), m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount),
		  m_ApplyRange(in_ApplyRange), m_ATKPercent(in_ATKPercent), m_Count(0)
	{
		m_Time = timeGetTime();
	}
	// INLINED
	virtual ~CTask_NPC_FIRESTORM() {}

	// OFFSET: 0x0054EB7F
	// FUNCTION: fn_07123
	virtual bool operator()(CActor* in_cpActor)
	{
		++m_Count;
		m_Time += 1000;
		int xPos = 0;
		int yPos = 0;
		in_cpActor->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpActor->GetParameterValue(VAR_CURYPOS, yPos);
		NPC_FIRESTORMoperation op(m_cpNPC, m_SKLevel);
		SkillStuff::ForEachActor(SkillStuff::GetNeighborActorList(in_cpActor->GetMapRes(), xPos, yPos, m_ApplyRange), op);
		op.final();
		if (m_AttackCount <= m_Count)
			return true;
		return false;
	}
};

class NPC_REVERBERATIONoperation : public SkillStuff::Operation_BT
{
public:
	mutable std::vector<CCharacter*> m_List;
	CNPC* m_cpNPC;

	// INLINED
	explicit NPC_REVERBERATIONoperation(CNPC* in_cpNPC) : m_cpNPC(in_cpNPC) {}
	// OFFSET: 0x004C506A
	// FUNCTION: fn_04729
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() == PC_TYPE)
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0055F700
	// FUNCTION: fn_07287
	int final(int in_SKLevel, unsigned long in_SkillAID, int in_ATKPercent) const
	{
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_REVERBERATION;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.srcAID = in_SkillAID;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			int xPos;
			int yPos;
			target->GetParameterValue(VAR_CURXPOS, xPos);
			target->GetParameterValue(VAR_CURYPOS, yPos);
			msg.targetAID = target->GetAccountID();
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false);
		}
		return m_List.size();
	}
};

struct NPC_LEX_AETERNAoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;

	// INLINED
	explicit NPC_LEX_AETERNAoperation(CNPC* in_cpNPC, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel)
	{
	}
	// OFFSET: 0x0054F4A9
	// FUNCTION: fn_07135
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor != m_cpNPC && in_cpActor->IsActor() && in_cpActor->IsTarget(m_cpNPC, 0) != 0 && 1 != in_cpActor->GetBodyState()
			&& 2 != in_cpActor->GetBodyState())
			CCharacterMgr::GetObj()->SendMsg(m_cpNPC, in_cpActor, CM_SETEFFECTIVE, 0x16, 9999, 1, MSGpar::CVar());
	}
};

struct NPC_ARROWSTORMoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_ATKPercent;
	short m_xPos;
	short m_yPos;

	// INLINED
	explicit NPC_ARROWSTORMoperation(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_ATKPercent, int in_xPos, int in_yPos)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount), m_ATKPercent(in_ATKPercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos)
	{
	}
	// OFFSET: 0x0054F031
	// FUNCTION: fn_07127
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_ARROWSTORM;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = (short)m_AttackCount;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

struct NPC_CHEALoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	PARAMVALUE m_HealAmount;

	// INLINED
	explicit NPC_CHEALoperation(CNPC* in_cpNPC, PARAMVALUE in_HealAmount)
		: m_cpNPC(in_cpNPC), m_HealAmount(in_HealAmount)
	{
	}
	// OFFSET: 0x0054F0B9
	// FUNCTION: fn_07128
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor->GetType() != NPC_MOB_TYPE || in_cpActor->GetState() == CHARACTER_STATE_DEAD)
			return;
		in_cpActor->ResetEffective(EFST_BITESCAR, 0);
		CCharacterMgr::GetObj()->SendMsg(m_cpNPC, in_cpActor, CM_HEAL_HP, m_HealAmount, 0, 0, MSGpar::CVar());
		m_cpNPC->NotifyUseSkill(SKID_AB_CHEAL, in_cpActor->GetAccountID(), m_cpNPC->GetAccountID(), (AEGIS_USESKILL_LEVEL)m_HealAmount, true);
	}
};

struct NPC_SR_CURSEDCIRCLEoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_LifeTM;
	int m_StonePercent;

	// INLINED
	explicit NPC_SR_CURSEDCIRCLEoperation(CNPC* in_cpNPC, int in_LifeTM, int in_StonePercent)
		: m_cpNPC(in_cpNPC), m_LifeTM(in_LifeTM), m_StonePercent(in_StonePercent)
	{
	}
	// OFFSET: 0x0054F719
	// FUNCTION: fn_07140
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		if (in_cpActor->GetState() == CHARACTER_STATE_DEAD || in_cpActor->GetEffective(EFST_ONAIR, 0) != 0)
			return;
		if (in_cpActor->GetType() == PC_TYPE && ((CPC*)in_cpActor)->IsInvincibleTime() == true)
			return;
		in_cpActor->SetHandicapState(HEALTH_SILENCE, in_cpActor, m_StonePercent, 0, 0, 0, 0);
		if (in_cpActor->GetEffective(EFST_CURSEDCIRCLE_TARGET, 0) == 0)
		{
			in_cpActor->SetEffective(EFST_CURSEDCIRCLE_TARGET, m_LifeTM, m_cpNPC->GetAccountID(), 0, 0, 0);
			static_cast<CActor*>(m_cpNPC)->InsertAddEffectTarget(EFST_CURSEDCIRCLE_TARGET, in_cpActor->GetAccountID());
		}
	}
};

struct NPC_DRAGONBREATHoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	short m_xPos;
	short m_yPos;
	int m_ApplyRange;
	int m_Property;
	int m_StatePercent;
	int m_ATKPercent;
	int m_SKLevel;

	// INLINED
	explicit NPC_DRAGONBREATHoperation(CNPC* in_cpNPC, int in_xPos, int in_yPos, int in_ApplyRange, int in_Property, int in_StatePercent, int in_ATKPercent, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ApplyRange(in_ApplyRange), m_Property(in_Property), m_StatePercent(in_StatePercent), m_ATKPercent(in_ATKPercent), m_SKLevel(in_SKLevel)
	{
	}
	// OFFSET: 0x0054F177
	// FUNCTION: fn_07130
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_DRAGONBREATH;
		msg.srcAID = m_cpNPC->GetAccountID();
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		msg.actionType = ACTION_SPLASH;
		msg.Property = (char)m_Property;
		msg.m_Flag = 1;
		int percent = m_ATKPercent;
		if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) != 1)
			return;
		if (m_Property == 3)
			m_cpNPC->SetHandicapState(BODY_BURNNING, in_cpActor, m_StatePercent, 0, 0, 0, 0);
		else if (m_Property == 1)
			m_cpNPC->SetHandicapState(HANDICAPSTATE_FROSTMISTY, in_cpActor, m_StatePercent, 0, 0, 0, 0);
	}
};

struct NPC_FATALMENACEoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	mutable std::vector<CActor*> m_List;

	// INLINED
	explicit NPC_FATALMENACEoperation(CNPC* in_cpNPC)
		: m_cpNPC(in_cpNPC)
	{
	}
	// OFFSET: 0x0054F245
	// FUNCTION: fn_07131
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC != in_cpActor && in_cpActor->IsTarget(m_cpNPC, 8) != 0)
			m_List.push_back(in_cpActor);
	}
	// OFFSET: 0x0055F1A0
	// FUNCTION: fn_07283
	void final(int in_SKLevel, int in_ATKPercent, int in_WarpPercent) const
	{
		if (m_List.empty())
			return;
		const unsigned long now = timeGetTime();
		CMapRes* mapRes = m_cpNPC->GetMapRes();
		int xPos = 0;
		int yPos = 0;
		m_cpNPC->GetParameterValue(VAR_CURXPOS, xPos);
		m_cpNPC->GetParameterValue(VAR_CURYPOS, yPos);
		int warpX = xPos;
		int warpY = yPos;
		if (mapRes->GetRandomPosExceptWarp(warpX, warpY) == 0)
			return;
		int warpCount = 0;
		for (std::vector<CActor*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CActor* target = *iter;
			SKILLATTACK_MSG msg;
			msg.SKID = SKID_NPC_FATALMENACE;
			msg.targetAID = target->GetAccountID();
			msg.m_SKLevel = (short)in_SKLevel;
			msg.skLevel = (short)in_SKLevel;
			msg.m_HitCount = 1;
			msg.actionType = ACTION_SPLASH;
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) == 0)
				continue;
			if (GetServerRandom(0, 20000) % 1000 > in_WarpPercent)
				continue;
			int x = warpX;
			int y = warpY;
			if (mapRes->GetRandomPosByRange(x, y, 2, 2, 0) == 0)
				continue;
			COMMAND_QUEUE command;
			command.commandID = TELEPORT_IN;
			command.executionTime = now + 500 + warpCount * 50;
			command.sender = m_cpNPC->GetAccountID();
			command.par1 = (unsigned long)mapRes->m_mapName;
			command.par2 = x;
			command.par3 = y;
			command.par4 = 0;
			target->InsertCommand(&command);
			++warpCount;
		}
		if (warpCount > 0)
		{
			COMMAND_QUEUE command;
			command.commandID = TELEPORT_IN;
			command.executionTime = now + 300;
			command.sender = m_cpNPC->GetAccountID();
			command.par1 = (unsigned long)mapRes->m_mapName;
			command.par2 = warpX;
			command.par3 = warpY;
			command.par4 = 0;
			static_cast<CActor*>(m_cpNPC)->InsertCommand(&command);
		}
	}
};

struct NPC_MAGMA_ERUPTIONoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;
	int m_AttackCount;
	int m_StunPercent;

	// INLINED
	explicit NPC_MAGMA_ERUPTIONoperation(CNPC* in_cpNPC, int in_SKLevel, int in_xPos, int in_yPos, int in_ATKPercent, int in_AttackCount, int in_StunPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent), m_AttackCount(in_AttackCount), m_StunPercent(in_StunPercent)
	{
	}
	// OFFSET: 0x0054F51A
	// FUNCTION: fn_07136
	virtual void operator()(CActor* in_cpActor) const
	{
		if (in_cpActor == m_cpNPC || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_MAGMA_ERUPTION;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		msg.targetAID = in_cpActor->GetAccountID();
		int percent = m_ATKPercent;
		if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false) == 1)
			m_cpNPC->SetHandicapState(BODY_STUN, in_cpActor, m_StunPercent, m_cpNPC->GetAttackMotionTime(), 0, 0, 0);
	}
};

struct NPC_MANDRAGORAoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_SuccessPercent;
	int m_LifeTM;
	int m_EFSTVal3;
	int m_EFSTVal2;

	// INLINED
	explicit NPC_MANDRAGORAoperation(CNPC* in_cpNPC, int in_SKLevel, int in_SuccessPercent, int in_LifeTM, int in_EFSTVal3, int in_EFSTVal2)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_SuccessPercent(in_SuccessPercent), m_LifeTM(in_LifeTM), m_EFSTVal3(in_EFSTVal3), m_EFSTVal2(in_EFSTVal2)
	{
	}
	// OFFSET: 0x0054F5B9
	// FUNCTION: fn_07137
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		if (in_cpActor->GetState() == CHARACTER_STATE_DEAD)
			return;
		int percent = m_SuccessPercent;
		if (GetServerRandom(0, 20000) % 100 < percent)
			in_cpActor->SetEffective(EFST_MANDRAGORA, m_LifeTM, m_SKLevel, m_EFSTVal2, m_EFSTVal3, 0);
	}
};

struct NPC_RAYOFGENESISoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_AttackCount;
	int m_StatePercent;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;

	// INLINED
	explicit NPC_RAYOFGENESISoperation(CNPC* in_cpNPC, int in_SKLevel, int in_AttackCount, int in_StatePercent, int in_xPos, int in_yPos, int in_ATKPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_AttackCount(in_AttackCount), m_StatePercent(in_StatePercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent)
	{
	}
	// OFFSET: 0x0054F698
	// FUNCTION: fn_07139
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_RAYOFGENESIS;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = (short)m_AttackCount;
		msg.actionType = ACTION_SPLASH;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

struct NPC_VENOMIMPRESSoperation : public SkillStuff::Operation_BT
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_LifeTM;
	int m_ReducePercent;
	short m_xPos;
	short m_yPos;
	int m_ATKPercent;

	// INLINED
	explicit NPC_VENOMIMPRESSoperation(CNPC* in_cpNPC, int in_SKLevel, int in_LifeTM, int in_ReducePercent, int in_xPos, int in_yPos, int in_ATKPercent)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_LifeTM(in_LifeTM), m_ReducePercent(in_ReducePercent), m_xPos((short)in_xPos), m_yPos((short)in_yPos), m_ATKPercent(in_ATKPercent)
	{
	}
	// OFFSET: 0x0054F7DF
	// FUNCTION: fn_07141
	virtual void operator()(CActor* in_cpActor) const
	{
		if (m_cpNPC == in_cpActor || in_cpActor->IsTarget(m_cpNPC, 8) == 0)
			return;
		in_cpActor->SetEffective(EFST_VENOMIMPRESS, m_LifeTM, m_ReducePercent, 0, 0, 0);
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_VENOMIMPRESS;
		msg.targetAID = in_cpActor->GetAccountID();
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_HitCount = 1;
		msg.actionType = ACTION_SPLASH;
		msg.m_Flag = 1;
		msg.m_Cell1 = m_xPos;
		msg.m_Cell2 = m_yPos;
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, 100, false);
	}
};

class CTask_WL_TETRAVORTEX_NPC : public ActorScheduler::CTask
{
public:
	int m_Count;
	int m_Percent;
	SKILLATTACK_MSG m_Msg;

	// OFFSET: 0x0054EB1A
	// FUNCTION: fn_07122
	CTask_WL_TETRAVORTEX_NPC(const SKILLATTACK_MSG& in_Msg, int in_Percent)
		: CTask(0x2a, timeGetTime()), m_Count(0), m_Percent(in_Percent), m_Msg(in_Msg)
	{
		m_Time = timeGetTime() + 200;
	}
	// INLINED
	virtual ~CTask_WL_TETRAVORTEX_NPC() {}

	// OFFSET: 0x0054EE27
	// FUNCTION: fn_07126
	virtual bool operator()(CActor* in_cpActor)
	{
		CNPC* npc = (CNPC*)in_cpActor;
		CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(m_Msg.targetAID);
		if (target == NULL || npc->GetMapRes() != target->GetMapRes())
			return true;
		if (target->GetType() == PC_TYPE && ((CPC*)target)->IsDeadState())
			return true;
		if (m_Count >= 4)
		{
			CActor* actor = (CActor*)target;
			switch (GetServerRandom(0, 20000) % 4)
			{
			case 0:
				npc->SetHandicapState(BODY_BURNNING, actor, 1000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_FIRE, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 1:
				target->SetEffective(EFST_FROSTMISTY, ESTATE_FROSTMISTY::GetDefaultLifeTM(target), m_Msg.m_SKLevel, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WATER, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 2:
				npc->SetHandicapState(HEALTH_BLOODING, actor, 10000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WIND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			case 3:
				npc->SetHandicapState(BODY_STUN, actor, 1000, 0, 0, 0, 0);
				npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_GROUND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
				break;
			}
			return true;
		}
		if (m_Count == 0)
		{
			m_Msg.Property = 0;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_FIRE, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 1)
		{
			m_Msg.Property = 2;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WIND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 2)
		{
			m_Msg.Property = 1;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_WATER, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		else if (m_Count == 3)
		{
			m_Msg.Property = 3;
			npc->NotifyUseSkill(SKID_WL_TETRAVORTEX_GROUND, m_Msg.targetAID, npc->GetAccountID(), 1, true);
		}
		static_cast<CActor*>(npc)->SkillAttack(&m_Msg, m_Percent, 100, false);
		++m_Count;
		m_Time += 200;
		return false;
	}
};

struct NPC_IGNITIONBREAKoperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_xPos;
	int m_yPos;
	int m_SKLevel;
	// INLINED
	NPC_IGNITIONBREAKoperation(CNPC* in_cpNPC, int in_xPos, int in_yPos, int in_SKLevel)
		: m_cpNPC(in_cpNPC), m_xPos(in_xPos), m_yPos(in_yPos), m_SKLevel(in_SKLevel) {}
	// OFFSET: 0x0054F36A
	// FUNCTION: fn_07134
	virtual void operator()(CCharacter* in_cpTarget) const
	{
	// GLOBAL: gl_00907
	static SK_NPC_IGNITIONBREAK* cpSK_NPC_IGNITIONBREAK = static_cast<SK_NPC_IGNITIONBREAK*>(g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_IGNITIONBREAK));
		if (m_cpNPC == in_cpTarget || in_cpTarget->IsTarget(m_cpNPC, 0) == 0)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_IGNITIONBREAK;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.skLevel = (short)m_SKLevel;
		msg.m_Cell1 = (short)m_xPos;
		msg.m_Cell2 = (short)m_yPos;
		msg.Property = (char)cpSK_NPC_IGNITIONBREAK->GetProperty();
		int xPos = 0;
		int yPos = 0;
		in_cpTarget->GetParameterValue(VAR_CURXPOS, xPos);
		in_cpTarget->GetParameterValue(VAR_CURYPOS, yPos);
		const int xDistance = abs(m_xPos - xPos);
		const int yDistance = abs(m_yPos - yPos);
		const int percent = cpSK_NPC_IGNITIONBREAK->GetATKPercentAt(xDistance, yDistance, m_SKLevel);
		static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, percent, 100, false);
	}
};

struct NPC_POISON_BUSTERoperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	mutable std::vector<CCharacter*> m_List;
	// INLINED
	explicit NPC_POISON_BUSTERoperation(CNPC* in_cpNPC) : m_cpNPC(in_cpNPC) {}
	// OFFSET: 0x0054F628
	// FUNCTION: fn_07138
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || !in_cpTarget->IsActor())
			return;
		int property = PROPERTY_NOTHING;
		CCharacter* cpTarget = in_cpTarget;
		cpTarget->GetParameterValue(VAR_PROPERTY, property);
		if (property % 10 == 5 || (static_cast<CActor*>(in_cpTarget)->GetHealthState() & (HEALTHSTATE_POISON | HEALTHSTATE_HEAVYPOISON)) == 0 || in_cpTarget->IsTarget(m_cpNPC, 0) == 0)
			return;
		m_List.push_back(cpTarget);
	}

	// OFFSET: 0x0055F3B7
	// FUNCTION: fn_07284
	void SkillAttack(int in_SKLevel, int in_ATKPercent, int in_xPos, int in_yPos) const
	{
		if (m_List.empty())
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_POISON_BUSTER;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)in_SKLevel;
		msg.skLevel = (short)in_SKLevel;
		msg.m_HitCount = 1;
		msg.m_Cell1 = (short)in_xPos;
		msg.m_Cell2 = (short)in_yPos;
		for (std::vector<CCharacter*>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
		{
			CCharacter* target = *iter;
			msg.targetAID = target->GetAccountID();
			if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, in_ATKPercent, 100, false) != 0)
			{
				target->UpdateParameterValue(VAR_RESETHEALTHSTATE, 1);
				target->UpdateParameterValue(VAR_RESETHEALTHSTATE, 0x80);
			}
		}
	}
};

struct NPC_WIDEDISPELoperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	// INLINED
	NPC_WIDEDISPELoperation(CNPC* in_cpNPC, int in_SKLevel) : m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel) {}
	// OFFSET: 0x0054F914
	// FUNCTION: fn_07144
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || in_cpTarget->IsTarget(m_cpNPC, 0) == 0 || in_cpTarget->GetType() != PC_TYPE)
			return;
		CPC* pc = static_cast<CPC*>(in_cpTarget);
		if (pc->IsInvincibleTime() == true || pc->GetEffective(EFST_SOULLINK, 0) == 0x11 || CPC::GetCategorySecondJob(pc->m_characterInfo.job) == JT_LINKER)
			return;
		static_cast<CActor*>(pc)->ResetAllEffective(1);
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(NULL, pc, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
		m_cpNPC->NotifyUseSkill(SKID_NPC_WIDEDISPEL, pc->GetAccountID(), m_cpNPC->GetAccountID(), m_SKLevel, true);
	}
};

struct NPC_WIDESTUN2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDESTUN2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// OFFSET: 0x0054F884
	// FUNCTION: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDEBLEEDING2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDEBLEEDING2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDESILENCE2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDESILENCE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDESTONE2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDESTONE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDESLEEP2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDESLEEP2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDECURSE2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDECURSE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDECONFUSE2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDECONFUSE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_WIDEFREEZE2HandicapOperation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_State;
	int m_SKLevel;
	int m_Percent;
	int m_Time;
	// INLINED
	NPC_WIDEFREEZE2HandicapOperation(CNPC* in_cpNPC, int in_State, int in_SKLevel, int in_Percent, int in_Time)
		: m_cpNPC(in_cpNPC), m_State(in_State), m_SKLevel(in_SKLevel), m_Percent(in_Percent), m_Time(in_Time) {}
	// FOLDED: fn_07142
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget || m_State <= 0 || in_cpTarget->GetParameterValue64(VAR_CLASS) == 1 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(m_State, in_cpTarget, m_Percent, 0, m_Time, 0, 0);
	}
};

struct NPC_Helljugement2Operation : public SkillStuff::Operation_BT_V2
{
	CNPC* m_cpNPC;
	int m_SKLevel;
	int m_ATKPercent;
	int m_HitPercent;
	int m_CursePercent;
	int m_CurseTime;
	// INLINED
	__forceinline NPC_Helljugement2Operation(CNPC* in_cpNPC, int in_SKLevel, int in_ATKPercent, int in_HitPercent, int in_CursePercent, int in_CurseTime)
		: m_cpNPC(in_cpNPC), m_SKLevel(in_SKLevel), m_ATKPercent(in_ATKPercent), m_HitPercent(in_HitPercent),
		m_CursePercent(in_CursePercent), m_CurseTime(in_CurseTime) {}
	// OFFSET: 0x0054F2B1
	// FUNCTION: fn_07133
	virtual void operator()(CCharacter* in_cpTarget) const
	{
		if (m_cpNPC == in_cpTarget)
			return;
		SKILLATTACK_MSG msg;
		msg.SKID = SKID_NPC_HELLJUDGEMENT2;
		msg.targetAID = in_cpTarget->GetAccountID();
		msg.srcAID = m_cpNPC->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.skLevel = (short)m_SKLevel;
		msg.m_SKLevel = (short)m_SKLevel;
		msg.m_Cell1 = (short)m_cpNPC->GetParameterValue64(VAR_CURXPOS);
		msg.m_Cell2 = (short)m_cpNPC->GetParameterValue64(VAR_CURYPOS);
		if (static_cast<CActor*>(m_cpNPC)->SkillAttack(&msg, m_ATKPercent, m_HitPercent, false) == 0 || in_cpTarget->IsTarget(m_cpNPC, 8) == 0)
			return;
		m_cpNPC->SetHandicapState(HEALTH_CURSE, in_cpTarget, m_CursePercent, m_cpNPC->GetParameterValue64(VAR_ATTACKMT), m_CurseTime, 0, 0);
	}
};
}

// The push splash (the monster's version): the damage to every target on the cells of an area and a push away from the
// monster. A monster (type 5) hits only the players (type 0).

#include "NPCSkillAttackAsb6.inl"
#include "NPCSkillAttackAsb7.inl"
#include "NPCSplashAsb7.inl"

#define NPC_CREATE_SKILL(x, y, job, tick, level, skill, a, b, c) \
	CCharacterMgr::GetObj()->CreateSkill2(group, (x), (y), m_mapRes, (job), m_characterInfo.accountID, (tick), (short)(level), (skill), (a), (b), (c), -1)

void MG_THUNDERSTORM(CActor* in_cpCaster, int in_xPos, int in_yPos, int in_SKLevel, int in_SPCost);
  // PC1st_Magician.cpp

std::pair<int, std::vector<SKILL_CELL_OFFSET> > GetFireWallCells(short in_xPos, short in_yPos, int in_toX, int in_toY);  // CharacterMgr.cpp

// OFFSET: 0x005568D3
// FUNCTION: fn_07252
void CNPC::OnGroundSkill(int in_SKID, int in_TargetAID, int in_Par)
{
	MSG_TYPE5_SIXDWORD* data = (MSG_TYPE5_SIXDWORD*)in_Par;
	int xPos = (int)data->data1;
	int yPos = (int)data->data2;
	const int SKLevel = (int)data->data6;
	ReduceSPByUseSkill(data->data5);
	bool notify = true;

	switch (in_SKID)
	{
	case SKID_BS_HAMMERFALL:
	{
		if (SKLevel == 10)
		{
			SplashAttack(100, (short)xPos, (short)yPos, 0, 12, 2, m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(SKID_BS_HAMMERFALL, SKLevel, 0), 1000, (int)data->data4);
		}
		else
		{
			SplashAttack(100, (short)xPos, (short)yPos, 0, 2, 2, m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(SKID_BS_HAMMERFALL, SKLevel, 0), data->data3, (int)data->data4);
		}
		break;
	}
	case SKID_AC_SHOWER:
	{
		SplashAttack(data->data3, (short)xPos, (short)yPos, 1, 2, 2, m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(in_SKID, SKLevel, 0), data->data3, 1);
		break;
	}
	case SKID_MG_SAFETYWALL:
	{
		const CSkill* const pneuma = CCharacterMgr::GetObj()->GetSkillByJob(0x85, xPos, yPos, m_mapRes);
		const CSkill* const safetyWall = CCharacterMgr::GetObj()->GetSkillByJob(0x7e, xPos, yPos, m_mapRes);
		if (pneuma != NULL || safetyWall != NULL)
			return;
		const int amount = m_characterInfo.Int * 65 + GetMaxSP() + SKLevel * 300;
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		NPC_CREATE_SKILL(xPos, yPos, 0x7e, timeGetTime() + data->data4, SKLevel, SKID_MG_SAFETYWALL, data->data3, amount, 0);
		break;
	}
	case SKID_WZ_METEOR:
	{
		if (SKLevel == 10)
		{
			const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int i = 0; i < 30; ++i)
			{
				NPC_CREATE_SKILL(xPos - 16 + GetServerRandom(0, 20000) % 33, yPos - 16 + GetServerRandom(0, 20000) % 33, 0x86,
					timeGetTime() + 10000, SKLevel, SKID_WZ_METEOR, i + 1, 0, 0);
			}
		}
		else
		{
			const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
			for (int i = 0; i < data->data3; ++i)
			{
				NPC_CREATE_SKILL(xPos - 3 + GetServerRandom(0, 20000) % 7, yPos - 3 + GetServerRandom(0, 20000) % 7, 0x86,
					timeGetTime() + 10000, SKLevel, SKID_WZ_METEOR, i + 1, 0, 0);
			}
		}
		const int motionTime = GetAttackMotionTime();
		m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
		return;
	}
	case SKID_WZ_VERMILION:
	{
		int n = SKLevel != 10 ? 5 : 7;
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int a = -n; a <= n; ++a)
			for (int b = -n; b <= n; ++b)
				NPC_CREATE_SKILL(xPos + a, yPos + b, 0x86, timeGetTime() + 0xfa0, SKLevel, 0x55, 1, 0, 0);
		break;
	}
	case SKID_WZ_STORMGUST:
	{
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int a = -4; a <= 4; ++a)
			for (int b = -4; b <= 4; ++b)
				NPC_CREATE_SKILL(xPos + a, yPos + b, 0x86, timeGetTime() + data->data4, SKLevel, 0x59, 1, 0, 0);
		break;
	}
	case SKID_WZ_HEAVENDRIVE:
	{
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int a = -2; a <= 2; ++a)
			for (int b = -2; b <= 2; ++b)
				NPC_CREATE_SKILL(xPos + a, yPos + b, 0x86, timeGetTime() + 0xc8, SKLevel, 0x5b, 1, 0, 0);
		break;
	}
	case SKID_WZ_QUAGMIRE:
	{
		if (CCharacterMgr::GetObj()->FastFindCharacter(in_TargetAID) == NULL)
			return;
		int count = 0;
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int a = -2; a <= 2; ++a)
		{
			for (int b = -2; b <= 2; ++b)
			{
				if (NPC_CREATE_SKILL(xPos + a, yPos + b, 0x8e, timeGetTime() + data->data4, SKLevel, 0x5c, 1, 0, 0) != NULL)
					++count;
			}
		}
		if (count != 0)
			NotifyGroundSkillUsing(SKID_WZ_QUAGMIRE, (short)SKLevel, (short)xPos, (short)yPos, timeGetTime());
		const int motionTime = GetAttackMotionTime();
		m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
		return;
	}
	case SKID_AS_VENOMDUST:
	{
		PosInfo pos;
		GetParameterValue(VAR_CURXPOS, pos.x);
		GetParameterValue(VAR_CURYPOS, pos.y);
		m_mapRes->GetRandomPos(pos.x, pos.y, 1, 3, GetAccountID());
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		NPC_CREATE_SKILL(pos.x, pos.y, 0x92, timeGetTime() + data->data4, SKLevel, 0x8c, 1, 0, 0);
		for (int i = -1; i <= 1; i += 2)
		{
			NPC_CREATE_SKILL(pos.x + i, pos.y, 0x92, timeGetTime() + data->data4, SKLevel, 0x8c, 1, 0, 0);
			NPC_CREATE_SKILL(pos.x, pos.y + i, 0x92, timeGetTime() + data->data4, SKLevel, 0x8c, 1, 0, 0);
		}
		break;
	}
	case SKID_HT_SKIDTRAP: case SKID_HT_LANDMINE: case SKID_HT_ANKLESNARE: case SKID_HT_SHOCKWAVE: case SKID_HT_SANDMAN: case SKID_HT_FLASHER: case SKID_HT_FREEZINGTRAP: case SKID_HT_CLAYMORETRAP:
	case SKID_MA_SKIDTRAP: case SKID_MA_LANDMINE: case SKID_MA_SANDMAN: case SKID_MA_FREEZINGTRAP:
	{
		int job;
		switch (in_SKID)
		{
		case SKID_HT_SKIDTRAP: case SKID_MA_SKIDTRAP: job = JT_TRAP_SKIDTRAP; break;
		case SKID_HT_LANDMINE: case SKID_MA_LANDMINE: job = JT_TRAP_LANDMINE; break;
		case SKID_HT_ANKLESNARE: job = JT_TRAP_ANKLESNARE; break;
		case SKID_HT_SHOCKWAVE: job = JT_TRAP_SHOCKWAVE; break;
		case SKID_HT_SANDMAN: case SKID_MA_SANDMAN: job = JT_TRAP_SANDMAN; break;
		case SKID_HT_FLASHER: job = JT_TRAP_FLASHER; break;
		case SKID_HT_FREEZINGTRAP: case SKID_MA_FREEZINGTRAP: job = JT_TRAP_FREEZINGTRAP; break;
		case SKID_HT_CLAYMORETRAP: job = JT_TRAP_CLAYMORETRAP; break;
		default: return;
		}
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		CSkill* obj = NPC_CREATE_SKILL(xPos, yPos, job, timeGetTime() + data->data4, SKLevel, in_SKID, 0xdac, 0, 0);
		if (obj != NULL && GetType() == 9)
			CCharacterMgr::GetObj()->SendMsg(this, m_characterInfo.accountID, CM_MODIFY_SKILLCOUNT, in_SKID, 0, 1, MSGpar::CVar());
		break;
	}
	case SKID_MG_FIREWALL:
		MG_FIREWALL(SKLevel, xPos, yPos, (int)data->data4);
		break;
	case SKID_MG_THUNDERSTORM:
		MG_THUNDERSTORM(this, xPos, yPos, SKLevel, 0);
		break;
	case SKID_AL_PNEUMA:
	{
		xPos = m_pathInfo.m_moveInfo.xPos;
		yPos = m_pathInfo.m_moveInfo.yPos;
		for (int x = -1; x <= 1; ++x)
		{
			for (int y = -1; y <= 1; ++y)
			{
				const CSkill* const pneuma = CCharacterMgr::GetObj()->GetSkillByJob(0x85, xPos + x, yPos + y, m_mapRes);
				const CSkill* const safetyWall = CCharacterMgr::GetObj()->GetSkillByJob(0x7e, xPos + x, yPos + y, m_mapRes);
				if (pneuma != NULL || safetyWall != NULL)
					return;
			}
		}
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		CCharacterMgr::GetObj()->CreateSkill3(0x85, m_mapRes, xPos, yPos, group, -1, m_characterInfo.accountID, timeGetTime() + data->data4,
			(short)SKLevel, SKID_AL_PNEUMA, 10000, 0, 0);
		break;
	}
	case SKID_PR_SANCTUARY:
	{
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int a = -2; a <= 2; ++a)
		{
			for (int b = -2; b <= 2; ++b)
			{
				if (abs(a) == 2 && abs(b) == 2)
					continue;
				NPC_CREATE_SKILL(xPos + a, yPos + b, 0x83, timeGetTime() + data->data4, SKLevel, 0x46, 1, 0, 0);
			}
		}
		m_npcSkill.m_sanctuaryCnt = SKLevel + 3;
		break;
	}
	case SKID_WZ_FIREPILLAR:
	{
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		NPC_CREATE_SKILL(xPos, yPos, 0x87, timeGetTime() + data->data4, SKLevel, SKID_WZ_FIREPILLAR, 1, 0, 0);
		break;
	}
	case SKID_WZ_ICEWALL:
	{
		PosInfo cells[5];
		GetIceWallNeighborCells((short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, xPos, yPos, 2, cells);
		int count = 0;
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int i = 0; i < 5; ++i)
		{
			if (NPC_CREATE_SKILL(cells[i].x, cells[i].y, 0x8d, timeGetTime() + data->data3, SKLevel, 0x57, data->data4, 0, 0) != NULL)
				++count;
		}
		if (count == 0)
			return;
		break;
	}
	case SKID_CR_GRANDCROSS:
	case SKID_NPC_GRANDDARKNESS:
	{
		PosInfo pos[30] = { 0 };
		int n = GetGrandCrossPos(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 3, pos);
		const unsigned long AID = GetAccountID();
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int i = 0; i < n; ++i)
			CCharacterMgr::GetObj()->CreateSkill2(group, pos[i].x, pos[i].y, m_mapRes, 0x86, AID, timeGetTime() + data->data4,
				(short)SKLevel, in_SKID, in_SKID != SKID_CR_GRANDCROSS ? 3 : 1, 0, 0, -1);
		SetEffective(EFST_NOACTION, data->data4, 1, 0, 0, 0);
		break;
	}
	case SKID_MO_BODYRELOCATION:
	{
		m_mapRes->GetRandomPosByRange(xPos, yPos, 1, 1, GetAccountID());
		OnMoveStop(xPos, yPos, 1, 0);
		break;
	}
	case SKID_SA_LANDPROTECTOR:
		SA_LANDPROTECTOR(SKLevel, xPos, yPos, data->data4);
		break;
	// the common end tells the clients once more, as in ASB6
	case SKID_AM_DEMONSTRATION:
	{
		const unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		NPC_CREATE_SKILL(xPos, yPos, 0xb1, timeGetTime() + data->data4, SKLevel, SKID_AM_DEMONSTRATION, 1, 0, 0);
		break;
	}
	case SKID_NPC_VENOMFOG:
		VENOMFOG(SKLevel);
		break;
	case SKID_NPC_COMET:
		COMET(SKLevel);
		break;
	case SKID_NPC_ICEMINE:
		ICEMINE(SKLevel);
		break;
	case SKID_NPC_FLAMECROSS:
		FLAMECROSS(SKLevel);
		break;
	case SKID_NPC_STORMGUST2:
		STORMGUST2(SKLevel, (int)data->data4);
		break;
	case SKID_NPC_LEX_AETERNA:
		LEX_AETERNA(SKLevel);
		break;
	case SKID_NPC_DRAGONBREATH:
		DRAGONBREATH(SKLevel, xPos, yPos);
		break;
	case SKID_NPC_MAGMA_ERUPTION:
		MAGMA_ERUPTION(SKLevel, xPos, yPos);
		break;
	case SKID_NPC_PSYCHIC_WAVE:
		PSYCHIC_WAVE(SKLevel, xPos, yPos);
		break;
	case SKID_NPC_RAYOFGENESIS:
		RAYOFGENESIS(SKLevel, xPos, yPos);
		break;
	case SKID_WL_EARTHSTRAIN:
		EARTHSTRAIN(SKLevel);
		break;
	case SKID_NPC_CLOUD_KILL:
		CLOUD_KILL(SKLevel, xPos, yPos);
		break;
	case SKID_NPC_EVILLAND2:
		EVILLAND2(SKLevel, xPos, yPos);
		break;
	default:
		if (GetCharSkill()->OnGroundSkill(this, in_TargetAID, in_SKID, data) != -1)
			notify = false;
		break;
	}

	const int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
	if (notify == true)
		NotifyGroundSkillUsing((unsigned short)in_SKID, (short)SKLevel, (short)xPos, (short)yPos, timeGetTime());
}


// a monster's (or a mercenary's) support or status skill on a character
// INLINED
static __forceinline int GetAttackPlusPowerByProperty(int in_TargetProperty, int in_Property)
{
	if (g_zoneScript.m_attackPlusPowerInfo == NULL)
		return 0;
	return g_zoneScript.m_attackPlusPowerInfo->GetAttackPlusPowerByProperty(in_TargetProperty, in_Property);
}

// OFFSET: 0x005598D3
// FUNCTION: fn_07258
void CNPC::OperationSkillToCharacter(int SKID, int targetAID, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(targetAID);
	if (target == NULL)
		return;

	int immune;
	target->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
	if (immune != 0 && g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID) == 2)
		return;

	if (m_characterInfo._class != 1)
	{
		if (target->GetEffective(EFST_BASILICA, 0) != 0)
			return;
	}

	ReduceSPByUseSkill(data->data4);

	bool notify = false;
	switch (SKID)
	{
	case SKID_MER_INCAGI:
		if (m_characterInfo.hp < data->data2)
		{
			SkillUseAck(SKID_MER_INCAGI, 0, false, USESKILL_FAIL_HP_INSUFFICIENT);
			break;
		}
		UpdateParameterValue(VAR_HP, -data->data2);
		if (target->GetType() == PC_TYPE)
		{
			if (target->GetEffective(EFST_PROPERTYUNDEAD, 0) != 0)
			{
				if ((int)static_cast<CPC*>(target)->m_HPAmount == 1)
				{
					notify = true;
					break;
				}
				NotifySkillAction(this, this, target, 1, 1, 1, SKID_SM_BASH);
				notify = true;
				break;
			}
			target->SetEffective(EFST_INC_AGI, data->data1, data->data5, 0, 0, 0);
		}
		else if (target->GetType() == NPC_MERSOL_TYPE)
		{
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0xc, data->data1, data->data5, MSGpar::CVar());
		}
		else
		{
			if (target->GetEffective(EFST_PROPERTYUNDEAD, 0) != 0)
			{
				NotifySkillAction(this, this, target, 1, 1, 1, SKID_SM_BASH);
				notify = true;
				break;
			}
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_AGI_CHANGE, data->data5 + 2, data->data1, SKID_MER_INCAGI, MSGpar::CVar());
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0xc, data->data1, data->data5, MSGpar::CVar());
		}
		SetEffective(EFST_POSTDELAY, 1000, 1, 0, 0, 0);
		notify = true;
		break;
	default:
		if (GetCharSkill()->OperSkillToChar(this, target, SKID, data) == -1)
			notify = true;
		break;
	case SKID_MER_BLESSING:
		if (target->GetType() == NPC_MOB_TYPE && target->GetEffective(EFST_PROPERTYUNDEAD, 0) != 0)
		{
			NotifySkillAction(this, this, target, 1, 1, 1, SKID_SM_BASH);
			notify = true;
			break;
		}
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_BLESSING_FROM_ACOLYTE, data->data1, data->data2, 0, MSGpar::CVar());
		notify = true;
		break;
	case SKID_MER_KYRIE:
	{
		int immuneState = 0;
		target->GetParameterValue(VAR_ISMAGICIMMUNE, immuneState);
		if (immuneState == 0)
		{
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0x13, data->data3, data->data1, MSGpar::CVar());
			int maxHP;
			target->GetParameterValue(VAR_MAXHP, maxHP);
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0x31, data->data3, data->data2 * maxHP / 100, MSGpar::CVar());
		}
		SetEffective(EFST_POSTDELAY, 2000, 1, 0, 0, 0);
		NotifyUseSkill(SKID_MER_KYRIE, targetAID, targetAID, -1, true);
		break;
	}
	case SKID_SM_PROVOKE:
	case SKID_MER_PROVOKE:
	{
		int myType = GetType();
		if (myType == NPC_MOB_TYPE && target->GetType() != 0)
			return;
		if (target->IsRightProperty(PROPERTY_UNDEAD) != 0)
			return;
		PosInfo pos;
		target->GetParameterValue(VAR_CURXPOS, pos.x);
		target->GetParameterValue(VAR_CURYPOS, pos.y);
		if (m_mapRes->IsDirectPath(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, pos.x, pos.y, 0) == 0)
			return;
		int targetLevel = 1;
		target->GetParameterValue(VAR_CLEVEL, targetLevel);
		int rate = m_characterInfo.clevel + data->data5 * 3 - targetLevel + 70;
		if (rate <= GetServerRandom(0, 20000) % 100)
			return;
		if (myType != NPC_MOB_TYPE)
		{
			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = timeGetTime();
			command.sender = GetAccountID();
			command.par1 = 0;
			command.par5 = SKID;
			command.par2 = 1;
			target->InsertCommand(&command);
		}
		if (data->data5 == 10 && myType == NPC_MOB_TYPE)
			target->OnMsg(NULL, target, CM_SET_DEFPERCENT, SKID, data->data3, -100, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0, data->data3, data->data5, MSGpar::CVar());
		notify = true;
		break;
	}
	case SKID_MG_STONECURSE:
		SetHandicapState(BODY_STONECURSE, target, data->data1, 5000, 0, 1, 0);
		notify = true;
		break;
	case SKID_TF_DETOXIFY:
		if (target->GetType() != NPC_MOB_TYPE)
			return;
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_TIME_HEALTHSTATE, 0, 0, 1, MSGpar::CVar());
		notify = true;
		break;
	case SKID_AL_HEAL:
	{
		__int64 amount = 0;
		if (data->data5 == 10)
		{
			amount = 9999;
		}
		else
		{
			int intValue;
			GetParameterValue(VAR_INT, intValue);
			const __int64 healPower = (__int64)((m_characterInfo.clevel + intValue) / 5) * 3 * data->data5;
			amount = healPower + GetMagicAttPower();
		}
		target->ResetEffective(EFST_DARKCROW, 0);  // EFST_DARKCROW: healing ends it
		target->GetModifiedHealAmount(amount);
		target->ResetEffective(EFST_BITESCAR, 0);  // 0x559ab5: healing ends it, after it changed the amount
		if (target->GetEffective(EFST_AKAITSUKI, 0) != 0)
			AKAITSUKIOperation(target, amount, SKID_AL_HEAL, 1);
		else
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_HEAL_HP, amount, 0, 0, MSGpar::CVar());
		NotifyUseSkill(SKID_AL_HEAL, targetAID, m_characterInfo.accountID, (AEGIS_USESKILL_LEVEL)amount, true);
		break;
	}
	case SKID_NPC_CHEAL:
		AEGIS_NPCSKILL(this, CHEAL, data->data5);
		break;
	case SKID_NPC_SR_CURSEDCIRCLE:
		AEGIS_NPCSKILL(this, SR_CURSEDCIRCLE, data->data5);
		break;
	case SKID_NPC_MANDRAGORA:
		AEGIS_NPCSKILL(this, MANDRAGORA, data->data5);
		break;
	// each tells the clients itself
	case SKID_NPC_IGNITIONBREAK:
		IGNITIONBREAK(data->data5);
		break;
	case SKID_NPC_WIDEDISPEL:
		WIDEDISPEL(data->data5, target);
		break;
	case SKID_NPC_LEASH:
		LEASH(data->data5, target);
		break;
	case SKID_NPC_WIDELEASH:
		WIDELEASH(data->data5, target);
		break;
	case SKID_NPC_ALL_STAT_DOWN:
		ALL_STAT_DOWN(data->data5, target);
		break;
	case SKID_NPC_GRADUAL_GRAVITY:
		GRADUAL_GRAVITY(data->data5, target);
		break;
	case SKID_NPC_MOVE_COORDINATE:
		MOVE_COORDINATE(data->data5, target);
		break;
	case SKID_PR_STRECOVERY:
		if (target->GetType() != NPC_MOB_TYPE)
			return;
		if (static_cast<CNPC*>(target)->m_characterInfo.race == RACETYPE_UNDEAD
			&& static_cast<CNPC*>(target)->m_characterPInfo.bodyState == NPC_MOB_TYPE)
			return;
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		target->ResetEffective(EFST_NETHERWORLD, 0);
		notify = true;
		break;
	case SKID_MER_LEXDIVINA:
		if (target->IsTarget(this, 0) == 0)
			return;
		// fall through
	case SKID_PR_LEXDIVINA:
	{
		int healthState;
		target->GetParameterValue(VAR_HEALTHSTATE, healthState);
		if ((healthState & HEALTHSTATE_SILENCE) != 0)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_TIME_HEALTHSTATE, 0, 0, 4, MSGpar::CVar());
		else
			SetHandicapState(HEALTH_SILENCE, target, 1000, 1000, 0, 0, 0);
		notify = true;
		break;
	}
	case SKID_PR_LEXAETERNA:
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0x16, 9999, 1, MSGpar::CVar());
		notify = true;
		break;
	case SKID_HT_REMOVETRAP:
	case SKID_MA_REMOVETRAP:
	{
		if (target->GetType() != 3)
		{
			break;
		}
		CSkill* trap = static_cast<CSkill*>(target);
		if ((trap->m_property & 1) == 0)
		{
			break;
		}
		CCharacter* owner = CCharacterMgr::GetObj()->FastFindCharacter(trap->m_targetAID);
		if (owner != NULL)
		{
			owner->ResetEffective(EFST_ANKLESNARE, 0);
		}
		if (trap->m_trapState == TRAP_DESTROY)
		{
			break;
		}
		trap->SetExpireTime(0);
		notify = true;
		break;
	}
	case SKID_AS_ENCHANTPOISON:
		SetEffective(EFST_ENCHANTPOISON, data->data3, data->data1, 0, 0, 0);
		notify = true;
		break;
	case SKID_NPC_LICK:
		target->UpdateParameterValue(VAR_SP, -data->data1);
		SetHandicapState(BODY_STUN, target, data->data2, GetAttackMotionTime(), 0, 0, 0);
		notify = true;
		break;
	case SKID_AL_INCAGI:
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_AGI_CHANGE, data->data5 + 2, data->data1, SKID_AL_INCAGI, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0xc, data->data1, data->data3, MSGpar::CVar());
		notify = true;
		break;
	case SKID_MER_DECAGI:
		if (target->IsTarget(this, 0) == 0)
			return;
		// fall through
	case SKID_AL_DECAGI:
	{
		int intValue;
		GetParameterValue(VAR_INT, intValue);
		const int bonus = m_characterInfo.clevel / 5 + intValue / 5;
		const int rate = (int)data->data5 * 3 + 50 + bonus;
		const int mdef = (int)target->GetParameterValue64(VAR_MAGICITEMDEFPOWER);
		if (GetServerRandom(0, 20000) % 100 >= rate - mdef)
			return;
		if (data->data5 == 10 && GetType() == NPC_MOB_TYPE)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_AGI_CHANGE, -50, data->data2, SKID_AL_DECAGI, MSGpar::CVar());
		else
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_AGI_CHANGE, data->data1, data->data2, SKID_AL_DECAGI, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0xd, data->data2, data->data5, MSGpar::CVar());
		notify = true;
		break;
	}
	case SKID_NPC_HALLUCINATION:
		if (GetServerRandom(0, 20000) % 100 < data->data1)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0x22, data->data2, data->data3, MSGpar::CVar());
		notify = true;
		break;
	case SKID_ML_DEVOTION:
		notify = OpSKToChar_SKID_ML_DEVOTION(target, data);
		break;
	case SKID_RG_STRIPWEAPON:
		notify = RG_STRIPWEAPON(target, data, false);
		break;
	case SKID_RG_STRIPSHIELD:
		notify = RG_STRIPSHIELD(target, data, false);
		break;
	case SKID_RG_STRIPARMOR:
		notify = RG_STRIPARMOR(target, data, false);
		break;
	case SKID_RG_STRIPHELM:
		notify = RG_STRIPHELM(target, data, false);
		break;
	case SKID_AM_POTIONPITCHER:
	{
		CITPHeal* potion = (CITPHeal*)g_itpMgr.GetITP((ITEMID)data->data1);
		if (potion == NULL)
		{
			break;
		}
		int heal;
		if (potion->m_maxHp == 0)
		{
			heal = potion->m_minHp;
		}
		else
		{
			int range = max(potion->m_maxHp - potion->m_minHp, 1);
			heal = GetServerRandom(0, 20000) % range + potion->m_minHp;
		}
		__int64 amount = (data->data5 + 10) * heal * 10 / 100 * 15 / 10;
		int vit;
		target->GetParameterValue(VAR_VIT, vit);
		amount += vit * amount / 50;
		target->GetModifiedHealAmount(amount);
		target->UpdateParameterValue(VAR_HP, amount);
		NotifyUseSkill(SKID_AL_HEAL, target->GetAccountID(), 0, (AEGIS_USESKILL_LEVEL)amount, true);
		notify = true;
		break;
	}
	case SKID_SA_DISPELL:
		if (target->GetType() != 0)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		if (target->GetEffective(EFST_SOULLINK, 0) == 0x11 || CPC::GetCategorySecondJob(static_cast<CPC*>(target)->m_characterInfo.job) == JT_LINKER)
		{
			notify = true;
			break;
		}
		static_cast<CActor*>(target)->ResetAllEffective(1);
		CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_TIME_BODYSTATE, 0, 0, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_TIME_HEALTHSTATE, 0, 0, 0, MSGpar::CVar());
		notify = true;
		break;
	case SKID_NPC_STOP:
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, 0x5f, 15000, GetAccountID(), MSGpar::CVar());
		SetEffective(EFST_STOP, 15000, target->GetAccountID(), 0, 0, 0);
		notify = true;
		break;
	case SKID_ST_FULLSTRIP:
		ST_FULLSTRIP(target, data);
		notify = true;
		break;
	case SKID_MER_ESTIMATION:
	{
		if (target->GetType() != NPC_MOB_TYPE)
		{
			break;
		}
		int job = 0;
		target->GetParameterValue(VAR_JOB, job);
		if (job == JT_EMPELIUM)
			return;
		int level, size, hp, race, property;
		target->GetParameterValue(VAR_CLEVEL, level);
		target->GetParameterValue(VAR_SCALE, size);
		target->GetParameterValue(VAR_HP, hp);
		const int def = (int)target->GetParameterValue64(VAR_STATUSDEFPOWER);
		target->GetParameterValue(VAR_RACE, race);
		const int mdef = (int)target->GetParameterValue64(VAR_MAGICSTATUSDEFPOWER);
		target->GetParameterValue(VAR_PROPERTY, property);

		PACKET_ZC_MONSTER_INFO packet;
		packet.PacketType = HEADER_ZC_MONSTER_INFO;
		packet.level = (short)level;
		packet.job = (short)job;
		packet.hp = hp;
		packet.raceType = (short)race;
		packet.def = (short)def;
		packet.property = (short)property;
		packet.mdefPower = (short)mdef;
		packet.size = (short)size;
		if (GetAttackPlusPowerByProperty(property, 1) < 0)
			packet.propertyTable[0] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[0] = 0;
		else
			packet.propertyTable[0] = (unsigned char)GetAttackPlusPowerByProperty(property, 1);
		if (GetAttackPlusPowerByProperty(property, 2) < 0)
			packet.propertyTable[1] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[1] = 0;
		else
			packet.propertyTable[1] = (unsigned char)GetAttackPlusPowerByProperty(property, 2);
		if (GetAttackPlusPowerByProperty(property, 3) < 0)
			packet.propertyTable[2] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[2] = 0;
		else
			packet.propertyTable[2] = (unsigned char)GetAttackPlusPowerByProperty(property, 3);
		if (GetAttackPlusPowerByProperty(property, 4) < 0)
			packet.propertyTable[3] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[3] = 0;
		else
			packet.propertyTable[3] = (unsigned char)GetAttackPlusPowerByProperty(property, 4);
		if (GetAttackPlusPowerByProperty(property, 5) < 0)
			packet.propertyTable[4] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[4] = 0;
		else
			packet.propertyTable[4] = (unsigned char)GetAttackPlusPowerByProperty(property, 5);
		if (GetAttackPlusPowerByProperty(property, 6) < 0)
			packet.propertyTable[5] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[5] = 0;
		else
			packet.propertyTable[5] = (unsigned char)GetAttackPlusPowerByProperty(property, 6);
		if (GetAttackPlusPowerByProperty(property, 7) < 0)
			packet.propertyTable[6] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[6] = 0;
		else
			packet.propertyTable[6] = (unsigned char)GetAttackPlusPowerByProperty(property, 7);
		if (GetAttackPlusPowerByProperty(property, 8) < 0)
			packet.propertyTable[7] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[7] = 0;
		else
			packet.propertyTable[7] = (unsigned char)GetAttackPlusPowerByProperty(property, 8);
		if (GetAttackPlusPowerByProperty(property, 9) < 0)
			packet.propertyTable[8] = 0;
		else if (g_zoneScript.m_attackPlusPowerInfo == NULL)
			packet.propertyTable[8] = 0;
		else
			packet.propertyTable[8] = (unsigned char)GetAttackPlusPowerByProperty(property, 9);
		CCharacterMgr::GetObj()->SendMsg(NULL, GetParentAID(), CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		break;
	}
	}

	if (notify)
		NotifyUseSkill((unsigned short)SKID, targetAID, m_characterInfo.accountID, data->data5, true);
	const int motionTime = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motionTime;
}

#include "PCPacketHandlerPackets.h"
void SendPacket_ZC_NOTIFY_ACT(CCharacter*, unsigned long, unsigned long, unsigned long, int, int, int, short,
	unsigned char, int);
  // PCMsg.cpp

// a monster's skill on itself (the cut's cases; the rest through CCharSkill::OperSkillToChar)

// 2005 passes on the number it was called with, strikes only the players around, and does not ask for a monster's type
#define CASE_SKID(skid) skid
#define NEIGHBOR_ATTACK SplashAttack
#define AND_MOB && GetType() == NPC_MOB_TYPE
#define LAST0 , 0
#define COMMAND_WARP 0x35
#define MY_MAPNAME m_mapRes->GetName()
// OFFSET: 0x0055A85E
// FUNCTION: fn_07259
void CNPC::OperationSkillToSelf(int SKID, int b, int par)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)par;
	const int msgLevel = (int)data->data5;
	ReduceSPByUseSkill(data->data4);

	switch (SKID)
	{
	case SKID_SM_ENDURE:
		SetEffective(EFST_ENDURE, data->data1, 1, 0, 0, 0);
		SetEffective(EFST_ENDURE_MDEF, data->data1, 1, 0, 0, 0);
		UpdateParameterValue(VAR_DAMAGENOMOTIONTIME, data->data1 + timeGetTime());
		break;
	case SKID_MS_BERSERK:
		if (GetEffective(EFST_BERSERK, 0) > 0)
			return;
		UpdateParameterValue(VAR_SP, -m_characterInfo.sp);
		SetEffective(EFST_BERSERK, 9999, 200, 0, 0, 0);
		SetEffective(EFST_ENDURE, 9999, 1, 0, 0, 0);
		SetEffective(EFST_ENDURE_MDEF, 9999, 1, 0, 0, 0);
		break;
	case SKID_MG_SIGHT:
	case SKID_MER_SIGHT:
		m_characterTimeInfo.SightRange = data->data2;
		SetEffectStateTimeInfo(data->data1, 1);
		break;
	case SKID_BS_ADRENALINE:
		if (GetEffective(EFST_ADRENALINE, 0) != 0)
			return;
		SetEffective(EFST_ADRENALINE, data->data2, data->data1, 0, 0, 0);
		NotifyUseSkill((unsigned short)SKID, b, m_characterInfo.accountID, (int)data->data5, true);
		break;
	case SKID_TF_HIDING:
		if (GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
			return;
		ResetEffective(EFST_HALLUCINATIONWALK, 0);
		if (m_characterPInfo.effectState & EFFECTSTATE_BURROW)
		{
			ResetEffectState(EFFECTSTATE_BURROW);
		}
		else
		{
			SetEffectStateTimeInfo(data->data1, 2);
			SetEffective(EFST_HIDING, data->data1, 1, 0, 0, 0);
		}
		break;
	case SKID_AS_CLOAKING:
		if (GetEffective(EFST_KG_KAGEHUMI, 0) != 0)
			return;
		if (GetEffective(EFST_CLOAKINGEXCEED, 0) != 0)
			ResetEffective(EFST_CLOAKINGEXCEED, 0);
		ResetEffective(EFST_HALLUCINATIONWALK, 0);
		if ((m_characterPInfo.effectState & EFFECTSTATE_HIDING) == 0)
		{
			SetEffectStateTimeInfo(10000, 4);
			SetEffective(EFST_CLOAKING, 10000, 1, 0, 0, 0);
		}
		else
		{
			ResetEffectState(EFFECTSTATE_HIDING);
		}
		break;
	case SKID_AL_TELEPORT:
		if (GetEffective(EFST_ANKLESNARE, 0) != 0)
			return;
		if (
			m_characterInfo._class != 1 &&
			CCharacterMgr::GetObj()->GetSkill(SKID_SA_LANDPROTECTOR, m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, m_mapRes) != NULL)
			return;
		OnTeleportCharacter(0, 0, 0);
		break;
	case SKID_TF_BACKSLIDING:
	{
		if (m_characterTimeInfo.DamageNoMotionTime == 0)
			m_characterTimeInfo.DamageNoMotionTime = timeGetTime() + 200;
#define dx GetDirectionX(m_pathInfo.m_moveInfo.dir)
#define dy GetDirectionY(m_pathInfo.m_moveInfo.dir)
		int i;
		for (i = 1; i <= 5; i++)
		{
			if (m_mapRes->IsMovableCell(m_pathInfo.m_moveInfo.xPos - dx * i, m_pathInfo.m_moveInfo.yPos - dy * i) == 0)
				break;
		}
		i--;
		OnMoveStop(m_pathInfo.m_moveInfo.xPos - dx * i, m_pathInfo.m_moveInfo.yPos - dy * i, 1, false);
#undef dx
#undef dy
		const int motion = GetAttackMotionTime() > 900 ? 900 : GetAttackMotionTime();
		m_npcSkill.m_fsmReleaseTime = timeGetTime() + motion;
		return;
	}
	case SKID_KN_TWOHANDQUICKEN:
	case SKID_MER_QUICKEN:
		if (data->data5 == 10 AND_MOB)
			SetEffective(EFST_TWOHANDQUICKEN, data->data2, 70, 0, 0, 0);
		else
			SetEffective(EFST_TWOHANDQUICKEN, data->data2, data->data1, 0, 0, 0);
		break;
	case SKID_BS_MAXIMIZE:
		if (GetEffective(EFST_MAXIMIZE, 0) != 0)
			return;
		SetEffective(EFST_MAXIMIZE, 10000, (int)data->data5, 0, 0, 0);
		break;
	case SKID_KN_AUTOCOUNTER:
		SetEffective(EFST_AUTOCOUNTER, data->data1, 1, 0, 0, 0);
		break;
	case SKID_NPC_ATTRICHANGE:
	case SKID_NPC_CHANGEWATER:
	case SKID_NPC_CHANGEGROUND:
	case SKID_NPC_CHANGEFIRE:
	case SKID_NPC_CHANGEWIND:
	case SKID_NPC_CHANGEPOISON:
	case SKID_NPC_CHANGEHOLY:
	case SKID_NPC_CHANGEDARKNESS:
	case SKID_NPC_CHANGETELEKINESIS:
	case SKID_NPC_CHANGEUNDEAD2:
		UpdateParameterValue(VAR_CURRENTSTATE, data->data2 + data->data1);
		break;
	case SKID_NPC_SELFDESTRUCTION:
	{
		NotifyUseSkill((unsigned short)SKID, b, m_characterInfo.accountID, (int)data->data5, true);
		unsigned long owner = m_characterInfo.accountID;
		if (GetMyCreatorPCAID() != 0 && m_mapRes != NULL && IsItPossible(0) == 0)
			owner = GetMyCreatorPCAID();
		MSG_TYPE1_TWODWORD skillInfo;
		skillInfo.data1 = SKID_NPC_SELFDESTRUCTION;
		skillInfo.data2 = data->data5;
		if (msgLevel == 2)
		{
			PosInfo pos;
			pos.x = m_pathInfo.m_moveInfo.xPos;
			pos.y = m_pathInfo.m_moveInfo.yPos;
			SplashAttack2(data->data1, pos, 1, 9, 1, &skillInfo, 1, 100, NULL);
		}
		else
		{
			SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, 5, 5, owner,
				&MSG_TYPE2_THREEDWORD(SKID_NPC_SELFDESTRUCTION, (int)data->data5, 0), data->data1, 1);
		}
		if (GetEnemyAID() != 0)
			OnDead(GetEnemyAID());
		else
		{
			m_npcUpdater.GiveExpToPC();
			m_npcStateUpdater.DropItem(0);
			OnDead(0);
		}
		return;
	}
	case SKID_NPC_SUICIDE:
		NotifyUseSkill((unsigned short)SKID, m_characterInfo.accountID, m_characterInfo.accountID, (int)data->data5, true);
		OnDead(0);
		return;
	case SKID_NPC_METAMORPHOSIS:
		Metamorphosis(g_zoneScript.GetMetamorphosis(m_characterInfo.job));
		NotifyUseSkill((unsigned short)SKID, b, m_characterInfo.accountID, (int)data->data5, true);
		goto fsmDelay;
	case SKID_NPC_SMOKING:
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_TIME_BODYSTATE, 0, 0, 0 , MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, this, CM_TIME_HEALTHSTATE, 0, 0, 0 , MSGpar::CVar());
		SetEffective(EFST_NOACTION, 10000, 3, 0, 0, 0);
		break;
	case SKID_NPC_PROVOCATION:
		SetEffective(EFST_NOACTION, 3000, 2, 0, 0, 0);
		break;
	case SKID_NPC_SUMMONSLAVE:
		SummonMonster(&static_cast<const CZoneScript&>(g_zoneScript).GetSummonSlaveList(m_characterInfo.job), SKID_NPC_SUMMONSLAVE, 1, 1);
		goto fsmDelay;
	case SKID_WZ_SIGHTRASHER:
	{
		SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, 5, 2,
			m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(SKID_WZ_SIGHTRASHER, (int)data->data5, 0), data->data1, 1);
		break;
	}
	case SKID_SM_MAGNUM:
	case SKID_MS_MAGNUM:
	{
		if (data->data5 == 10 && GetType() == NPC_MOB_TYPE)
		{
			SplashAttack(600, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, 4, 1,
				m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(SKID, (int)data->data5, 0), 600, (int)data->data5);
		}
		else
		{
			SplashAttack(data->data1, (short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 1, 2, 1,
				m_characterInfo.accountID, &MSG_TYPE2_THREEDWORD(SKID, (int)data->data5, 0), data->data2, 1);
		}
		break;
	}
	case SKID_NPC_EMOTION:
	{
		ResetEffective(EFST_EMOTION, 1);
		goto fsmDelay;
	}
	case SKID_NPC_SUMMONMONSTER:
		SummonMonster(&static_cast<const CZoneScript&>(g_zoneScript).GetSummonSlaveList(m_characterInfo.job), SKID_NPC_SUMMONSLAVE, 0, 0);
		goto fsmDelay;
	case SKID_WZ_FROSTNOVA:
	{
		unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int gx = -3; gx <= 3; gx++)
		{
			for (int gy = -3; gy <= 3; gy++)
			{
				if (gx != 0 || gy != 0)
					CCharacterMgr::GetObj()->CreateSkill2(group, m_pathInfo.m_moveInfo.xPos + gx,
						m_pathInfo.m_moveInfo.yPos + gy, m_mapRes, JT_DUMMYSKILL, m_characterInfo.accountID,
						timeGetTime() + 200, (short)data->data5, SKID_WZ_FROSTNOVA, 1, 0, 0, -1);
			}
		}
		break;
	}
	case SKID_NPC_TRANSFORMATION:
		SetEffective(EFST_ILLUSION, 180000, 1, 0, 0, 0);
		break;
	case SKID_NPC_KEEPING:
		SetEffective(EFST_NOACTION, 30000, 4, 0, 0, 0);
		m_characterTimeInfo.DamageNoMotionTime = timeGetTime() + 30000;
		break;
	case SKID_NPC_BARRIER:
		SetEffective(EFST_NOACTION, 15000, 5, 0, 0, 0);
		m_characterTimeInfo.DamageNoMotionTime = timeGetTime() + 15000;
		break;
	case SKID_NPC_DEFENDER:
		SetEffective(EFST_NPC_DEFENDER, 15000, 1, 0, 0, 0);
		break;
	case SKID_NPC_REBIRTH:
		if (m_npcSkill.m_isRebirth != 0)
			return;
		if (timeGetTime() - m_npcStateUpdater.m_npcStateInfo.deadTime >= 1500)
			return;
		if (m_npcUpdater.InitPosition(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, 0) == 0)
			return;
		m_npcUpdater.SetValidate(1);
		m_npcStateUpdater.m_npcStateInfo.deadTime = 0;
		SetCurrentFSMState(0);
		m_npcSkill.m_npcJob = m_characterInfo.job;
		m_npcSkill.m_isRebirth = 1;
		m_characterInfo.hp = data->data1 * m_characterInfo.hp / 100;
		m_characterInfo.exp = m_characterInfo.exp * data->data1 / 100;
		m_characterInfo.jexp = m_characterInfo.jexp * data->data1 / 100;
		break;
	case SKID_CR_AUTOGUARD:
	case SKID_ML_AUTOGUARD:
		if (GetEffective(EFST_AUTOGUARD, 0) != 0)
			ResetEffective(EFST_AUTOGUARD, 0);
		else
			SetEffective(EFST_AUTOGUARD, 300000, data->data1, 0, 0, 0);
		break;
	case SKID_CR_REFLECTSHIELD:
	case SKID_MS_REFLECTSHIELD:
		SetEffective(EFST_REFLECTSHIELD, 300000, data->data1, 0, 0, 0);
		break;
	case SKID_SA_REVERSEORCISH:
		if (GetEnemyAID() != 0)
		{
			CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(GetEnemyAID(), 0);
			if (enemy != NULL)
			{
				if (IsMyArea(enemy, 14) == 0)
					return;
				int ex;
				int ey;
				enemy->GetParameterValue(VAR_CURXPOS, ex);
				enemy->GetParameterValue(VAR_CURYPOS, ey);
				if (m_mapRes->IsDirectPath(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, ex, ey, 0) == 0)
					return;
				if (enemy->IsAvoidable(m_characterInfo.race, m_characterInfo._class, 0) != 0)
					return;
				CCharacterMgr::GetObj()->SendMsg(this, enemy, CM_SETEFFECTIVE, EFST_MASK, 180000, 1 , MSGpar::CVar());
			}
		}
		break;
	case SKID_NPC_RANDOMMOVE:
	{
		CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(GetEnemyAID(), 4);
		if (enemy != NULL)
		{
			PosInfo myPos;
			PosInfo enemyPos;
			PosInfo pushed;
			myPos.x = m_pathInfo.m_moveInfo.xPos;
			myPos.y = m_pathInfo.m_moveInfo.yPos;
			enemy->GetParameterValue(VAR_CURXPOS, enemyPos.x);
			enemy->GetParameterValue(VAR_CURYPOS, enemyPos.y);
			GetPushedPosition(enemyPos, myPos, 8, pushed);
			PACKET_CZ_REQUEST_MOVE move;
			move.dest[0] = (unsigned char)(pushed.x >> 2);
			move.dest[1] = (unsigned char)(((pushed.y >> 4) & 0x3f) | (pushed.x << 6));
			move.dest[2] = (unsigned char)(pushed.y << 4);
			if (OnMove(&move))
				SetCurrentFSMState(0);
		}
		m_npcSkill.m_trickSkillDelayTime = timeGetTime() + 3000;
		PACKET_ZC_USESKILL_ACK ack;
		ack.PacketType = HEADER_ZC_USESKILL_ACK;
		ack.SKID = SKID_NPC_RANDOMMOVE;
		ack.property = PROPERTY_FIRE;
		ack.delayTime = 3500;
		ack.targetID = GetAccountID();
		ack.AID = GetAccountID();
		MultiCast((char*)&ack, sizeof(ack));
		return;
	}
	case SKID_NPC_SPEEDUP:
	{
		if (timeGetTime() > m_npcSkill.m_trickSkillDelayTime - 700)
		{
			m_npcSkill.m_trickSkillDelayTime = 0;
			m_npcUpdater.StopMove((short)m_pathInfo.m_moveInfo.xPos, (short)m_pathInfo.m_moveInfo.yPos, 0, false);
			return;
		}
		UpdateParameterValue(VAR_SPEED, -250);
		int dy = m_pathInfo.m_moveInfo.dyPos;
		int dx = m_pathInfo.m_moveInfo.dxPos;
		PACKET_CZ_REQUEST_MOVE move;
		move.dest[0] = (unsigned char)(dx >> 2);
		move.dest[1] = (unsigned char)(((dy >> 4) & 0x3f) | (dx << 6));
		move.dest[2] = (unsigned char)(dy << 4);
		OnMove(&move);
		return;
	}
	case SKID_NPC_REVENGE:
	{
		CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(GetEnemyAID(), 1);
		if (enemy == NULL)
			return;
		else
		{
			int tx = 0;
			int ty = 0;
			enemy->GetParameterValue(VAR_CURXPOS, tx);
			enemy->GetParameterValue(VAR_CURYPOS, ty);
			int isRangeAttack = m_characterInfo.attackRange >= 4;
			int damage = GetAttackFinalDamage(enemy, 100, 100, SKID_NPC_REVENGE, 0, isRangeAttack);
			if (enemy->GetType() != PC_TYPE && static_cast<CNPC*>(enemy)->IsMustDamageOne(isRangeAttack, 1))
				damage = 1;
			int attackedMT = 0;
			int motion = GetAttackMotionTime();
			if (CCharacterMgr::GetObj()->GetSkillByJob(0x85, tx, ty, m_mapRes) != NULL)
				damage = 0;
			unsigned char type;
			if (enemy->IsDamageMotionPossible() == 0)
				type = 4;
			else
			{
				enemy->GetParameterValue(VAR_ATTACKEDMT, attackedMT);
				type = 0;
			}
			SendPacket_ZC_NOTIFY_ACT(this, GetAccountID(), GetEnemyAID(), timeGetTime(), motion,
				attackedMT, damage, 1, type, 0);
			if (damage > 0)
			{
				COMMAND_QUEUE command;
				command.commandID = ATTACKED_IN;
				command.executionTime = timeGetTime() + motion;
				command.sender = GetMyCreatorPCAID();
				command.par1 = damage;
				command.par5 = SKID_NPC_REVENGE;
				enemy->InsertCommand(&command);
			}
			return;
		}
	}
	case SKID_NPC_CALLSLAVE:
	{
		for (std::list<MYMOBDATA>::iterator it = m_myMobList.begin(); it != m_myMobList.end(); ++it)
		{
			CCharacter* mob = CCharacterMgr::GetObj()->FindCharacter(it->AID, 1);
			if (mob != NULL)
			{
				PACKET_ZC_NOTIFY_VANISH vanish;
				vanish.PacketType = HEADER_ZC_NOTIFY_VANISH;
				vanish.GID = mob->GetAccountID();
				vanish.type = 3;
				mob->MultiCast((char*)&vanish, sizeof(vanish) , 25);
				static_cast<CNPC*>(mob)->m_npcUpdater.RemoveSectionMgr();
				int px = m_pathInfo.m_moveInfo.xPos;
				int py = m_pathInfo.m_moveInfo.yPos;
				m_mapRes->GetRandomPosByRange(px, py, 3, 3, GetAccountID());
				if (static_cast<CNPC*>(mob)->m_npcUpdater.InitPosition(px, py, 0) == 0)
					CCharacterMgr::GetObj()->SendMsg(NULL, mob, CM_DISAPPEAR, 0, 0, 0 , MSGpar::CVar());
				mob->m_neighborCache.Reset();
			}
		}
		break;
	}
	case SKID_NPC_RUN:
	{
		CCharacter* enemy = CCharacterMgr::GetObj()->FindCharacter(GetEnemyAID(), 0);
		if (enemy == NULL)
			return;
		PosInfo enemyPos;
		enemy->GetParameterValue(VAR_CURXPOS, enemyPos.x);
		enemy->GetParameterValue(VAR_CURYPOS, enemyPos.y);
		int dx = enemyPos.x - m_pathInfo.m_moveInfo.xPos;
		int dy = enemyPos.y - m_pathInfo.m_moveInfo.yPos;
		int dir;
		if (dx == 0)
			dir = (dy < 0) ? 4 : 0;
		else if (dx > 0)
		{
			if (dy < 0)
				dir = 5;
			else
				dir = (dy == 0) ? 6 : 7;
		}
		else
		{
			if (dy < 0)
				dir = 3;
			else
				dir = (dy == 0) ? 2 : 1;
		}
		PosInfo pushed;
		GetPushedPosition2(m_pathInfo.m_moveInfo.xPos, m_pathInfo.m_moveInfo.yPos, dir, 7, pushed);
		PACKET_CZ_REQUEST_MOVE move;
		move.dest[0] = (unsigned char)(pushed.x >> 2);
		move.dest[1] = (unsigned char)(((pushed.y >> 4) & 0x3f) | (pushed.x << 6));
		move.dest[2] = (unsigned char)(pushed.y << 4);
		if (OnMove(&move) == 0)
			break;
		int moving = m_pathInfo.GetTotalExpectedMovingTime();
		m_npcSkill.m_fsmReleaseTime = timeGetTime() + moving;
		return;
	}
	case SKID_NPC_WEAPONBRAKER:
		SetEffective(EFST_WEAPONBRAKER, 30000, data->data1, 0, 0, 0);
		break;
	case SKID_NPC_POWERUP:
		SetATKPercentInfo(SKID, (int)data->data5 * 5000, 200);
		SetEffective(EFST_POWERUP, (int)data->data5 * 5000, 1, 0, 0, 0);
		break;
	case SKID_NPC_AGIUP:
		SetEffective(EFST_AGIUP, (int)data->data5 * 10000, 1, 0, 0, 0);
		break;
	case SKID_NPC_INVISIBLE:
		SetEffective(EFST_INVISIBLE, 30000, 1, 0, 0, 0);
		SetEffectStateTimeInfo(30000, 4);
		break;
	case SKID_NPC_SIEGEMODE:
		SetEffective(EFST_SIEGEMODE, 30000, 1, 0, 0, 0);
		break;
	case SKID_NPC_EMOTION_ON:
		ResetEffective(EFST_EMOTION, 1);
		SetEffective(EFST_EMOTION, 2000, (int)data->data5, 0, 0, 0);
		goto fsmDelay;
	case SKID_NPC_TALK:
		return;
	case SKID_NPC_HELLBURNING:
		HELLBURNING((int)data->data3);
		break;
	case SKID_NPC_MAXPAIN_ATK:
		MAXPAIN_ATK((int)data->data1);
		break;
	case SKID_NPC_WIDESIREN:
		NPC_WIDESIREN(msgLevel);
		break;
	case SKID_NPC_WIDE_DEEP_SLEEP:
		NPC_WIDE_DEEP_SLEEP(msgLevel);
		break;
	case SKID_NPC_WIDECOLD:
		NPC_WIDE_COLD(msgLevel);
		break;
	case SKID_NPC_WIDEFROSTMISTY:
		NPC_WIDEFROSTMISTY(msgLevel);
		break;
	case SKID_NPC_WIDEBODYBURNNING:
		NPC_WIDEBODYBURNNING(msgLevel);
		break;
	case SKID_NPC_WIDEHEALTHFEAR:
		NPC_WIDEHEALTHFEAR(msgLevel);
		break;
	case SKID_NPC_MILLENNIUMSHIELD:
		MILLENNIUMSHIELD();
		break;
	case SKID_NPC_PULSESTRIKE2:
		PULSESTRIKE2();
		break;
	case SKID_NPC_MAXPAIN:
		MAXPAIN(msgLevel);
		break;
	case SKID_NPC_JACKFROST:
		JACKFROST(msgLevel);
		break;
	case SKID_NPC_WIDESUCK:
		WIDESUCK(msgLevel);
		break;
	case SKID_NPC_WIDEWEB:
		WIDEWEB(msgLevel);
		break;
	case SKID_NPC_FIRESTORM:
		FIRESTORM(msgLevel);
		break;
	case SKID_NPC_REVERBERATION:
		REVERBERATION(msgLevel);
		break;
	case SKID_NPC_HALLUCINATIONWALK:
		HALLUCINATIONWALK(msgLevel);
		break;
	case SKID_NPC_ELECTRICWALK:
	case SKID_NPC_FIREWALK:
		PropertyWalk(SKID, msgLevel);
		break;
	case SKID_NPC_DAMAGE_HEAL:
		DAMAGE_HEAL(msgLevel);
		break;
	case SKID_NPC_IMMUNE_PROPERTY:
		IMMUNE_PROPERTY(msgLevel);
		break;
	case SKID_NPC_WIDEBLEEDING2:
		WIDEBLEEDING2((int)data->data5);
		break;
	case SKID_NPC_WIDESILENCE2:
		WIDESILENCE2((int)data->data5);
		break;
	case SKID_NPC_WIDESTUN2:
		WIDESTUN2((int)data->data5);
		break;
	case SKID_NPC_WIDESTONE2:
		WIDESTONE2((int)data->data5);
		break;
	case SKID_NPC_WIDESLEEP2:
		WIDESLEEP2((int)data->data5);
		break;
	case SKID_NPC_WIDECURSE2:
		WIDECURSE2((int)data->data5);
		break;
	case SKID_NPC_WIDECONFUSE2:
		WIDECONFUSE2((int)data->data5);
		break;
	case SKID_NPC_WIDEFREEZE2:
		WIDEFREEZE2((int)data->data5);
		break;
	case SKID_NPC_HELLJUDGEMENT2:
		HELLJUDGEMENT2((int)data->data5);
		break;
	case SKID_NPC_ASSASSINCROSS:
		NPC_ASSASSINCROSS((int)data->data5, (int)data->data1);
		break;
	case SKID_NPC_DISSONANCE:
		NPC_DISSONANCE((int)data->data5);
		break;
	case SKID_NPC_UGLYDANCE:
		NPC_UGLYDANCE((int)data->data5);
		break;
	case SKID_MS_PARRYING:
		SetEffective(EFST_PARRYING, data->data2, data->data1, 0, 0, 0);
		break;
	case SKID_ML_DEFENDER:
		OpSKToSelf_SKID_ML_DEFENDER(msgLevel);
		break;
	case SKID_MER_MAGNIFICAT:
		OpSKToSelf_SKID_MER_MAGNIFICAT(msgLevel, data->data3, data->data2, data->data1);
		break;
	case SKID_MER_AUTOBERSERK:
		OpSKToSelf_SKID_MER_AUTOBERSERK();
		break;
	default:
		GetCharSkill()->OperSkillToChar(this, this, SKID, data);
		break;
	}

	{
		int motion = GetAttackMotionTime();
		m_npcSkill.m_fsmReleaseTime = timeGetTime() + motion;
		NotifyUseSkill((unsigned short)SKID, b, m_characterInfo.accountID, (int)data->data5, true);
	}
	return;
fsmDelay:
	int motion = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motion;
}

// a monster's attack skill on one character (the cut's cases; the rest through
// CCharSkill::AttSkillToChar)
// OFFSET: 0x0055D92A
// FUNCTION: fn_07279
void CNPC::UseSkillToCharacter(int SKID, int targetAID, int c)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)c;
	CCharacter* target = CCharacterMgr::GetObj()->FastFindCharacter(targetAID);
	if (target == NULL)
		return;

	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)SKID;
	msg.targetAID = targetAID;
	msg.actionType = ACTION_SKILL;
	msg.m_HitCount = (short)data->data3;
	msg.m_SKLevel = (short)data->data5;
	msg.skLevel = (short)data->data5;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
	PosInfo pos;
	target->GetParameterValue(VAR_CURXPOS, pos.x);
	target->GetParameterValue(VAR_CURYPOS, pos.y);
	ReduceSPByUseSkill(data->data4);

	switch (SKID)
	{
	case SKID_KN_PIERCE:
		msg.m_HitCount = (short)(target->GetScale() + 1);
		SkillAttack(&msg, data->data1, data->data2, false);
		break;
	case SKID_MG_LIGHTNINGBOLT:
	{
		const int percent = GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 125 : 100;
		SkillAttack(&msg, percent, 100, false);
		break;
	}
	case SKID_MG_FROSTDIVER:
	{
		int power = (msg.m_SKLevel + 10) * 10;
		int damage = data->data1;
		if (msg.m_SKLevel == 10)
		{
			power = 500;
			damage = 1000;
		}
		if (SkillAttack(&msg, power, 100, false))
			SetHandicapState(BODY_FREEZING, target, damage, GetAttackMotionTime() + 100, data->data2, 1 LAST0);
		break;
	}
	case SKID_MC_MAMMONITE:
		if (msg.m_SKLevel == 10)
			SkillAttack(&msg, 1200, 100, false);
		else
			SkillAttack(&msg, data->data1, 100, false);
		break;
	case SKID_AC_SHOWER:
	{
		MSG_TYPE2_THREEDWORD skillInfo(0, 0, 0);
		skillInfo.data1 = CASE_SKID(SKID_AC_SHOWER);
		skillInfo.data2 = msg.skLevel;
		NEIGHBOR_ATTACK(data->data1, (short)pos.x, (short)pos.y, 1, 2, 2, m_characterInfo.accountID, &skillInfo,
			data->data1, 1);
		break;
	}
	case SKID_MG_SOULSTRIKE:
		SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_TF_POISON:
	{
		SetHandicapState(HEALTH_POISON, target, data->data1, GetAttackMotionTime() + 10, 0, 0 LAST0);
		const int damage = GetAttackFinalDamage(target, 100, 100, SKID_TF_POISON, 5, 0);
		msg.par1 = damage + data->data2;
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, false);
		break;
	}
	case SKID_WZ_JUPITEL:
	{
		if (data->data5 == 10)
			msg.m_HitCount = 30;
		const int percent = GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 125 : 100;
		if (SkillAttack(&msg, percent, 100, false))
		{
			PosInfo pushed;
			PosInfo from;
			from.x = m_pathInfo.m_moveInfo.xPos;
			from.y = m_pathInfo.m_moveInfo.yPos;
			if (data->data5 == 10)
				GetPushedPosition(from, pos, 14, pushed);
			else
				GetPushedPosition(from, pos, (int)data->data2, pushed);
			msg.m_Cell1 = (short)pushed.x;
			msg.m_Cell2 = (short)pushed.y;
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1 , MSGpar::CVar());
		}
		break;
	}
	case SKID_WZ_WATERBALL:
	{
		int range = 0;
		int n = 0;
		if (msg.m_SKLevel == 10)
			range = 4;
		else if (msg.m_SKLevel >= 4)
			range = 2;
		else if (msg.m_SKLevel >= 2)
			range = 1;
		unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int y = -range; y <= range; y++)
		{
			for (int x = -range; x <= range; x++)
				CCharacterMgr::GetObj()->CreateSkill2(group, x + msg.m_Cell1, y + msg.m_Cell2, m_mapRes, JT_DUMMYSKILL,
					m_characterInfo.accountID, timeGetTime() + 10000, msg.m_SKLevel, SKID_WZ_WATERBALL, targetAID, ++n,
					0, -1);
		}
		break;
	}
	case SKID_AS_SONICBLOW:
		msg.m_Flag = 1;
		if (SkillAttack(&msg, data->data1, 100, false))
			SetHandicapState(BODY_STUN, target, data->data2, 1000, 0, 0 LAST0);
		break;
	case SKID_AC_CHARGEARROW:
		if (SkillAttack(&msg, data->data1, 100, false))
		{
			PosInfo from;
			PosInfo pushed;
			from.x = m_pathInfo.m_moveInfo.xPos;
			from.y = m_pathInfo.m_moveInfo.yPos;
			GetPushedPosition(from, pos, data->data2, pushed);
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1 , MSGpar::CVar());
		}
		break;
	case SKID_CR_SHIELDCHARGE:
		if (SkillAttack(&msg, data->data1, 100, false))
		{
			SetHandicapState(BODY_STUN, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
			PosInfo from;
			PosInfo pushed;
			from.x = msg.m_Cell1;
			from.y = msg.m_Cell2;
			GetPushedPosition(from, pos, data->data5 + 4, pushed);
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1 , MSGpar::CVar());
		}
		break;
	case SKID_TF_THROWSTONE:
		msg.msgtype = 1;
		msg.par1 = 30;
		if (SkillAttack(&msg, 100, 100, false))
			SetHandicapState(BODY_STUN, target, 50, GetAttackMotionTime(), 0, 0 LAST0);
		break;
	case SKID_TF_SPRINKLESAND:
		if (SkillAttack(&msg, data->data1, data->data2, false))
			SetHandicapState(HEALTH_BLIND, target, 150, GetAttackMotionTime(), 0, 0 LAST0);
		break;
	case SKID_NPC_MENTALBREAKER:
		if (SkillAttack(&msg, 100, data->data2, false) && data->data2 > GetServerRandom(0, 20000) % 100)
		{
			int sp = 0;
			target->GetParameterValue(VAR_MAXSP, sp);
			sp = data->data1 * sp / 100;
			target->UpdateParameterValue(VAR_SP, -sp);
		}
		break;
	case SKID_NPC_DARKBREATH:
		if (GetServerRandom(0, 20000) % 100 < data->data2)
		{
			int hp;
			target->GetParameterValue(VAR_HP, hp);
			msg.par1 = data->data1 * hp / 100;
			msg.msgtype = 1;
			SkillAttack(&msg, 100, 100, false);
		}
		else
			NotifyMissSkill((unsigned short)SKID, targetAID, GetAccountID(), 0);
		break;
	case SKID_NPC_CRITICALSLASH:
		msg.msgtype = 1;
		msg.par1 = (m_characterInfo.atk2 + m_characterInfo.atk1) * m_characterInfo.ATKPercent / 100;
		msg.par1 = (__int64)CActorFormula_CommonSupport(this).GetFinalDamageATKPercent_AfterApplyTargetMDEF(target, SKID_NPC_CRITICALSLASH) * msg.par1 / 100;  // 0x55e168: whole numbers
		SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_NPC_CHANGEUNDEAD:
		if (SkillAttack(&msg, data->data1, data->data2, false) && GetServerRandom(0, 20000) % 100 < data->data4)
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETEFFECTIVE, EFST_PROPERTYUNDEAD, 60000, 1,
				MSGpar::CVar());
		break;
	case SKID_NPC_GUIDEDATTACK:
		SetEffective(EFST_CONCENTRATION, 15000, data->data5 * 20, 0, 0, 0);
		SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_NPC_DARKBLESSING:
	{
		int rate = GetAttackSuccessPercent(target, g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID), 0, 0);
		if (GetServerRandom(0, 20000) % 100 < rate)
		{
			int hp;
			target->GetParameterValue(VAR_HP, hp);
			target->UpdateParameterValue(VAR_HP, 1 - hp);
			NotifyMissSkill((unsigned short)SKID, targetAID, GetAccountID(), -30000);
		}
		else
			NotifyMissSkill((unsigned short)SKID, targetAID, GetAccountID(), 0);
		break;
	}
	case SKID_NPC_POISON:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(HEALTH_POISON, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_DANCINGBLADE_ATK:
		AEGIS_NPCSKILL(this, DANCINGBLADE_ATK, target, msg, (const int*)data->data4);
		break;
	case SKID_NPC_BLINDATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(HEALTH_BLIND, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_SILENCEATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(HEALTH_SILENCE, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_STUNATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(BODY_STUN, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_PETRIFYATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(BODY_STONECURSE, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_CURSEATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(HEALTH_CURSE, target, data->data2, GetAttackMotionTime() + 100,
				30000 - msg.m_SKLevel * 200, 0, 0);
		break;
	case SKID_NPC_SLEEPATTACK:
		if (SkillAttack(&msg, 100, data->data1, false))
			SetHandicapState(BODY_SLEEP, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_NPC_ICEBREATH2:
		ICEBREATH2(data->data5, target, &msg);
		break;
	case SKID_NPC_PIERCINGATT:
	{
		short chance = (short)(GetAttackSuccessPercent(target, g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID),
			0, 0) * data->data2 / 100);
		if (GetServerRandom(0, 20000) % 100 < chance)
		{
			const int def = (int)target->GetParameterValue64(VAR_STATUSDEFPOWER);
			int damage = GetAttackPoint(target, SKID_NPC_PIERCINGATT, 0, true) - def;
			if (damage < 0)
				damage = 1;
			msg.msgtype = 1;
			msg.par1 = damage;
			SkillAttack(&msg, 100, 100, false);
		}
		else
			NotifyMissSkill((unsigned short)SKID, targetAID, GetAccountID(), 0);
		break;
	}
	case SKID_NPC_MAGICALATTACK:
		if (SkillAttack(&msg, 100, 100, false))
			SetEffective(EFST_MAGICATTACK, 15000, 1, 0, 0, 0);
		break;
	case SKID_NPC_COMBOATTACK:
		msg.m_Flag = 1;
		SkillAttack(&msg, data->data1, data->data2, false);
		break;
	case SKID_NPC_ENERGYDRAIN:
		SkillAttack(&msg, 200, 100, false);
		break;
	case SKID_RG_INTIMIDATE:
		if (SkillAttack(&msg, data->data1, 100, false))
		{
			int level;
			target->GetParameterValue(VAR_CLEVEL, level);
			if (m_characterInfo.clevel - level + 90 > GetServerRandom(0, 20000) % 100)
			{
				int x = m_pathInfo.m_moveInfo.xPos;
				int y = m_pathInfo.m_moveInfo.yPos;
				if (m_mapRes->GetRandomPosExceptWarp(x, y))
				{
					int executionTime = GetAttackMotionTime() + timeGetTime() + 500;
					COMMAND_QUEUE command;
					command.commandID = COMMAND_WARP;
					command.executionTime = executionTime;
					command.sender = m_characterInfo.accountID;
					command.par1 = (unsigned long)MY_MAPNAME;
					command.par2 = x;
					command.par3 = y;
					command.par4 = 0;
					InsertCommand(&command);
					m_mapRes->GetRandomPosByRange(x, y, 2, 2, 0);
					command.par2 = x;
					command.par3 = y;
					target->InsertCommand(&command);
				}
			}
		}
		break;
	case SKID_MG_FIREBALL:
	{
		int damage = data->data1;
		int range;
		if (msg.m_SKLevel == 10)
		{
			damage = 1000;
			range = 3;
		}
		else
			range = 2;
		SkillAttack(&msg, damage, 100, false);
		NEIGHBOR_ATTACK(damage, (short)pos.x, (short)pos.y, 0, range, 1, targetAID, &MSG_TYPE2_THREEDWORD(SKID, msg.skLevel, 0), damage, 1);
		break;
	}
	case SKID_AM_ACIDTERROR:
	{
		int vit;
		target->GetParameterValue(VAR_VIT, vit);
		int atk = data->data1 * GetAttackPoint(target, SKID_AM_ACIDTERROR, 0, true) / 100;
		int matk = data->data1 * GetMagicAttackModifiedPower(target, 100, 100, SKID_AM_ACIDTERROR, 0) / 100;
		const int def = GetModifiedTargetTotalDEF(target);
		const int mdef = GetModifiedTargetTotalMDEF(target);
		const int damage = atk + (matk - def) - mdef;
		msg.par1 = damage;
		if (damage < 1)
			msg.par1 = 1;
		msg.msgtype = 1;
		if (SkillAttack(&msg, 100, 100, false) && target->GetType() == PC_TYPE
			&& data->data2 > GetServerRandom(0, 20000) % 100)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0 , MSGpar::CVar());
		break;
	}
	case SKID_CR_HOLYCROSS:
	case SKID_NPC_DARKCROSS:
		if (SkillAttack(&msg, data->data1, 100, false))
			SetHandicapState(HEALTH_BLIND, target, data->data2, GetAttackMotionTime() + 100, 0, 0 LAST0);
		break;
	case SKID_MO_EXTREMITYFIST:
		msg.par1 = data->data1;
		MO_EXTREMITYFIST(target, &msg);
		break;
	case SKID_NPC_DARKTHUNDER:
		if (SkillAttack(&msg, 100, 100, false))
		{
			PosInfo from;
			PosInfo pushed;
			from.x = m_pathInfo.m_moveInfo.xPos;
			from.y = m_pathInfo.m_moveInfo.yPos;
			GetPushedPosition(from, pos, data->data2, pushed);
			msg.m_Cell1 = (short)pushed.x;
			msg.m_Cell2 = (short)pushed.y;
			CCharacterMgr::GetObj()->SendMsg(this, target, CM_KNOCKBACK, pushed.x, pushed.y, 1 , MSGpar::CVar());
		}
		break;
	case SKID_NPC_ARMORBRAKE:
		if (SkillAttack(&msg, data->data1, data->data2, false) && GetServerRandom(0, 20000) % 100 < data->data4)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_ARMOR, 0, 0, 0 , MSGpar::CVar());
		break;
	case SKID_NPC_HELMBRAKE:
		if (SkillAttack(&msg, data->data1, data->data2, false) && GetServerRandom(0, 20000) % 100 < data->data4)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_EQUIPMENT, 0x100, 0, 0 , MSGpar::CVar());
		break;
	case SKID_NPC_SHIELDBRAKE:
		if (SkillAttack(&msg, data->data1, data->data2, false) && GetServerRandom(0, 20000) % 100 < data->data4)
			CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_DAMAGE_EQUIPMENT, 0x20, 0, 0 , MSGpar::CVar());
		break;
	case SKID_NPC_WIDECRITICALWOUND:
		Actor_ThirdJobSkillAttackToCharacter((unsigned short)SKID, target, NULL, &msg);
		break;
	case SKID_WZ_FROSTNOVA:
	{
		unsigned int group = CZoneSkillGroupUniqueIDGenerator::GetObj()->Alloc();
		for (int x = -2; x <= 2; x++)
		{
			for (int y = -2; y <= 2; y++)
			{
				if (x != 0 || y != 0)
					CCharacterMgr::GetObj()->CreateSkill2(group, x + pos.x, y + pos.y, m_mapRes, JT_DUMMYSKILL,
						m_characterInfo.accountID, timeGetTime() + 200, msg.m_SKLevel, SKID_WZ_FROSTNOVA, 1, 0, 0, -1);
			}
		}
		break;
	}
	case SKID_PA_PRESSURE:
		PA_PRESSURE(target, data);
		break;
	case SKID_CR_ACIDDEMONSTRATION:
		CR_ACIDDEMONSTRATION(target, data, msg);
		break;
	case SKID_NPC_DANCINGBLADE:
		AEGIS_NPCSKILL(this, DANCINGBLADE, msg.targetAID, msg.skLevel);
		break;
	case SKID_NPC_DARKPIERCING:
		AEGIS_NPCSKILL(this, DARKPIERCING, target, msg);
		break;
	case SKID_NPC_ARROWSTORM:
		AEGIS_NPCSKILL(this, ARROWSTORM, data->data5, target);
		break;
	case SKID_NPC_FATALMENACE:
		AEGIS_NPCSKILL(this, FATALMENACE, data->data5);
		break;
	case SKID_NPC_VENOMIMPRESS:
		AEGIS_NPCSKILL(this, VENOMIMPRESS, data->data5);
		break;
	case SKID_MG_NAPALMBEAT:
	{
		int damage = data->data1 * GetMagicAttPower() / 100;
		damage = GetMagicAttackModifiedPower(target, 100, 100, SKID_MG_NAPALMBEAT, damage);
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		int dx = abs(m_pathInfo.m_moveInfo.xPos - targetPos.x);
		int dy = abs(m_pathInfo.m_moveInfo.yPos - targetPos.y);
		if (dx < 1)
			dx = 1;
		if (dy < 1)
			dy = 1;
		if (dx <= dy)
			dx = dy;
		damage = damage / dx;
		msg.par1 = damage - GetModifiedTargetTotalMDEF(target);
		if (msg.par1 <= 0)
			msg.par1 = 1;
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, false);
		msg.par1 = damage;
		SplashNapalmBeat(&msg, (short)pos.x, (short)pos.y, 1, msg.targetAID);
		break;
	}
	case SKID_WL_TETRAVORTEX:
		AEGIS_NPCSKILL(this, TETRAVORTEX, data->data5, target);
		break;
	case SKID_NPC_PHANTOMTHRUST:
		PHANTOMTHRUST(data->data5, target);
		break;
	case SKID_MG_COLDBOLT:
	case SKID_MG_FIREBOLT:
	case SKID_NPC_DARKSTRIKE:
		SkillAttack(&msg, 100, 100, false);
		break;
	case SKID_NPC_POISON_BUSTER:
		POISON_BUSTER(data->data5, target);
		break;
	case SKID_MO_BALKYOUNG:
		MO_BALKYOUNG(target, data->data1, &msg);
		break;
	case SKID_NPC_BLEEDING2:
		BLEEDING2(data->data5, target, &msg);
		break;
	case SKID_NPC_ACIDBREATH2:
		ACIDBREATH2(data->data5, target, &msg);
		break;
	case 5074:  // 0x55eb85
		break;
	default:
		GetCharSkill()->AttSkillToChar(this, target, SKID, data, &msg);
		break;
	}

	int motion = GetAttackMotionTime();
	m_npcSkill.m_fsmReleaseTime = timeGetTime() + motion;
}

// a monster's attack skill on a character (the splash skills and the rest through CCharSkill)

// A character stepped on one of this NPC's skill objects (ground skills and traps). objPtr is the skill object's
// MSG_TYPE4_FIVEDWORD: data1 its AID, data2 the level, data3 the SKID, data4 the cell (x << 16 | y).
// 2005's zone has no message of its own for a pushed target.
#define PUSH_TARGET CM_KNOCKBACK

// OFFSET: 0x00557ECD
// FUNCTION: fn_07254
void CNPC::OnTouchedSkillObject(int targetAID, int objPtr, int c)
{
	MSG_TYPE4_FIVEDWORD* data = (MSG_TYPE4_FIVEDWORD*)objPtr;
	const unsigned long skillAID = (unsigned long)data->data1;
	const int SKLevel = (int)data->data2;
	const int SKID = (int)data->data3;
	const int xPos = (int)(data->data4 >> 16);
	const int yPos = (int)(data->data4 & 0xffff);
	CCharacter* target = g_characterMgr.FastFindCharacter(targetAID);
	if (target == NULL)
		return;

	int state;
	target->GetParameterValue(VAR_STATE, state);
	if (state == 5)
		return;

	int immune;
	target->GetParameterValue(VAR_ISMAGICIMMUNE, immune);
	if (immune != 0 && g_skillTypeInfoMgr.GetSkillPattern((unsigned short)SKID) == 2)
		return;

	if (m_characterInfo._class != 1 && target->GetEffective(EFST_BASILICA, 0) != 0)
		return;

	int type = target->GetType();
	SKILLATTACK_MSG msg;
	msg.SKID = (unsigned short)SKID;
	msg.targetAID = targetAID;
	msg.actionType = ACTION_SPLASH;
	msg.m_SKLevel = (short)SKLevel;
	msg.skLevel = (short)SKLevel;
	msg.srcAID = skillAID;
	msg.m_HitCount = 1;
	msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
	msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;

	switch (SKID)
	{
	case SKID_WZ_WATERBALL:
		msg.actionType = ACTION_SKILL;
		msg.srcAID = GetAccountID();
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		SkillAttack(&msg, msg.m_SKLevel * 30 + 100, 100, false);
		break;

	case SKID_WZ_VERMILION:
		msg.m_HitCount = 10;
		msg.m_Flag = 1;
		if (msg.skLevel == 10)
		{
			const int percent = GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 525 : 500;
			SkillAttack(&msg, percent, 100, false);
		}
		else
		{
			const int plusPercent = GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 25 : 0;
			SkillAttack(&msg, msg.m_SKLevel * 20 + 80 + plusPercent, 100, false);
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 1000, SKID_WZ_VERMILION, 0, MSGpar::CVar());
		break;

	case SKID_WZ_METEOR:
	{
		msg.SKID = SKID_WZ_METEOR;
		if (msg.skLevel == 10)
			msg.m_HitCount = 15;
		else
			msg.m_HitCount = (short)((SKLevel - 1) / 2 + 1);
		const int percent = GetEffective(EFST_FIRE_INSIGNIA, 0) != 0 ? 125 : 100;
		SkillAttack(&msg, percent, 100, false);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_WZ_STORMGUST:
	{
		int bodyState;
		target->GetParameterValue(VAR_BODYSTATE, bodyState);
		if (bodyState == 2)
			return;
		PosInfo pos;
		pos.x = xPos;
		pos.y = yPos;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pushed;
		GetPushedPosition(pos, targetPos, 2, pushed);
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = 1;
		msg.srcAID = skillAID;
		msg.m_Cell1 = (short)pushed.x;
		msg.m_Cell2 = (short)pushed.y;
		if (SkillAttack(&msg, msg.m_SKLevel * 40 + 100, 100, false) == 0)
			return;
		g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushed.x, pushed.y, c, MSGpar::CVar());
		if (target->IsRightProperty(PROPERTY_UNDEAD) == 0)
			SetHandicapState(BODY_FREEZING, target, (SKLevel + 4) * 50, 0, 0, 1, 0);
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 450, SKID_WZ_STORMGUST, 0, MSGpar::CVar());
		break;
	}

	case SKID_WZ_QUAGMIRE:
	{
		if (type != PC_TYPE)
			return;
		if (target->GetEffective(EFST_QUAGMIRE, 0) != 0)
			return;
		int agi;
		int dex;
		target->GetParameterValue(VAR_AGI, agi);
		target->GetParameterValue(VAR_DEX, dex);
		agi = agi * -50 / 100;
		dex = dex * -50 / 100;
		g_characterMgr.SendMsg(this, target, CM_AGI_CHANGE, agi, 9999, SKID_WZ_QUAGMIRE, MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_DEX_CHANGE, dex, 9999, SKID_WZ_QUAGMIRE, MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_QUAGMIRE, 9999, -50, MSGpar::CVar());
		break;
	}

	case SKID_AS_VENOMDUST:
		if (type != PC_TYPE)
			return;
		SetHandicapState(HEALTH_POISON, target, 1000, 0, 0, 0, 0);
		break;

	case SKID_MA_SKIDTRAP:
		if (target->IsTarget(this, 4) == 0)
			return;
	case SKID_HT_SKIDTRAP:
	{
		if (GetType() == NPC_MOB_TYPE && type != PC_TYPE)
			return;
		PosInfo pos;
		pos.x = xPos;
		pos.y = yPos;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		PosInfo pushed;
		GetPushedPosition(pos, targetPos, SKLevel + 5, pushed);
		g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushed.x, pushed.y, c, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		if (target->GetType() == NPC_MOB_TYPE)
			((CNPC*)target)->m_npcStateUpdater.ProcessInput(NULL, 5, 0);
		break;
	}

	case SKID_NPC_CLOUD_KILL:
		CLOUD_KILL_Touch(target, SKLevel, skillAID);
		break;
	case SKID_MA_SANDMAN:
		if (target->IsTarget(this, 4) == 0)
			return;
	case SKID_HT_SANDMAN:
	{
		if (GetType() == NPC_MOB_TYPE && type != PC_TYPE)
			return;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		MSG_TYPE2_THREEDWORD skillInfo(SKID, SKLevel, 0);
		SplashAttack(0, targetPos.x, targetPos.y, 0, 1, 1, skillAID, &skillInfo, (SKLevel + 4) * 100, 1);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_HT_CLAYMORETRAP:
	{
		if (type != PC_TYPE)
			return;
		int dex;
		int intValue;
		GetParameterValue(VAR_DEX, dex);
		GetParameterValue(VAR_INT, intValue);
		const int damage = (int)((GetDexValue() + 100) * msg.skLevel * 2 * (m_characterInfo.clevel / 100.0f + 1.5f) + GetIntValue() * 5);
		MSG_TYPE2_THREEDWORD skillInfo(SKID_HT_CLAYMORETRAP, SKLevel, 0);
		SplashAttack(damage, xPos, yPos, 0, 5, 5, 0, &skillInfo, 100, 1);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_MA_FREEZINGTRAP:
		if (target->IsTarget(this, 4) == 0)
			return;
	case SKID_HT_FREEZINGTRAP:
	{
		if (GetType() == NPC_MOB_TYPE && type != PC_TYPE)
			return;
		PosInfo targetPos;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		MSG_TYPE2_THREEDWORD skillInfo(SKID, SKLevel, 0);
		SplashAttack(100, targetPos.x, targetPos.y, 0, 1, 1, skillAID, &skillInfo, SKLevel * 3000, 1);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_HT_ANKLESNARE:
	{
		if (type != PC_TYPE)
			return;
		const int minTime = (m_characterInfo.clevel + 100) * 30;
		int time = SKLevel * 4000;
		int agi;
		target->GetParameterValue(VAR_AGI, agi);
		time -= time * agi / 200;
		if (time < minTime)
			time = minTime;
		g_characterMgr.SendMsg(this, target, CM_MOVE_STOP, xPos, yPos, c, MSGpar::CVar());
		g_characterMgr.SendMsg(this, target, CM_SETEFFECTIVE, EFST_ANKLESNARE, time, 1, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, time, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_HT_SHOCKWAVE:
	{
		if (type != PC_TYPE)
			return;
		int maxsp;
		target->GetParameterValue(VAR_MAXSP, maxsp);
		target->UpdateParameterValue(VAR_SP, (SKLevel * 15 + 5) * maxsp / -100);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_EVILLAND2:
		EVILLAND2_Touch(target, &msg);
		break;

	case SKID_HT_FLASHER:
		if (type != PC_TYPE)
			return;
		SetHandicapState(HEALTH_BLIND, target, 1000, 1000, 0, 0, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;

	case SKID_HT_LANDMINE:
	case SKID_MA_LANDMINE:
		if (target->IsTarget(this, 4) == 0)
			return;
		msg.par1 = (__int64)((GetDexValue() + 100) * msg.skLevel * 2 * (m_characterInfo.clevel / 100.0f + 1.5f) + GetIntValue() * 5);
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, false);
		SetHandicapState(BODY_STUN, target, 100, 1000, 0, 0, 0);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 140, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;

	case SKID_NPC_ELECTRICWALK:
	case SKID_NPC_FIREWALK:
		PropertyWalk_Touch(target, SKID, SKLevel, xPos, yPos, skillAID);
		break;
	case SKID_MG_THUNDERSTORM:
	{
		if (target->GetType() != PC_TYPE)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		msg.SKID = SKID_MG_THUNDERSTORM;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		if (msg.m_SKLevel == 10)
			msg.m_HitCount = 20;
		else
			msg.m_HitCount = msg.m_SKLevel;
		msg.srcAID = skillAID;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		const int percent = GetEffective(EFST_WIND_INSIGNIA, 0) == 3 ? 125 : 100;
		SkillAttack(&msg, percent, 100, false);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_WZ_HEAVENDRIVE:
	{
		if (target->GetType() != PC_TYPE)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		msg.SKID = SKID_WZ_HEAVENDRIVE;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = msg.m_SKLevel;
		msg.srcAID = skillAID;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		const int percent = GetEffective(EFST_EARTH_INSIGNIA, 0) == 3 ? 125 : 100;
		SkillAttack(&msg, percent, 100, false);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_WZ_FROSTNOVA:
		if (target->GetType() != PC_TYPE)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = -1;
		msg.m_HitCount = 1;
		msg.srcAID = skillAID;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		SkillAttack(&msg, (SKLevel + 10) * 10, 100, false);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 0, 0, 0, MSGpar::CVar());
		SetHandicapState(BODY_FREEZING, target, SKLevel * 30 + 350, GetAttackMotionTime() + 100, SKLevel * 3000, 1, 0);
		break;

	case SKID_PR_SANCTUARY:
	{
		if (target->GetEffectState() & EFFECTSTATE_MADOGEAR)
			return;
		int race = 0;
		__int64 heal;
		if (SKLevel >= 7)
			heal = 777;
		else
			heal = SKLevel * 100;
		target->GetParameterValue(VAR_RACE, race);
		if (target->IsRightProperty(PROPERTY_UNDEAD) == 0 && race != RACETYPE_DEVIL)
		{
			int hp;
			int maxhp;
			target->GetParameterValue(VAR_HP, hp);
			target->GetParameterValue(VAR_MAXHP, maxhp);
			if (hp < maxhp && m_npcSkill.m_sanctuaryCnt > 0)
			{
				target->GetModifiedHealAmount(heal);
				if (target->GetEffective(EFST_AKAITSUKI, 0) != 0)
					AKAITSUKIOperation(target, heal, SKID_PR_SANCTUARY, 1);
				else
					g_characterMgr.SendMsg(this, target, CM_HEAL_HP, heal, 0, 0, MSGpar::CVar());
				NotifyUseSkill(SKID_AL_HEAL, targetAID, skillAID, (AEGIS_USESKILL_LEVEL)heal, true);
				target->GetParameterValue(VAR_HP, hp);
				if (hp >= maxhp)
					m_npcSkill.m_sanctuaryCnt--;
			}
		}
		else
		{
			PosInfo pos;
			pos.x = xPos;
			pos.y = yPos;
			PosInfo targetPos;
			target->GetParameterValue(VAR_CURXPOS, targetPos.x);
			target->GetParameterValue(VAR_CURYPOS, targetPos.y);
			PosInfo pushed;
			GetPushedPosition(pos, targetPos, 2, pushed);
			msg.SKID = SKID_AL_HEAL;
			msg.targetAID = targetAID;
			msg.actionType = ACTION_SPLASH;
			msg.m_SKLevel = (short)SKLevel;
			msg.srcAID = skillAID;
			msg.m_Cell1 = (short)pushed.x;
			msg.m_HitCount = 1;
			msg.m_Cell2 = (short)pushed.y;
			msg.par1 = heal / 2;
			msg.msgtype = 1;
			if (SkillAttack(&msg, 100, 100, false) != 0)
			{
				g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushed.x, pushed.y, c, MSGpar::CVar());
				m_npcSkill.m_sanctuaryCnt--;
			}
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 1000, SKID_PR_SANCTUARY, 0, MSGpar::CVar());
		break;
	}

	case SKID_WZ_FIREPILLAR:
		if (target->GetType() != PC_TYPE)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		msg.SKID = SKID_WZ_FIREPILLAR;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = msg.m_SKLevel + 2;
		msg.m_Cell1 = (short)m_pathInfo.m_moveInfo.xPos;
		msg.m_Cell2 = (short)m_pathInfo.m_moveInfo.yPos;
		msg.srcAID = skillAID;
		msg.par1 = (GetMagicAttPower() / 5 + 50) * (msg.m_SKLevel + 2);
		msg.par1 = GetMagicAttackModifiedPower(target, 100, 100, SKID_WZ_FIREPILLAR, msg.par1);
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, false);
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_UPDATEPARAMETER, VAR_JOB, 136, 0, MSGpar::CVar());
		g_characterMgr.SendMsg(this, skillAID, CM_SKILL_EXPIRETIME, 1500, 0, 0, MSGpar::CVar());
		break;

	case SKID_AM_DEMONSTRATION:
	{
		if (target->GetType() != PC_TYPE)
			return;
		if (target->IsTarget(this, 0) == 0)
			return;
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = target->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = 1;
		msg.srcAID = skillAID;
		msg.m_Cell1 = (short)xPos;
		msg.m_Cell2 = (short)yPos;
		const int percent = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_DEMONSTRATION, SM_GETINFO_SKILL, SKLevel, 1, 0, MSGpar::CVar());
		const int atk = GetAttackPoint(target, 0, 0);
		const int matk = GetMagicAttackModifiedPower(target, 100, 100, SKID_AM_DEMONSTRATION, 0);
		const int def = GetModifiedTargetTotalDEF(target);
		const int mdef = GetModifiedTargetTotalMDEF(target);
		const int damage = matk * percent / 100 + atk * percent / 100 - def - mdef;
		msg.par1 = damage;
		if (damage < 1)
			msg.par1 = 1;
		msg.msgtype = 1;
		if (SkillAttack(&msg, 100, 100, false) != 0)
		{
			const int chance = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_DEMONSTRATION, SM_GETINFO_SKILL, SKLevel, 2, 0, MSGpar::CVar());
			if (chance > GetServerRandom(0, 20000) % 100)
				g_characterMgr.SendMsg(NULL, target, CM_DAMAGE_WEAPON, 0, 0, 0, MSGpar::CVar());
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 500, SKID_AM_DEMONSTRATION, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_ASSASSINCROSS:
	{
		static SK_NPC_ASSASSINCROSS* cpSK_NPC_ASSASSINCROSS = (SK_NPC_ASSASSINCROSS*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_ASSASSINCROSS);
		CCharacterMgr::GetObj()->SendMsg(NULL, target, CM_SETEFFECTIVE, 0x47, 9999, cpSK_NPC_ASSASSINCROSS->GetPercentASP_UP(SKLevel), MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 500, SKID_NPC_ASSASSINCROSS, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_DISSONANCE:
	{
		if (target->IsTarget(this, 0) == 0)
			return;
		static SK_NPC_DISSONANCE* cpSK_NPC_DISSONANCE = (SK_NPC_DISSONANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_DISSONANCE);
		int x = 0;
		target->GetParameterValue(VAR_CURXPOS, x);
		int y = 0;
		target->GetParameterValue(VAR_CURYPOS, y);
		msg.SKID = SKID_NPC_DISSONANCE;
		msg.targetAID = target->GetAccountID();
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = 1;
		msg.srcAID = GetAccountID();
		msg.m_Cell1 = (short)x;
		msg.m_Cell2 = (short)y;
		msg.par1 = cpSK_NPC_DISSONANCE->GetDamage(SKLevel) + SKLevel * 10;
		msg.msgtype = 1;
		SkillAttack(&msg, 100, 100, false);
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 3000, SKID_NPC_DISSONANCE, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_UGLYDANCE:
	{
		if (target->IsTarget(this, 0) == 0)
			return;
		static SK_NPC_UGLYDANCE* cpSK_NPC_UGLYDANCE = (SK_NPC_UGLYDANCE*)g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_NPC_UGLYDANCE);
		int x = 0;
		target->GetParameterValue(VAR_CURXPOS, x);
		int y = 0;
		target->GetParameterValue(VAR_CURYPOS, y);
		const int damage = cpSK_NPC_UGLYDANCE->GetDamage(SKLevel) * SKLevel;
		target->UpdateParameterValue(VAR_SP, -damage);
		CCharacterMgr::GetObj()->SendMsg(this, target, CM_SETINVINCIBLE, 3000, SKID_NPC_UGLYDANCE, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_FLAMECROSS:
		FLAMECROSS_Touch(target, SKLevel, skillAID);
		break;
	case SKID_MG_FIREWALL:
	{
		PosInfo targetPos;
		int dir;
		target->GetParameterValue(VAR_CURXPOS, targetPos.x);
		target->GetParameterValue(VAR_CURYPOS, targetPos.y);
		target->GetParameterValue(VAR_CURDIR, dir);
		msg.SKID = (unsigned short)SKID;
		msg.targetAID = targetAID;
		msg.actionType = ACTION_SPLASH;
		msg.m_SKLevel = (short)SKLevel;
		msg.m_HitCount = 1;
		if (target->IsRightProperty(PROPERTY_UNDEAD) != 0)
		{
			target->UpdateParameterValue(VAR_DAMAGENOMOTIONTIME, timeGetTime() + 2000);
			msg.m_Cell1 = (short)targetPos.x;
			msg.m_Cell2 = (short)targetPos.y;
			SkillAttack(&msg, 50, 100, false);
		}
		else
		{
			PosInfo pushed;
			GetPushedPosition2(targetPos.x, targetPos.y, dir, 2, pushed);
			msg.m_Cell1 = (short)pushed.x;
			msg.m_Cell2 = (short)pushed.y;
			if (SkillAttack(&msg, 50, 100, false) != 0)
				g_characterMgr.SendMsg(this, target, PUSH_TARGET, pushed.x, pushed.y, c, MSGpar::CVar());
		}
		g_characterMgr.SendMsg(this, skillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
		break;
	}

	case SKID_NPC_HELLBURNING:
		HELLBURNING_Touch(target);
		break;
	case SKID_NPC_STORMGUST2:
		STORMGUST2_Touch(target, SKLevel, skillAID);
		break;
	case SKID_CR_GRANDCROSS:
	case SKID_NPC_GRANDDARKNESS:
		if (type == NPC_MOB_TYPE)
		{
			if (target != this)
				return;
		}
		else
		{
			if (type != PC_TYPE)
				return;
			if (target->IsTarget(this, 0) == 0)
				return;
		}
		if (target != this)
		{
			const int atk = GetAttackPoint(target, (unsigned short)SKID, 0);
			const int matk = GetMagicAttackModifiedPower(target, 100, 100, (unsigned short)SKID, 0);
			const int defense = GetModifiedTargetTotalDEF(target) + GetModifiedTargetTotalMDEF(target);
			int power = (int)((atk + matk) / 2 * (data->data2 * 40 + 100) / 100);
			power -= defense;
			if (power <= 0)
				power = 1;
			int targetProperty;
			target->GetParameterValue(VAR_CURRENTSTATE, targetProperty);
			const int property = g_skillTypeInfoMgr.GetProperty((unsigned short)SKID);
			power += g_zoneScript.GetAttackPlusPower(targetProperty, property, power);
			msg.targetAID = target->GetAccountID();
			msg.actionType = ACTION_SPLASH;
			msg.SKID = (unsigned short)SKID;
			msg.m_SKLevel = (short)SKLevel;
			msg.m_HitCount = 1;
			msg.m_Cell1 = (short)xPos;
			msg.m_Cell2 = (short)yPos;
			msg.par1 = power;
			msg.msgtype = 1;
			if (SkillAttack(&msg, 100, 100, false) != 0 && (SKID == SKID_NPC_GRANDDARKNESS || target->IsRightProperty(PROPERTY_UNDEAD) != 0))
				SetHandicapState(HEALTH_BLIND, target, 1000, 0, 0, 0, 0);
		}
		else
		{
			PACKET_ZC_NOTIFY_SKILL2 packet;
			packet.PacketType = HEADER_ZC_NOTIFY_SKILL2;
			const unsigned long now = timeGetTime();
			packet.startTime = now;
			packet.action = ACTION_ATTACK_NOMOTION;
			packet.targetID = packet.AID = GetAccountID();
			int attackedMT;
			GetParameterValue(VAR_ATTACKEDMT, attackedMT);
			packet.attackedMT = attackedMT;
			packet.attackMT = 0;
			packet.level = (short)SKLevel;
			packet.count = 1;
			packet.SKID = (unsigned short)SKID;
			packet.damage = 0;
			g_characterMgr.SendMsg(NULL, this, CM_SEND_DAMAGEPACKET, 0x21, (int)&packet, 0, MSGpar::CVar());

			COMMAND_QUEUE command;
			command.commandID = ATTACKED_IN;
			command.executionTime = now;
			command.sender = GetAccountID();
			command.par1 = packet.damage;
			command.par2 = 1;
			InsertCommand(&command);
		}
		g_characterMgr.SendMsg(this, target, CM_SETINVINCIBLE, 300, SKID, 0, MSGpar::CVar());
		if (SKID != SKID_CR_GRANDCROSS)
			g_characterMgr.SendMsg(this, skillAID, CM_SKILLOBJ_DECLIFECOUNT, 0, 0, 0, MSGpar::CVar());
		break;

	case SKID_NPC_REVERBERATION:
		REVERBERATION_Explode(SKLevel, skillAID);
		break;
	case SKID_NPC_MAGMA_ERUPTION:
		MAGMA_ERUPTION_Touch(target, SKLevel, skillAID, xPos, yPos);
		break;
	case SKID_NPC_PSYCHIC_WAVE:
		PSYCHIC_WAVE_Touch(target, msg);
		break;
	case SKID_WL_EARTHSTRAIN:
		EARTHSTRAIN_Touch(target, SKLevel, skillAID);
		break;
	case SKID_NPC_VENOMFOG:
		VENOMFOG_Touch(target, SKLevel, skillAID);
		break;
	case SKID_NPC_ICEMINE:
		ICEMINE_Touch(target, SKLevel, skillAID);
		break;
	default:
		GetCharSkill()->OnTouchedSkillObj(this, target, SKID, data);
		break;
	}
}


// on the cell it was used at
// OFFSET: 0x00550684
// FUNCTION: fn_07167
void CNPC::MG_FIREWALL(const int in_SKLevel, const int in_xPos, const int in_yPos, const int in_duration)
{
	const int xPos = m_pathInfo.m_moveInfo.xPos;
	const int yPos = m_pathInfo.m_moveInfo.yPos;
	if (!m_mapRes->IsDirectPath2(xPos, yPos, in_xPos, in_yPos, 1))
		return;
	const std::pair<int, std::vector<SKILL_CELL_OFFSET> > wallCells = GetFireWallCells((short)xPos, (short)yPos, in_xPos, in_yPos);
	CCharacterMgr::GetObj()->CreateSkillGroup(in_xPos, in_yPos, m_mapRes, 0x7f, this, timeGetTime() + in_duration, (short)in_SKLevel,
		SKID_MG_FIREWALL, in_SKLevel + 4, 0, 1, wallCells.second, (char)wallCells.first, 0);
}
