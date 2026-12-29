// CQuestEventMgr (base build: QuestEventMgr.obj): the quest missions of QuestMission.txt and the quest drops of the
// monsters. The mission table is read by Initialize through CQuestTFile.
#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "QuestEventMgr.h"
#include "QuestTFile.h"
#include "ThreadText.h"
#include "Path.h"
#include <new>
#include <stdio.h>
#include <string.h>

using namespace std;

extern CPathData g_pathData;

CQuestEventMgr* CQuestEventMgr::m_cpSelf = NULL;

// OFFSET: 0x0070F7A4
// FUNCTION: fn_19694
CQuestEventMgr::CQuestEventMgr()
{
	m_bOK = false;
	if (this->Init())
		m_bOK = true;
}

// FOLDED: fn_00608
bool CQuestEventMgr::Init()
{
	return true;
}

// OFFSET: 0x0070FEFA
// FUNCTION: fn_19709
bool CQuestEventMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(nothrow) CQuestEventMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Initialize())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0070FFB2
// FUNCTION: fn_24747
void CQuestEventMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0070F9B3
// FUNCTION: fn_19702
CQuestEventMgr::~CQuestEventMgr()
{
	Filnalize();
}

// OFFSET: 0x0070FF79
// FUNCTION: fn_19710
void CQuestEventMgr::Filnalize()
{
	for (map<unsigned long, CQuestMission*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second != NULL)
			delete it->second;
	}
	m_map.clear();
}

// OFFSET: 0x0071035E
// FUNCTION: fn_19724
bool CQuestEventMgr::Initialize()
{
	CQuestTFile file;
	string fileName((const char*)g_pathData.SetFileName("QuestMission.txt"));
	if (file.Load(fileName.c_str()) == true && file.BlockCutting() == true)
	{
		if (file.GeneratorSector() == true)
			return true;
		MessageBoxA(NULL, ThreadText(" FileName : %s ", fileName.c_str()), "ERROR", MB_OK);  // 0x7103cb: only for this step
	}
	file.Clear();
	return false;
}

// OFFSET: 0x0071041D
// FUNCTION: fn_19725
bool CQuestEventMgr::ReplaceAllMonsterName()
{
	for (map<unsigned long, CQuestMission*>::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		if (it->second == NULL || !it->second->ReplaceMonsterName())
			return false;
	}
	return true;
}

// OFFSET: 0x0070FDE8
// FUNCTION: fn_19708
bool CQuestEventMgr::AddQuest(unsigned long questID, TQUEST_MISSION* mission)
{
	if (questID < 1 || mission == NULL)
		return false;
	map<unsigned long, CQuestMission*>::iterator it;
	it = m_map.find(questID);
	if (it != m_map.end())
	{
		MessageBoxA(NULL, ThreadText("DUPLICATE QuestMission.txt !!!  QID : %d CQuestMgr::AddQuest()", questID), "ERROR", MB_OK);
		return false;
	}
	CQuestMission* quest = new(nothrow) CQuestMission;
	if (quest == NULL)
	{
		MessageBoxA(NULL, "Memory Alloc Fail!!(q_5)", "ERROR", MB_OK);
		return false;
	}
	if (quest->SetQuest(questID, mission) == 1)
	{
		m_map.insert(make_pair(mission->questID, quest));
		return true;
	}
	MessageBoxA(NULL, ThreadText(" QuestID : %d,Function Name : SetQuest returns -1, It is caused by hunt section in QuestMission.txt ",
		questID), "ERROR", MB_OK);
	delete quest;
	return false;
}

// OFFSET: 0x00710288
// FUNCTION: fn_19720
bool CQuestEventMgr::GetQuest(unsigned long questID, TQUEST_MISSION* mission)
{
	if (questID != 0)
	{
		map<unsigned long, CQuestMission*>::iterator it;
		it = m_map.find(questID);
		if (it != m_map.end() && it->second != NULL)
		{
			it->second->GetQuest(mission);
			return true;
		}
	}
	return false;
}

// OFFSET: 0x007101C3
// FUNCTION: fn_19718
int CQuestEventMgr::GetMobMaxCount(unsigned long questID, unsigned long mobIdent)
{
	if (questID != 0)
	{
		map<unsigned long, CQuestMission*>::iterator it;
		it = m_map.find(questID);
		if (it != m_map.end() && it->second != NULL)
			return it->second->GetMobMaxCount(mobIdent);
	}
	return 0;
}

// OFFSET: 0x007100BB
// FUNCTION: fn_19714
const TDATA_HUNT* CQuestEventMgr::GetHunt(unsigned long questID, __int64 huntIdent)
{
	if (questID == 0)
		return NULL;
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	return it != m_map.end() && it->second != NULL ? it->second->GetHunt(huntIdent) : NULL;
}

// OFFSET: 0x00710100
// FUNCTION: fn_19715
int CQuestEventMgr::GetMaxCountByIdent(unsigned long questID, __int64 huntIdent)
{
	if (questID == 0)
		return 0;
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	return it != m_map.end() && it->second != NULL ? it->second->GetMaxCountByIdent(huntIdent) : 0;
}

// OFFSET: 0x00710145
// FUNCTION: fn_19716
QUEST_HUNT_IDENT CQuestEventMgr::GetMissionIdent(unsigned long questID, unsigned long mobIdent)
{
	if (questID != 0)
	{
		map<unsigned long, CQuestMission*>::iterator it;
		it = m_map.find(questID);
		if (it != m_map.end() && it->second != NULL)
			return it->second->GetMissionIdent(mobIdent);
	}
	return 0;
}

// OFFSET: 0x00710205
// FUNCTION: fn_19719
string CQuestEventMgr::GetMobName(unsigned long questID, unsigned long mobIdent)
{
	if (questID < 1)
		return "";
	map<unsigned long, CQuestMission*>::iterator it;
	it = m_map.find(questID);
	if (it != m_map.end() && it->second != NULL)
		return it->second->GetMobName(mobIdent);
	return "";
}

// OFFSET: 0x007102F6
// FUNCTION: fn_19722
bool CQuestEventMgr::IsFixedTime(unsigned long questID)
{
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return false;
	return it->second->IsFixedTime();
}

// OFFSET: 0x0071007F
// FUNCTION: fn_19713
int CQuestEventMgr::GetFixedPlayTime(unsigned long questID, long startTime)
{
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return 0;
	return it->second->GetFixedPlayTime(startTime);
}

// OFFSET: 0x00710189
// FUNCTION: fn_19717
unsigned long CQuestEventMgr::GetMissionPlayTime(unsigned long questID)
{
	map<unsigned long, CQuestMission*>::iterator it;
	it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return 0;
	return it->second->GetMissionPlayTime();
}

// OFFSET: 0x00710334
// FUNCTION: fn_19723
bool CQuestEventMgr::IsQuest(unsigned long questID)
{
	return m_map.end() != m_map.find(questID);
}

// OFFSET: 0x0070FACE
// FUNCTION: fn_19706
bool CQuestEventMgr::AddDropItem(int mobID, unsigned long questID, ITEMID itid, int random)
{
	map<int, map<unsigned long, CDropItem> >::iterator it;
	it = m_mapDropItem.find(mobID);
	if (it != m_mapDropItem.end())
	{
		map<unsigned long, CDropItem>& drops = it->second;
		if (drops.find(questID) != drops.end())
		{
			char buf[512] = { 0 };
			wsprintfA(buf, "Duplicate QUEST ID(%d)", questID);
			MessageBoxA(NULL, buf, "ERROR", MB_OK);
			return false;
		}
		return drops.insert(map<unsigned long, CDropItem>::value_type(questID, CDropItem(itid, random))).second;
	}

	pair<map<int, map<unsigned long, CDropItem> >::iterator, bool> ret =
		m_mapDropItem.insert(map<int, map<unsigned long, CDropItem> >::value_type(mobID, map<unsigned long, CDropItem>()));
	if (ret.second == true)
		return ret.first->second.insert(map<unsigned long, CDropItem>::value_type(questID, CDropItem(itid, random))).second;
	return false;
}

// OFFSET: 0x007102CC
// FUNCTION: fn_19721
bool CQuestEventMgr::IsDropItemMonster(int mobID)
{
	return m_mapDropItem.find(mobID) != m_mapDropItem.end();
}
// OFFSET: 0x0070FCFB
// FUNCTION: fn_19707
bool CQuestEventMgr::AddDropItemMonsterAll(unsigned long questID, ITEMID itid, int random)
{
	if (m_mapDropItemAllMonster.find(questID) != m_mapDropItemAllMonster.end())
	{
		char buf[512] = { 0 };
		wsprintfA(buf, "Duplicate QUEST ID(%d) with All Monster", questID);
		MessageBoxA(NULL, buf, "ERROR", MB_OK);
		return false;
	}
	m_mapDropItemAllMonster.insert(map<unsigned long, CDropItem>::value_type(questID, CDropItem(itid, random)));
	return true;
}

// OFFSET: 0x00710699
// FUNCTION: fn_19734
bool CQuestEventMgr::IsDropItemAllMonster(unsigned long questID)
{
	return m_mapDropItemAllMonster.find(questID) != m_mapDropItemAllMonster.end();
}

// OFFSET: 0x00710036
// FUNCTION: fn_19712
std::tr1::tuple<bool, int, ITEMID> CQuestEventMgr::FindDropItemAllMonster(unsigned long questID)
{
	map<unsigned long, CDropItem>::iterator drop = m_mapDropItemAllMonster.find(questID);
	if (drop != m_mapDropItemAllMonster.end())
		return std::tr1::tuple<bool, int, ITEMID>(true, drop->second.m_nRandom, drop->second.m_ITID);
	return std::tr1::tuple<bool, int, ITEMID>(false, 0, 0);
}
// OFFSET: 0x0070FFCA
// FUNCTION: fn_19711
std::tr1::tuple<bool, int, ITEMID> CQuestEventMgr::FindDropItem(int mobID, unsigned long questID)
{
	map<int, map<unsigned long, CDropItem> >::iterator it;
	it = m_mapDropItem.find(mobID);
	if (it != m_mapDropItem.end())
	{
		const map<unsigned long, CDropItem>& drops = it->second;
		map<unsigned long, CDropItem>::const_iterator drop = drops.find(questID);
		if (drop != drops.end())
			return std::tr1::tuple<bool, int, ITEMID>(true, drop->second.m_nRandom, drop->second.m_ITID);
	}
	return std::tr1::tuple<bool, int, ITEMID>(false, 0, 0);
}
