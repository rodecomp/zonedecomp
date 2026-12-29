// CZGuildInfo: a guild on the zone server (ZGuildInfo.cpp). Written from the older ZoneProcess decompilation and fixed
// against the base build's cut: the 2013 build has no Trace calls, copies with memcpy_s, loads the emblem through
// snprintf and moved the emblem download to CZGuildMgr (GuildStuff).
#include "AegisChanges.h"
#include "stdafx.h"
#include "ZGuildInfo.h"
#include "ZGuildMgr.h"
#include "MapResMgr.h"
#include "SectionMgr.h"
#include "MapRes.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "PC.h"
#include "SkillTypeInfoMgr.h"
#include "SkillID.h"
#include "ZoneEnums.h"
#include "ExpParameter.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
#include <string>

#pragma pack(push, 1)
struct PACKET_GUILD_BAN
{
	short cmd;
	int GDID;
	int AID;
	int GID;
	char reason[40];  // 0x2ef7: 54 bytes, no names
};
struct PACKET_DISORGANIZE
{
	short cmd;
	int GDID;
	int AID;
	int GID;
	int result;
};
struct PACKET_DISORGANIZE_ACK
{
	short cmd;
	int result;
};
struct GUILD_POSITION_ENTRY
{
	int id;
	unsigned int rights;
	int grade;
	int service;
	char name[NAME_LENGTH];
};
struct GUILD_CHANGE_POS_ENTRY
{
	unsigned long a;
	unsigned long b;
	unsigned long c;
};
struct PACKET_GUILD_LIST_HEADER
{
	short cmd;
	short len;
};
struct PACKET_GUILD_LIST_IN
{
	short cmd;
	unsigned short len;
	int GDID;
	int AID;
};
struct PACKET_NOTICE_IN
{
	short cmd;
	int GDID;
	char subject[60];
	char notice[120];
};
struct PACKET_NOTICE_OUT
{
	short cmd;
	char subject[60];
	char notice[120];
};
struct PACKET_MEMBER_ADD
{
	short cmd;
	int unknown;
	GUILDMINFO info;
};
struct PACKET_MEMBER_INFO
{
	short cmd;
	GUILD_MEMBER_INFO info;
};
struct PACKET_MEMBER_FRAG
{
	short cmd;
	GUILDMINFO info;
};
struct PACKET_RELATED
{
	short cmd;
	int unknown;
	int GDID;
	int relation;
};
struct PACKET_RELATED_OUT
{
	short cmd;
	int GDID;
	int relation;
};
struct PACKET_ADD_EXP
{
	short cmd;
	int unknown;
	int a;
	int b;
};
struct SKILL_NOTIFY_ENTRY
{
	unsigned short id;
	int type;
	short level;
	short spCost;
	short range;
	char name[NAME_LENGTH];
	bool upgradable;
};
struct PACKET_SKILL_DATA
{
	short cmd;
	short len;
	int unknown;
	int flag;
	unsigned short data[1];
};
struct SKILL_PAIR
{
	unsigned short id;
	unsigned short level;
};
struct PACKET_SKILL_NOTIFY
{
	short cmd;
	short len;
	short point;
};
struct PACKET_SKILL_UP
{
	short cmd;
	short len;
	int GDID;
	int skillPoint;
};
struct PACKET_SKILL_UP_MAXUSER
{
	short cmd;
	int GDID;
	int result;
};
struct PACKET_MAP_CHANGE
{
	short cmd;
	unsigned long GDID;
	unsigned long id;
	char map[16];
};
struct PACKET_POSITION
{
	short cmd;
	unsigned long id;
	short x;
	short y;
};
#pragma pack(pop)

// OFFSET: 0x00693911
// FUNCTION: fn_16536
CZGuildInfo::CZGuildInfo()
{
	MemberFragNum = 0;
	m_JoinGID = 0;
}

// OFFSET: 0x00693969
// FUNCTION: fn_16537
CZGuildInfo::~CZGuildInfo()
{
}

// OFFSET: 0x006942CB
// FUNCTION: fn_16551
void CZGuildInfo::Init()
{
	CGuild::Init();
	m_packetDispatcher.m_guildInfo = this;
	m_skill.clear();
	m_learnedSkillCount = 0;
}

// OFFSET: 0x00693D4B
// FUNCTION: fn_16543
void CZGuildInfo::DeleteMember(unsigned long GID)
{
	// 0x693d4b: out of the list first, then everybody around sees the character without emblem and title
	const std::vector<GUILDMINFO*>::iterator it = std::find_if(m_guildMInfo.begin(), m_guildMInfo.end(),
		[GID](const GUILDMINFO* in_pMember) { return in_pMember->GID == GID; });
	if (it != m_guildMInfo.end())
	{
		GUILDMINFO info = **it;
		m_GuildMInfoMPool.Free(*it);
		m_guildMInfo.erase(it);
		CPC* pc = static_cast<CPC*>(InstanceCCharacterMgr()->FindCharacter(info.AID, 0));
		if (pc != NULL)
		{
			pc->UpdateParameterValue(VAR_GDID, 0);
			NotifyPositionName(info.AID);
			NotifyEmblem(pc, 0, 0);
		}
	}
}

// 0x6939ff: the member goes in any case, also when there is no room for the ban's entry
// OFFSET: 0x006939FF
// FUNCTION: fn_16539
void CZGuildInfo::BanMember(char* packet)
{
	PACKET_GUILD_BAN* p = (PACKET_GUILD_BAN*)packet;
	const int GID = p->GID;
	const std::vector<GUILDMINFO*>::iterator it = std::find_if(m_guildMInfo.begin(), m_guildMInfo.end(),
		[GID](const GUILDMINFO* in_pMember) { return in_pMember->GID == GID; });
	if (it != m_guildMInfo.end())
	{
		GUILDMINFO member = **it;
		m_GuildMInfoMPool.Free(*it);
		m_guildMInfo.erase(it);
		if (GetGuildBanishSize() >= 2)
			DeleteFirstBanishInfo();
		GUILDBANISHINFO* info = m_GuildBanishInfoMPool.Alloc();
		if (info != NULL)
		{
			info->AID = p->AID;
			info->GDID = m_GDID;
			info->GID = p->GID;
			char (&reason)[50] = info->Reason;
			memcpy_s(reason, sizeof(reason), p->reason, sizeof(p->reason));
			reason[sizeof(reason) - 1] = 0;
			AddGuildBanishInfo(info);
		}
		CPC* pc = static_cast<CPC*>(InstanceCCharacterMgr()->FindCharacter(member.AID, 0));
		if (pc != NULL && pc->GetCharacterID() == GID)
		{
			pc->CloseGuildStore(false);
			pc->UpdateParameterValue(VAR_GDID, 0);
			NotifyEmblem(pc, 0, 0);
		}
		NotifyPositionName(member.AID);
	}
}

// OFFSET: 0x00693B32
// FUNCTION: fn_16540
void CZGuildInfo::BroadCast(int size, char* packet)
{
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		if ((*it)->status == 1)
			InstanceCCharacterMgr()->SendMsg(NULL, (*it)->AID, CM_SEND_PACKET, size, (int)packet, 0, MSGpar::CVar());
	}
}

typedef void(__thiscall* AegisPCSendFn)(CCharacter* pc, int len, char* buf);

// OFFSET: 0x00694AC0
// FUNCTION: fn_16562
void CZGuildInfo::SendGuildChat(char* text, int size)
{
	PACKET_GUILD_LIST_HEADER hdr;
	hdr.cmd = HEADER_ZC_GUILD_CHAT;
	hdr.len = (short)(size + 4);
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		if ((*it)->status == 1)
		{
			CCharacter* ch = InstanceCCharacterMgr()->FindCharacter((*it)->AID, 0);
			int gdid;
			if (ch)
			{
				ch->GetParameterValue(VAR_GDID, gdid);
				if (m_GDID == gdid && static_cast<CPC*>(ch)->GetCharacterID() == (unsigned long)(*it)->GID)
				{
					// CPC::Send (the client's connection), the vftable's slot 4
					((AegisPCSendFn)(*(void***)ch)[5])(ch, 4, (char*)&hdr);
					((AegisPCSendFn)(*(void***)ch)[5])(ch, size, text);
				}
			}
		}
	}
}

// OFFSET: 0x00693E70
// FUNCTION: fn_16545
void CZGuildInfo::DisOrganizeGuild(char* packet)
{
	PACKET_DISORGANIZE* p = (PACKET_DISORGANIZE*)packet;
	PACKET_DISORGANIZE_ACK ack;
	ack.cmd = HEADER_ZC_ACK_DISORGANIZE_GUILD_RESULT;
	ack.result = p->result;
	InstanceCCharacterMgr()->SendMsg(NULL, p->AID, CM_SEND_PACKET, 6, (int)&ack, 0, MSGpar::CVar());
	if (p->result == 0)
	{
		DeleteMember(p->GID);
		g_ZGuildMgr.FreeGuild(this, 1);
	}
}

// OFFSET: 0x0069404D
// FUNCTION: fn_16548
void CZGuildInfo::GetGuildPosition(char* packet, unsigned short size)
{
	const GUILD_POSITION_ENTRY* const entries = (GUILD_POSITION_ENTRY*)(packet + 12);
	GUILD_POSITION_ENTRY* entry = (GUILD_POSITION_ENTRY*)(packet + 12);
	const int count = (size - 12) / sizeof(GUILD_POSITION_ENTRY);
	if (count <= 0)
		return;
	std::vector<int> changed;
	for (int i = 1; i <= count; ++i)
	{
		const int join = entry->rights & 1;
		const int penalty = (entry->rights >> 4) & 1;
		const int storage = (entry->rights >> 8) & 1;
		UpdateMemberPosition(entry->id, entry->name, entry->service, storage, join, penalty);
		changed.push_back(entry->id);
		++entry;
	}
	const int length = sizeof(PACKET_GUILD_LIST_HEADER) + count * sizeof(GUILD_POSITION_ENTRY);
	PACKET_GUILD_LIST_HEADER* out = (PACKET_GUILD_LIST_HEADER*)_malloca(length);
	if (out == NULL)
		return;
	out->cmd = HEADER_ZC_ACK_CHANGE_GUILD_POSITIONINFO;
	out->len = (short)length;
	memcpy_s(out + 1, length - sizeof(PACKET_GUILD_LIST_HEADER), entries, count * sizeof(GUILD_POSITION_ENTRY));
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		GUILDMINFO* info = *it;
		if (info->status != 1)
			continue;
		InstanceCCharacterMgr()->SendMsg(NULL, info->AID, CM_SEND_PACKET, out->len, (int)out, 0, MSGpar::CVar());
		if (std::find(changed.begin(), changed.end(), info->PositionID) != changed.end())
			NotifyPositionName(info->AID);
	}
	_freea(out);
}

// OFFSET: 0x00693B76
// FUNCTION: fn_16541
void CZGuildInfo::ChangeMemberPosition(char* packet, unsigned short size)
{
	const int count = (((PACKET_GUILD_LIST_IN*)packet)->len - sizeof(PACKET_GUILD_LIST_IN)) / sizeof(GUILD_CHANGE_POS_ENTRY);
	if (count <= 0)
		return;
	GUILD_CHANGE_POS_ENTRY* entries = (GUILD_CHANGE_POS_ENTRY*)(packet + sizeof(PACKET_GUILD_LIST_IN));
	GUILD_CHANGE_POS_ENTRY* entry = entries;
	for (int i = 1; i <= count; ++i)
	{
		UpdateMemberChangePos(entry->b, entry->c);
		++entry;
	}
	const int length = sizeof(PACKET_GUILD_LIST_HEADER) + count * sizeof(GUILD_CHANGE_POS_ENTRY);
	PACKET_GUILD_LIST_HEADER* out = (PACKET_GUILD_LIST_HEADER*)_malloca(length);
	if (out == NULL)
		return;
	out->cmd = HEADER_ZC_ACK_REQ_CHANGE_MEMBERS;
	out->len = (short)length;
	memcpy_s(out + 1, length - sizeof(PACKET_GUILD_LIST_HEADER), entries, count * sizeof(GUILD_CHANGE_POS_ENTRY));
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		GUILDMINFO* info = *it;
		if (info->status != 1)
			continue;
		InstanceCCharacterMgr()->SendMsg(NULL, info->AID, CM_SEND_PACKET, out->len, (int)out, 0, MSGpar::CVar());
		NotifyPositionName(info->AID);
	}
	_freea(out);
}

// OFFSET: 0x00693FA5
// FUNCTION: fn_16547
void CZGuildInfo::GetGuildNotice(char* packet)
{
	PACKET_NOTICE_IN* p = (PACKET_NOTICE_IN*)packet;
	PACKET_NOTICE_OUT out;
	m_guildNotice.GDID = p->GDID;
	memcpy_s(m_guildNotice.Notice, sizeof(m_guildNotice.Notice), p->notice, sizeof(m_guildNotice.Notice));
	memcpy_s(m_guildNotice.Subject, sizeof(m_guildNotice.Subject), p->subject, sizeof(m_guildNotice.Subject));
	memcpy_s(out.notice, sizeof(out.notice), m_guildNotice.Notice, sizeof(out.notice));
	memcpy_s(out.subject, sizeof(out.subject), m_guildNotice.Subject, sizeof(out.subject));
	out.cmd = HEADER_ZC_GUILD_NOTICE;
	BroadCast(182, (char*)&out);
}

// OFFSET: 0x00694B5A
// FUNCTION: fn_16563
void CZGuildInfo::SendGuildNotice(unsigned long AID)
{
	PACKET_NOTICE_OUT out;
	memcpy_s(out.notice, sizeof(out.notice), m_guildNotice.Notice, sizeof(out.notice));
	memcpy_s(out.subject, sizeof(out.subject), m_guildNotice.Subject, sizeof(out.subject));
	out.cmd = HEADER_ZC_GUILD_NOTICE;
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, 182, (int)&out, 0, MSGpar::CVar());
}

// OFFSET: 0x00694201
// FUNCTION: fn_16550
void CZGuildInfo::GuildMemberAdd(char* packet)
{
	PACKET_MEMBER_ADD* p = (PACKET_MEMBER_ADD*)packet;
	GUILDMINFO* info = AllocGuildMInfo();
	if (info)
	{
		InitGuildMInfo(info, p->info.AID, p->info.GDID, p->info.GID, 19, 1,
			p->info.Level, p->info.job, p->info.head, p->info.headPalette, p->info.sex, 0);
		AddGuildMInfo(info);
		PACKET_MEMBER_INFO out;
		ConvertGuildMInfo(p->info, out.info);
		out.cmd = 0xa85;  // 82 bytes, without the name (0x694201)
		CCharacter* ch = InstanceCCharacterMgr()->FindCharacter(p->info.AID, 0);
		if (ch)
			ch->UpdateParameterValue(VAR_GDID, p->info.GDID);
		BroadCast(sizeof(out), (char*)&out);
	}
}

// OFFSET: 0x00693CAF
// FUNCTION: fn_16542
int CZGuildInfo::ConvertGuildMInfo(GUILDMINFO info, GUILD_MEMBER_INFO& out)
{
	out.AID = info.AID;
	out.exp = info.MemberExp;
	out.status = info.status;
	out.GID = info.GID;
	out.head = info.head;
	out.level = (short)info.Level;
	out.positionID = info.PositionID;
	memcpy_s(out.memo, sizeof(out.memo), info.Memo, sizeof(out.memo));
	out.head = info.head;
	out.job = (short)info.job;
	out.headPalette = info.headPalette;
	out.sex = info.sex;
	out.level = (short)info.Level;
	return 1;
}

// OFFSET: 0x00693ECA
// FUNCTION: fn_16546
int CZGuildInfo::GetGuildMInfo(char* buf, int in_size)
{
	GUILD_MEMBER_INFO info;
	int index = 0;
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		info.AID = (*it)->AID;
		info.exp = (*it)->MemberExp;
		info.status = (*it)->status;
		info.GID = (*it)->GID;
		info.job = (short)(*it)->job;
		info.level = (short)(*it)->Level;
		info.head = (*it)->head;
		info.headPalette = (*it)->headPalette;
		info.sex = (*it)->sex;
		info.positionID = (*it)->PositionID;
		memcpy_s(info.memo, sizeof(info.memo), (*it)->Memo, sizeof(info.memo));
		memcpy_s(buf + index * sizeof(info), in_size - index * sizeof(info), &info, sizeof(info));
		++index;
	}
	return 1;
}

// OFFSET: 0x00693E05
// FUNCTION: fn_16544
void CZGuildInfo::DeleteRelatedGuild(char* packet)
{
	PACKET_RELATED* p = (PACKET_RELATED*)packet;
	DeleteGuildAllyInfo(p->GDID, p->relation);
	PACKET_RELATED_OUT out;
	out.GDID = p->GDID;
	out.relation = p->relation;
	out.cmd = HEADER_ZC_DELETE_RELATED_GUILD;
	BroadCast(10, (char*)&out);
	if (p->relation == 0)
		InstanceCMapResMgr()->OnDeleteRelated(m_GDID, p->GDID);
}

// OFFSET: 0x0069493C
// FUNCTION: fn_16559
void CZGuildInfo::OnAddExp(char* packet)
{
	PACKET_ADD_EXP* p = (PACKET_ADD_EXP*)packet;
	AddGuildExp(p->a, p->b);
}

// OFFSET: 0x00694951
// FUNCTION: fn_16560
void CZGuildInfo::OnGetMemberFrag(char* packet)
{
	PACKET_MEMBER_FRAG* p = (PACKET_MEMBER_FRAG*)packet;
	GUILDMINFO* info = AllocGuildMInfo();
	if (info)
	{
		memcpy_s(info, sizeof(GUILDMINFO), &p->info, sizeof(GUILDMINFO));
		AddGuildMInfo(info);
	}
}

// FOLDED: fn_01372
void CZGuildInfo::OnZenyUpdateAll(char*)
{
}

// OFFSET: 0x00694746
// FUNCTION: fn_16558
void CZGuildInfo::NotifySkillInfo(unsigned long AID)
{
	PACKET_SKILL_NOTIFY hdr;
	char buf[3072];
	hdr.cmd = HEADER_ZC_GUILD_SKILLINFO;
	hdr.len = 6;
	hdr.point = (short)m_skillPoint;
	int total = 0;
	std::map<unsigned short, unsigned short>::iterator it;
	for (it = m_skill.begin(); it != m_skill.end(); ++it)
	{
		char* name = g_skillTypeInfoMgr.GetSkillName(it->first);
		if (name)
		{
			SKILL_NOTIFY_ENTRY e;
			memcpy_s(e.name, sizeof(e.name), name, sizeof(e.name));
			e.id = it->first;
			e.level = it->second;
			e.spCost = g_skillTypeInfoMgr.GetSkillSPCost(e.id, e.level);
			e.type = g_skillTypeInfoMgr.GetType(e.id);
			e.range = g_skillTypeInfoMgr.GetAttackRange(e.id, e.level);
			e.upgradable = g_skillTypeInfoMgr.IsNextLevelUpgradable(e.id, e.level, 0);
			if (g_skillTypeInfoMgr.IsConditionalSkill(0, e.id))
			{
				if (IsEnableSkill(e.id) == 1)
					e.upgradable = g_skillTypeInfoMgr.IsNextLevelUpgradable(e.id, e.level, 0);
				else
					e.upgradable = false;
			}
			if (total + sizeof(e) > sizeof(buf))
				break;
			memcpy_s(buf + total, sizeof(buf) - total, &e, 37);
			total += 37;
		}
	}
	hdr.len += (short)total;
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, 6, (int)&hdr, 0, MSGpar::CVar());
	InstanceCCharacterMgr()->SendMsg(NULL, AID, CM_SEND_PACKET, total, (int)buf, 0, MSGpar::CVar());
}

// OFFSET: 0x00694985
// FUNCTION: fn_16561
void CZGuildInfo::OnNotifySkillData(char* packet, unsigned short size)  // 0x694985
{
	PACKET_SKILL_DATA* p = (PACKET_SKILL_DATA*)packet;
	m_skill.clear();
	const char* data = packet + 16;
	int remain = size - 16;
	int used = 0;
	int learned = 0;
	int pos = 0;
	unsigned short id;
	unsigned short level;
	while (pos + 4 <= remain)
	{
		memcpy_s(&id, sizeof(id), data, sizeof(id));
		data += sizeof(id);
		memcpy_s(&level, sizeof(level), data, sizeof(level));
		data += sizeof(level);
		pos += 4;
		m_skill[id] = level;
		used += level;
		if (0 < level)
			++learned;
	}
	m_learnedSkillCount = learned;
	m_skillPoint = m_level - used - 1;
	if (m_skillPoint < 0)
	{
		for (std::map<unsigned short, unsigned short>::iterator it = m_skill.begin(); it != m_skill.end(); ++it)
			it->second = 0;
		m_learnedSkillCount = 0;
		m_skillPoint = m_level - 1;
		m_maxUserNum = 16;
	}
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		if ((*it)->status == 1 && p->flag != 0)
			NotifySkillInfo((*it)->AID);
	}
}

// OFFSET: 0x00694BDA
// FUNCTION: fn_16564
void CZGuildInfo::UpgradeSkillLevel(unsigned short skillID)
{
	std::map<unsigned short, unsigned short>::iterator it = m_skill.find(skillID);
	int total = 0;
	if (it != m_skill.end() && m_skillPoint > 0 && g_skillTypeInfoMgr.IsNextLevelUpgradable(skillID, it->second, 0))
	{
		m_skillPoint--;
		it->second++;
		PACKET_SKILL_UP pkt;
		char buf[300];
		int level = it->second;
		pkt.cmd = HEADER_ZI_GDSKILL_UPDATE;
		pkt.GDID = m_GDID;
		int size = 0;
		SKILL_PAIR sp;
		for (it = m_skill.begin(); it != m_skill.end(); ++it)
		{
			if (size + 4 > 300)
				break;
			sp.id = it->first;
			sp.level = it->second;
			memcpy_s(buf + size, sizeof(buf) - size, &sp, sizeof(sp));
			size += 4;
			total += it->second;
		}
		m_skillPoint = m_level - total - 1;
		pkt.skillPoint = m_skillPoint;
		pkt.len = (short)size + 12;
		InstanceCCharacterMgr()->SendToIServer(12, (char*)&pkt);
		InstanceCCharacterMgr()->SendToIServer(size, buf);
		if (skillID == SKID_GD_EXTENSION)
		{
			PACKET_SKILL_UP_MAXUSER homun;
			homun.cmd = HEADER_ZI_GUILD_CHANGEMAXUSER;
			homun.GDID = m_GDID;
			homun.result = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_EXTENSION, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
			InstanceCCharacterMgr()->SendToIServer(10, (char*)&homun);
		}
	}
}

// OFFSET: 0x006941D3
// FUNCTION: fn_16549
int CZGuildInfo::GetSkillLevel(unsigned short skillID)
{
	std::map<unsigned short, unsigned short>::iterator it = m_skill.find(skillID);
	if (it != m_skill.end())
		return it->second;
	return 0;
}

// OFFSET: 0x006942ED
// FUNCTION: fn_16552
int CZGuildInfo::IsEnableSkill(unsigned short skillID)
{
	if (g_skillTypeInfoMgr.SearchSkillTypeInfo(skillID) == 0)
		return 0;
	std::map<unsigned short, int>* lower = g_skillTypeInfoMgr.GetLowerSkillTreeInfo(0, skillID);
	if (lower == 0)
		return 0;
	for (std::map<unsigned short, int>::iterator it = lower->begin(); it != lower->end(); ++it)
	{
		if (GetSkillLevel(it->first) < it->second)
			return 0;
	}
	return 1;
}

// OFFSET: 0x0069434F
// FUNCTION: fn_16553
void CZGuildInfo::MapChange(unsigned long id, char* mapName)
{
	PACKET_MAP_CHANGE pkt;
	pkt.cmd = HEADER_ZC_GUILD_MEMBER_MAP_CHANGE;
	pkt.id = id;
	pkt.GDID = m_GDID;
	strcpy(pkt.map, mapName);
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		if ((*it)->status == 1)
			InstanceCCharacterMgr()->SendMsg(NULL, (*it)->AID, CM_SEND_PACKET, 26, (int)&pkt, 0, MSGpar::CVar());
	}
}

// OFFSET: 0x006946C4
// FUNCTION: fn_16557
void CZGuildInfo::NotifyPositionToGuild(unsigned long id, short x, short y, int flag)
{
	PACKET_POSITION pkt;
	pkt.cmd = HEADER_ZC_NOTIFY_POSITION_TO_GUILDM;
	pkt.id = id;
	pkt.x = x;
	pkt.y = y;
	for (std::vector<GUILDMINFO*>::iterator it = m_guildMInfo.begin(); it != m_guildMInfo.end(); ++it)
	{
		if ((*it)->status == 1 && (*it)->AID != id)
			InstanceCCharacterMgr()->SendMsg(NULL, (*it)->AID, CM_NOTIFY_POSITION_GUILD, 10, (int)&pkt, flag, MSGpar::CVar());
	}
}

#pragma pack(push, 1)
struct PACKET_ZC_CHANGE_GUILD  // 0xb47, name ours
{
	short PacketType;
	int GDID;
	int emblemVersion;
	unsigned long AID;
};
struct PACKET_ZC_NOTIFY_GUILD_POSITION_NAME  // 0xafd, name ours; the title follows without its zero
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long AID;
};
#pragma pack(pop)

// 0x6943ce: the players around see the guild and emblem of a player or a castle's flag change (0, 0: no guild)
// OFFSET: 0x006943CE
// FUNCTION: fn_16554
void CZGuildInfo::NotifyEmblem(CCharacter* in_pCharacter, int in_GDID, int in_version)
{
	if (in_pCharacter == NULL)
		return;
	PACKET_ZC_CHANGE_GUILD packet = { 0 };
	packet.PacketType = 0xb47;
	packet.AID = in_pCharacter->GetAccountID();
	packet.GDID = in_GDID;
	packet.emblemVersion = in_version;
	in_pCharacter->MultiCast((char*)&packet, sizeof(packet));
}

// 0x694618: the guild has a new emblem: every member online hears it, and those around each of them
// OFFSET: 0x00694618
// FUNCTION: fn_16556
void CZGuildInfo::NotifyEmblem()
{
	for (GUILDMINFO*& member : m_guildMInfo)
	{
		if (member->status != 1)
			continue;
		PACKET_ZC_CHANGE_GUILD packet = { 0 };
		packet.PacketType = 0xb47;
		packet.AID = member->AID;
		packet.GDID = m_GDID;
		packet.emblemVersion = m_emblemVersion;
		InstanceCCharacterMgr()->SendMsg(NULL, member->AID, CM_SEND_PACKET, sizeof(packet), (int)&packet, 0, MSGpar::CVar());
		CCharacter* ch = InstanceCCharacterMgr()->FindCharacter(member->AID, 0);
		if (ch != NULL)
			ch->MultiCast((char*)&packet, sizeof(packet));
	}
}

namespace
{
// 0x42ccdb: at most the buffer's size, the closing 0 included
// OFFSET: 0x0042CCDB
// FUNCTION: fn_01432
void CopyText(char* out_pText, const int in_Size, const std::string& in_Text)
{
	memcpy_s(out_pText, in_Size, in_Text.c_str(), min(in_Size, static_cast<int>(in_Text.length() + 1)));
}
}

// 0x69442f: the players in the area, the member too, get the title of the member's position; empty without a guild
// OFFSET: 0x0069442F
// FUNCTION: fn_16555
void CZGuildInfo::NotifyPositionName(unsigned long in_AID)
{
	CPC* pc = static_cast<CPC*>(InstanceCCharacterMgr()->FindCharacter(in_AID, 0));
	if (pc == NULL || pc->m_mapRes == NULL)
		return;
	const int GDID = pc->GetGDID();
	std::string title;
	if (GDID > 0)
		title = GetPositionName(GetGuildPosID(pc->GetCharacterID()));
	else
		title = "";
	const unsigned int size = sizeof(PACKET_ZC_NOTIFY_GUILD_POSITION_NAME) + title.size();
	PACKET_ZC_NOTIFY_GUILD_POSITION_NAME* packet = (PACKET_ZC_NOTIFY_GUILD_POSITION_NAME*)_malloca(size);
	if (packet != NULL)
	{
		packet->PacketType = 0xafd;
		packet->PacketLength = (unsigned short)size;
		packet->AID = pc->GetAccountID();
		CopyText((char*)(packet + 1), size - sizeof(PACKET_ZC_NOTIFY_GUILD_POSITION_NAME), title);
		int xPos = 0;
		int yPos = 0;
		NEIGHBORHOOD_SECTION sections = { NULL, NULL, NULL, NULL };
		pc->GetParameterValue(VAR_CURXPOS, xPos);
		pc->GetParameterValue(VAR_CURYPOS, yPos);
		pc->m_mapRes->m_sectionMgr.GetNeighborhoodSections(xPos, yPos, 18, &sections);
		for (unsigned int i = 0; i < 4; ++i)
		{
			std::vector<CCharacter*>* section = sections.section[i];
			if (section == NULL)
				continue;
			for (std::vector<CCharacter*>::iterator it = section->begin(); it != section->end(); ++it)
			{
				CCharacter* other = *it;
				if (other != NULL && other->GetType() == PC_TYPE && pc->IsMyArea(other, 18) == 1)
					static_cast<CPC*>(other)->Send(packet->PacketLength, (const char*)packet);
			}
		}
		_freea(packet);
	}
}
