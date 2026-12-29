// CZGuildMgr: the zone's guilds (ZGuildMgr.cpp). Written from the older ZoneProcess decompilation and fixed against the
// base build's cut: no Trace calls, the guild emblem download is GuildStuff::OnIZ_GET_GUILD_EMBLEM_IMG (a local
// static folder, snprintf for the names), the guilds' packets go to the dispatcher in CZGuildInfo.
#include "AegisChanges.h"
#include "stdafx.h"
#include "ZGuildMgr.h"
#include "CharacterMgr.h"
#include "MapResMgr.h"
#include "ZoneEnums.h"
#include "ExpParameter.h"
#include <io.h>
#include <direct.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <list>
#include <string>

#pragma pack(push, 1)
struct PACKET_IZ_GET_GUILD_EMBLEM_IMG
{
	short PacketType;
	unsigned short PacketLength;
	unsigned long GDID;
	unsigned long AID;
	short Version;
	char Img[1];
};
struct PACKET_ZC_GUILD_EMBLEM_IMG
{
	short PacketType;
	short PacketLength;
	unsigned long GDID;
	int Version;
};
#pragma pack(pop)

namespace GuildStuff
{
std::string GetMyCurrentDirectory()
{
	char buffer[260] = { 0 };
	GetCurrentDirectoryA(260, buffer);
	return buffer;
}

std::list<std::string> GetFileNameList(const char* in_Dir, const char* in_Pattern)
{
	std::string path = std::string(in_Dir) + std::string("\\") + std::string(in_Pattern);
	std::list<std::string> files;
	WIN32_FIND_DATAA fd = { 0 };
	HANDLE h = FindFirstFileA(path.c_str(), &fd);
	if (h == INVALID_HANDLE_VALUE)
		return files;

	static std::string cur0 = ".";
	static std::string cur1 = "..";
	do
	{
		if (cur0.compare(fd.cFileName) != 0 && cur1.compare(fd.cFileName) != 0)
			files.push_back(fd.cFileName);
	} while (FindNextFileA(h, &fd));
	FindClose(h);
	return files;
}

}



#pragma pack(push, 1)
struct PACKET_ZI_ADD_EXP
{
	short PacketType;
	unsigned long GDID;
	unsigned long AID;
	int exp;
};
struct PACKET_ZI_GUILD_CHANGEOWNER_AGIT
{
	short PacketType;
	unsigned long oldGDID;
	unsigned long newGDID;
	char mapName[16];
};
#pragma pack(pop)

// OFFSET: 0x00694DFB
// FUNCTION: fn_16566
CZGuildMgr::CZGuildMgr()
	: CRecycleObjMgr<CZGuildInfo>(25000)
{
	m_MaxGuildCounter = 0;
}

// OFFSET: 0x00694EF9
// FUNCTION: fn_16568
CZGuildMgr::~CZGuildMgr()
{
	m_guildInfo.clear();
}

// OFFSET: 0x006951D2
// FUNCTION: fn_16579
void CZGuildMgr::Init(int count)
{
	if (count < 25000)
		count = 25000;
	m_MaxGuildCounter = count;
}

// OFFSET: 0x006951A4
// FUNCTION: fn_16577
unsigned long CZGuildMgr::GetFreeSize()
{
	return GetUsedSize();
}

CGuild* CZGuildMgr::AllocGuild()
{
	return Alloc();
}

// OFFSET: 0x00695114
// FUNCTION: fn_16576
void CZGuildMgr::FreeGuild(CGuild* guild, int force)
{
	unsigned long gdid = guild->GetGDID();
	std::set<unsigned long>::iterator it = m_set.find(gdid);
	if (it != m_set.end())
	{
		if (force == 0)
			return;
		m_set.erase(it);
		InstanceCMapResMgr()->OnDisoranizeGuild(gdid);
	}
	guild->ClearAll();
	Free(static_cast<CZGuildInfo*>(guild));
	std::map<DWORD, CGuild*>::iterator g;
	g = m_guildInfo.find(gdid);  // base: keyed by the GDID (-0x4), not the pointer
	if (g != m_guildInfo.end())
		m_guildInfo.erase(g);
}

// OFFSET: 0x0069532E
// FUNCTION: fn_16583
void CZGuildMgr::SendPacket(unsigned long GDID, short cmd, int size, const char* packet)
{
	CGuild* guild = SearchGuild(GDID);
	if (guild)
		static_cast<CZGuildInfo*>(guild)->m_packetDispatcher.DispatchPacket(GDID, cmd, (unsigned short)size,
			(char*)packet);
}

// OFFSET: 0x0069520B
// FUNCTION: fn_16581
void CZGuildMgr::MakeGuild(unsigned long GDID, GUILDINFO* info)
{
	CGuild* guild = SearchGuild(GDID);
	if (!guild)
	{
		guild = Alloc();
		if (guild)
		{
			guild->Init();
			guild->m_GDID = GDID;
			guild->SetGuildInfo(info);
			AddGuild(guild);
		}
	}
	else
	{
		guild->ClearAll();
		guild->Init();
		guild->m_GDID = GDID;
		guild->SetGuildInfo(info);
	}
}

// OFFSET: 0x00694FF9
// FUNCTION: fn_16573
void CZGuildMgr::AddGuildExp(unsigned long GDID, unsigned long AID, int exp)
{
	if (exp != 0)
	{
		PACKET_ZI_ADD_EXP packet;
		packet.PacketType = HEADER_ZI_ADD_EXP;
		packet.exp = exp;
		packet.GDID = GDID;
		packet.AID = AID;
		InstanceCCharacterMgr()->SendToIServer(sizeof(packet), (char*)&packet);
	}
}

// OFFSET: 0x00694FD8
// FUNCTION: fn_16572
void CZGuildMgr::AddAgitGuild(unsigned long GDID)
{
	m_set.insert(GDID);
}

// OFFSET: 0x00695270
// FUNCTION: fn_16582
void CZGuildMgr::OnChangeAgitGuild(const char* mapName, unsigned long oldGDID, unsigned long newGDID)
{
	if (oldGDID != 0)
	{
		std::set<unsigned long>::iterator it = m_set.find(oldGDID);
		if (it != m_set.end())
			m_set.erase(it);
	}
	if (newGDID != 0)
		AddAgitGuild(newGDID);
	PACKET_ZI_GUILD_CHANGEOWNER_AGIT packet;
	packet.PacketType = HEADER_ZI_GUILD_CHANGEOWNER_AGIT;
	packet.oldGDID = oldGDID;
	packet.newGDID = newGDID;
	memcpy_s(packet.mapName, sizeof(packet.mapName), mapName, sizeof(packet.mapName));
	InstanceCCharacterMgr()->SendToIServer(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x006951AB
// FUNCTION: fn_16578
int CZGuildMgr::GetGuildSkillLevel(unsigned long GDID, unsigned short skill)
{
	if (GDID != 0)
	{
		CGuild* guild = SearchGuild(GDID);
		if (guild)
			return static_cast<CZGuildInfo*>(guild)->GetSkillLevel(skill);
	}
	return 0;
}


int CZGuildMgr::isAgitGuild(unsigned long GDID)
{
	std::set<unsigned long>::iterator it = m_set.find(GDID);
	if (it != m_set.end())
		return 1;
	return 0;
}

// OFFSET: 0x006951E8
// FUNCTION: fn_16580
int CZGuildMgr::JoinInsertGID(unsigned long GDID, unsigned long joinGID)
{
	CGuild* guild = SearchGuild(GDID);
	if (guild)
	{
		static_cast<CZGuildInfo*>(guild)->m_JoinGID = joinGID;
		return 1;
	}
	return 0;
}

int CZGuildMgr::JoinChkeckGID(unsigned long GDID, unsigned long joinGID)
{
	CGuild* guild = SearchGuild(GDID);
	if (guild)
	{
		if (joinGID == static_cast<CZGuildInfo*>(guild)->GetJoinGID())
			return 1;
	}
	return 0;
}

