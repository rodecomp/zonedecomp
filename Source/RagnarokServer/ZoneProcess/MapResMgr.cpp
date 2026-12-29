// CMapResMgr (base build: MapResMgr.obj; log line numbers from the base build). See MapResMgr.h.
#include "AegisChanges.h"
#include "GameNames.h"
#include "stdafx.h"
#include "MapResMgr.h"
#include "MapRes.h"
#include "AgitMapRes.h"
#include "BattleFieldMapRes.h"
#include "AgitDB.h"
#include "CharacterMgr.h"
#include "Character.h"
#include "MapTypePropertyMgr.h"
#include "Path.h"
#include "CMapInfoMgr.h"
#include "NCriticalErrorLog.h"
#include "ZoneEnums.h"
#include "PartyBookingPacket.h"
#include <mmsystem.h>
#include <new>
#include <stdio.h>
#include <string.h>

#define g_characterMgr (*InstanceCCharacterMgr())

extern CPathData g_pathData;
// g_mapResMgr: ZoneProcess2nd.cpp (its dynamic initializer is there in the base build)

CMapResMgr* CMapResMgr::m_cpSelf = NULL;

namespace
{
// The packet that tells the clients of a map about a changed tile (PACKET_ZC_UPDATE_MAPINFO, 0x192).
#pragma pack(push, 1)
struct AegisUpdateTilePacket
{
	short PacketType;
	short x;
	short y;
	short type;
	char mapName[16];
};
#pragma pack(pop)
}

#include "StlWipe.h"

CMapResMgr::CMapResMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0069B13F
// FUNCTION: fn_16810
CMapResMgr::~CMapResMgr()
{
	// ASB6 0x60fb5d has the loop in line
	WipeSecond(m_map);
}

// OFFSET: 0x0069B1E5
// FUNCTION: fn_16812
bool CMapResMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CMapResMgr();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0069B269
// FUNCTION: fn_16814
void CMapResMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0069B348
// FUNCTION: fn_16818
std::pair<bool, std::string> CMapResMgr::Init(int in_ZSID)
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 79, "my ZSID = %d", in_ZSID);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 80, "map loading start...");
	std::vector<int> ids = CMapInfoMgr::GetObj()->GetMapIDList();
	for (std::vector<int>::const_iterator it = ids.begin(); it != ids.end(); ++it)
	{
		const int mapID = *it;
		const std::pair<bool, CMapInfo>& info = CMapInfoMgr::GetObj()->GetMapInfo(mapID);
		if (!info.first)
		{
			char buf[0x104] = { 0 };
			_snprintf_s(buf, sizeof(buf), _TRUNCATE, "can't find map(mapid = %d)", mapID);
			return std::make_pair(false, buf);
		}
		if (info.second.ZSID != in_ZSID)
			continue;
		CMapTypeProperty& prop = CMapTypePropertyMgr::GetObj()->GetProperty(info.second.type);
		CMapRes* map;
		if (prop.IsItPossible(0x20))
			map = new (std::nothrow) CAgitMapRes(info.second.type);
		else if (prop.IsItPossible(0x13))
			map = new (std::nothrow) CBattleFieldMapRes(info.second.type);
		else
			map = new (std::nothrow) CMapRes(info.second.type);
		if (!map)
			return std::make_pair(false, "mapres memory allocation error");
		if (prop.IsItPossible(0x11) && !map->AllocMapPropertyCountPK())
			return std::make_pair(false, "Can't Init MAPPROPERTY_COUNT_PK");
		if (map->Load(info.second.Name, info.second.MapID, info.second.type))
		{
			map->m_sectionMgr.Init(map->GetName(), map->GetWidth(), map->GetHeight(), 40, map);
			m_map[static_cast<const std::string&>(map->GetName())] = map;
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 121, "map loading %s ...ok", map->GetName());
		}
		else
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 125, "map loading %s ...fail", info.second.Name);
			delete map;
			char buf[0x104] = { 0 };
			_snprintf_s(buf, sizeof(buf), _TRUNCATE, "map loading %s ...fail", info.second.Name);
			MessageBoxA(0, buf, "MapLoad", 0);
		}
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 134, "map loading end...");
	std::pair<bool, std::vector<AGIT_DBINFO> > agits = InstanceCAgitDB()->Get();
	if (!agits.first)
		return std::make_pair(false, "check Agit DB table");
	for (std::vector<AGIT_DBINFO>::iterator it = agits.second.begin(); it != agits.second.end(); ++it)
	{
		AGIT_DBINFO& info = *it;
		if (info.mapName[0] == 0 || info.agitName[0] == 0)
			return std::make_pair(false, "AgitDB mapName or agitName invalid.");
		CMapRes* map = GetMapRes(info.mapName);
		if (map && map->IsAgit() == true)
			static_cast<CAgitMapRes*>(map)->InitAgit(info);
		CAgitMapRes::InsertTable(info.mapName, info.guildID, info.agitName);
	}
	m_timer.Init(timeGetTime(), 2000);
	LoadBattleFieldMapInfo();
	return std::make_pair(true, "good");
}

// OFFSET: 0x0069B281
// FUNCTION: fn_16815
CMapRes* CMapResMgr::GetFirstMap()
{
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (!it->second->isInstantMap())
			return it->second;
	}
	return 0;
}

// OFFSET: 0x0069B2BB
// FUNCTION: fn_16816
CMapRes* CMapResMgr::GetMapRes(const char* in_MapName)
{
	std::map<std::string, CMapRes*>::iterator it = m_map.find(in_MapName);
	if (it != m_map.end())
		return it->second;
	return NULL;
}

// OFFSET: 0x0069BDA2
// FUNCTION: fn_16828
int CMapResMgr::UpdateTileInfo(CMapRes* in_pMapRes, int in_x, int in_y, int in_Type, unsigned long in_Par)
{
	if (in_pMapRes)
	{
		AegisUpdateTilePacket packet;
		packet.PacketType = HEADER_ZC_UPDATE_MAPINFO;
		memcpy_s(packet.mapName, sizeof(packet.mapName), in_pMapRes->GetName(), sizeof(packet.mapName));
		packet.x = (short)in_x;
		packet.y = (short)in_y;
		packet.type = (short)in_Type;
		if (in_Par)
		{
			CCharacter* const receiver = g_characterMgr.FindCharacter(in_Par, 0);
			if (receiver != NULL)
				receiver->Send(sizeof(packet), (const char*)&packet);
		}
		g_characterMgr.Multicast(in_pMapRes, in_x, in_y, sizeof(packet), (char*)&packet, 18);
		return in_pMapRes->UpdateTileInfo(in_x, in_y, in_Type);
	}
	return 0;
}

// OFFSET: 0x0069BE4E
// FUNCTION: fn_16829
bool CMapResMgr::UpdateWinPoint(CMapRes* mapRes, unsigned int AID, int winPoint)
{
	if (!mapRes)
		return false;
	return mapRes->UpdateWinPoint(AID, winPoint);
}

// OFFSET: 0x0069B24F
// FUNCTION: fn_16813
bool CMapResMgr::DeleteWinPoint(CMapRes* mapRes, unsigned long AID)
{
	if (!mapRes)
		return false;
	return mapRes->DeleteWinPoint(AID);
}

// OFFSET: 0x0069B30C
// FUNCTION: fn_16817
int CMapResMgr::GetTotalSectionSize()
{
	int total = 0;
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
		total += it->second->GetTotalSectionSize();
	return total;
}

// OFFSET: 0x0069BD3B
// FUNCTION: fn_16827
void CMapResMgr::Process()
{
	if (m_timer.CheckTimeout(timeGetTime()))
	{
		for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
			it->second->OnTimer();
	}
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
		it->second->Process();
}

// OFFSET: 0x0069BC38
// FUNCTION: fn_16825
void CMapResMgr::OnDisoranizeGuild(unsigned long GDID)
{
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second->IsAgit())
		{
			CAgitMapRes* agit = static_cast<CAgitMapRes*>(it->second);
			if (GDID == agit->GetGDID())
			{
				agit->SetProperty(8, 0);
			}
		}
	}
}

// OFFSET: 0x0069BB3C
// FUNCTION: fn_16822
void CMapResMgr::OnChangeEmblem(unsigned long GDID, short version)
{
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second->IsAgit())
		{
			CAgitMapRes* agit = static_cast<CAgitMapRes*>(it->second);
			if (GDID == agit->GetGDID())
			{
				agit->SetProperty(0xe, version);
				return;
			}
		}
	}
}

// OFFSET: 0x0069BBE3
// FUNCTION: fn_16824
void CMapResMgr::OnDeleteRelated(unsigned long GDID, unsigned long relatedGDID)
{
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second->IsAgit())
		{
			CAgitMapRes* agit = static_cast<CAgitMapRes*>(it->second);
			if (GDID == agit->GetGDID())
			{
				agit->Method(3, relatedGDID, 0);
				return;
			}
		}
	}
}

// OFFSET: 0x0069BB91
// FUNCTION: fn_16823
void CMapResMgr::OnChangeGDForce(unsigned long GDID)
{
	for (std::map<std::string, CMapRes*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second->IsAgit())
		{
			CAgitMapRes* agit = static_cast<CAgitMapRes*>(it->second);
			if (GDID == agit->GetGDID())
				agit->Method(4, 0, 0);
		}
	}
}

// OFFSET: 0x0069B876
// FUNCTION: fn_16819
__declspec(noinline) bool CMapResMgr::InstantMapAdd(CMapRes* const in_pMapRes)
{
	return m_map.insert(std::map<std::string, CMapRes*>::value_type(in_pMapRes->m_mapName, in_pMapRes)).second;
}

// OFFSET: 0x0069BC88
// FUNCTION: fn_16826
void CMapResMgr::OutputAll() const
{
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 550, "[MD] mapres list start");
	for (std::map<std::string, CMapRes*>::const_iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		std::string name = it->first;
		CMapRes* mapRes = it->second;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 555, "[MD] %s : 0x%08X", name.c_str(), (unsigned int)mapRes);
	}
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\mapresmgr.cpp", 557, "[MD] mapres list end");
}

// OFFSET: 0x0069B8CD
// FUNCTION: fn_16820
__declspec(noinline) void CMapResMgr::InstantMapRemove(CMapRes* const in_pMapRes)
{
	if (!in_pMapRes)
		return;
	std::map<std::string, CMapRes*>::iterator it = m_map.find(in_pMapRes->m_mapName);
	if (it != m_map.end())
		m_map.erase(it);
}

// OFFSET: 0x0069B92B
// FUNCTION: fn_16821
bool CMapResMgr::LoadBattleFieldMapInfo()
{
	FILE* fp = fopen(g_pathData.SetFileName("BattleFieldMapInfo.scp"), "r");
	if (!fp)
		return true;
	bool ret = true;
	char line[0x400] = "";
	char buf[0x400] = "";
	CMapRes* curMap = NULL;
	while (!feof(fp))
	{
		memset(line, 0, sizeof(line));
		if (fgets(line, sizeof(line), fp) == NULL)
			break;
		char* tok = strtok(line, " \t\n");
		if (tok == NULL || strstr(tok, "//") != NULL)
			continue;
		if (strcmp(tok, "MAP") == 0)
		{
			if (curMap != NULL)
			{
				sprintf_s(buf, sizeof(buf), "CMapResMgr::LoadBattleFieldMapInfo, Not Match {, }, %s", curMap->GetName());
				MessageBoxA(NULL, buf, "", MB_OK);
				ret = false;
				break;
			}
			char* name = strtok(NULL, " \t\n");
			if (name == NULL)
			{
				sprintf_s(buf, sizeof(buf), "CMapResMgr::LoadBattleFieldMapInfo, Can't Find Map, %s", tok);
				MessageBoxA(NULL, buf, "", MB_OK);
				ret = false;
				break;
			}
			curMap = GetMapRes(strcat(name, ".gat"));
			if (curMap != NULL && curMap->m_mapType != MAPTYPE_BATTLEFIELD)
			{
				sprintf_s(buf, sizeof(buf), "CMapResMgr::LoadBattleFieldMapInfo, Not BattleFieldMapType, %s", name);
				MessageBoxA(NULL, buf, "", MB_OK);
				ret = false;
				break;
			}
		}
		else if (strstr(tok, "{") != NULL)
		{
			continue;
		}
		else if (strstr(tok, "}") != NULL)
		{
			curMap = NULL;
		}
		else if (curMap != NULL)
		{
			char* value = strtok(NULL, " \t\n");
			if (value == NULL)
			{
				sprintf_s(buf, sizeof(buf), "CMapResMgr::LoadBattleFieldMapInfo, No Value, %s", tok);
				MessageBoxA(NULL, buf, "", MB_OK);
				ret = false;
				break;
			}
			static_cast<CBattleFieldMapRes*>(curMap)->SetBattleFieldMapInfo(tok, value);
		}
	}
	fclose(fp);
	return ret;
}

