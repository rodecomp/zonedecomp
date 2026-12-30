#include "MonParameterMgr.h"  // first: ODBC.h before windows.h
#include "QuestEventMgr.h"
#include "QuestTFile.h"
#include "ThreadText.h"
#include "Path.h"
#include <new>
#include <stdio.h>
#include <string.h>

using namespace std;

typedef std::map<unsigned long, CQuestMgr::CDropItem> CDropItemMap;
typedef std::pair<int const, CDropItemMap> CDropItemPair;
typedef std::_Tmap_traits<int, CDropItemMap, std::less<int>, std::allocator<CDropItemPair>, false> CDropItemTraits;
typedef std::_Tree_node<CDropItemPair, void*> CDropItemNode;
typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<CDropItemPair> > > CDropItemIterator;
typedef std::pair<unsigned long const, CQuestMgr::CDropItem> CDropItemInnerPair;
typedef std::_Tmap_traits<unsigned long, CQuestMgr::CDropItem, std::less<unsigned long>,
	std::allocator<CDropItemInnerPair>, false> CDropItemInnerTraits;

// OFFSET: 0x0070F229
// FUNCTION: fn_19683
template CDropItemNode* std::_Tree_comp_alloc<CDropItemTraits>::_Buynode(CDropItemPair&&);

// OFFSET: 0x0070F2C9
// FUNCTION: fn_19685
template CDropItemIterator std::_Tree<CDropItemTraits>::_Insert_at(bool, CDropItemNode*, CDropItemPair&&, std::_Not_a_node_tag);

// OFFSET: 0x0070F50D
// FUNCTION: fn_19687
template std::pair<CDropItemIterator, bool> std::_Tree<CDropItemTraits>::_Insert_nohint(bool, CDropItemPair&&, std::_Not_a_node_tag);

// OFFSET: 0x0070F67C
// FUNCTION: fn_19689
template std::_Tree<CDropItemInnerTraits>::_Tree(std::_Tree<CDropItemInnerTraits>&&);

// OFFSET: 0x0070F71A
// FUNCTION: fn_19692
template CDropItemPair::pair(CDropItemPair&&);

extern CPathData g_pathData;

// GLOBAL: gl_00152
CQuestMgr* CQuestMgr::m_cpSelf = NULL;

// OFFSET: 0x0070F9AC
// FUNCTION: fn_19701
inline CQuestMgr::CDropItem::~CDropItem()
{
}

// OFFSET: 0x0070F7A4
// FUNCTION: fn_19694
CQuestMgr::CQuestMgr()
{
	m_bOK = false;
	if (this->Init())
		m_bOK = true;
}

// FOLDED: fn_00608
bool CQuestMgr::Init()
{
	return true;
}

// OFFSET: 0x0070FEFA
// FUNCTION: fn_19709
bool CQuestMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(nothrow) CQuestMgr;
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
void CQuestMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0070F9B3
// FUNCTION: fn_19702
CQuestMgr::~CQuestMgr()
{
	Filnalize();
}

// OFFSET: 0x0070FF79
// FUNCTION: fn_19710
void CQuestMgr::Filnalize()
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
bool CQuestMgr::Initialize()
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
bool CQuestMgr::ReplaceAllMonsterName()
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
bool CQuestMgr::AddQuest(unsigned long questID, TQUEST_MISSION* mission)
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
bool CQuestMgr::GetQuest(unsigned long questID, TQUEST_MISSION* mission)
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
int CQuestMgr::GetMobMaxCount(unsigned long questID, unsigned long mobIdent)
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
const TDATA_HUNT* CQuestMgr::GetHunt(unsigned long questID, __int64 huntIdent)
{
	if (questID == 0)
		return NULL;
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	return it != m_map.end() && it->second != NULL ? it->second->GetHunt(huntIdent) : NULL;
}

// OFFSET: 0x00710100
// FUNCTION: fn_19715
int CQuestMgr::GetMaxCountByIdent(unsigned long questID, __int64 huntIdent)
{
	if (questID == 0)
		return 0;
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	return it != m_map.end() && it->second != NULL ? it->second->GetMaxCountByIdent(huntIdent) : 0;
}

// OFFSET: 0x00710145
// FUNCTION: fn_19716
QUEST_HUNT_IDENT CQuestMgr::GetMissionIdent(unsigned long questID, unsigned long mobIdent)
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
string CQuestMgr::GetMobName(unsigned long questID, unsigned long mobIdent)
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
bool CQuestMgr::IsFixedTime(unsigned long questID)
{
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return false;
	return it->second->IsFixedTime();
}

// OFFSET: 0x0071007F
// FUNCTION: fn_19713
int CQuestMgr::GetFixedPlayTime(unsigned long questID, long startTime)
{
	map<unsigned long, CQuestMission*>::iterator it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return 0;
	return it->second->GetFixedPlayTime(startTime);
}

// OFFSET: 0x00710189
// FUNCTION: fn_19717
unsigned long CQuestMgr::GetMissionPlayTime(unsigned long questID)
{
	map<unsigned long, CQuestMission*>::iterator it;
	it = m_map.find(questID);
	if (it == m_map.end() || it->second == NULL)
		return 0;
	return it->second->GetMissionPlayTime();
}

// OFFSET: 0x00710334
// FUNCTION: fn_19723
bool CQuestMgr::IsQuest(unsigned long questID)
{
	return m_map.end() != m_map.find(questID);
}

// OFFSET: 0x0070FACE
// FUNCTION: fn_19706
bool CQuestMgr::AddDropItem(int mobID, unsigned long questID, ITEMID itid, int random)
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
bool CQuestMgr::IsDropItemMonster(int mobID)
{
	return m_mapDropItem.find(mobID) != m_mapDropItem.end();
}
// OFFSET: 0x0070FCFB
// FUNCTION: fn_19707
bool CQuestMgr::AddDropItemMonsterAll(unsigned long questID, ITEMID itid, int random)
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
bool CQuestMgr::IsDropItemAllMonster(unsigned long questID)
{
	return m_mapDropItemAllMonster.find(questID) != m_mapDropItemAllMonster.end();
}

// OFFSET: 0x00710036
// FUNCTION: fn_19712
std::tr1::tuple<bool, int, ITEMID> CQuestMgr::FindDropItemAllMonster(unsigned long questID)
{
	map<unsigned long, CDropItem>::iterator drop = m_mapDropItemAllMonster.find(questID);
	if (drop != m_mapDropItemAllMonster.end())
		return std::tr1::tuple<bool, int, ITEMID>(true, drop->second.m_nRandom, drop->second.m_ITID);
	return std::tr1::tuple<bool, int, ITEMID>(false, 0, 0);
}
// OFFSET: 0x0070FFCA
// FUNCTION: fn_19711
std::tr1::tuple<bool, int, ITEMID> CQuestMgr::FindDropItem(int mobID, unsigned long questID)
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
