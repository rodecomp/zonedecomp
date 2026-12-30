// CArlimiMap2 (base build: CArlimiMap2.obj): the quest notice NPCs by map.
#include "ArlimiMap2.h"
#include "QuestEventMgr.h"
#include "StlWipe.h"
#include <new>

using namespace std;

// OFFSET: 0x007381E0
// FUNCTION: fn_20762
CArlimiMap2::CArlimiMap2()
{
	m_index = 0;
}

// OFFSET: 0x0073821F
// FUNCTION: fn_20763
CArlimiMap2::~CArlimiMap2()
{
	for (map<unsigned long, T_ARLIMI_DATA*>::iterator iter = m_arlimiMap.begin(); iter != m_arlimiMap.end(); ++iter)
		delete iter->second;
	m_arlimiMap.clear();
	WipeSecond(m_mapInArlimi);
	m_index = 0;
}

// OFFSET: 0x00738367
// FUNCTION: fn_20766
bool CArlimiMap2::AddArlimiMapFromNpc(int questID, unsigned long npcID, int mapID, int xPos, int yPos)
{
	if (mapID < 1)
		return false;
	if (!g_questEventMgr.IsQuest(questID))
		return false;

	T_MAP_IN_ARLIMI* mapIn;
	map<unsigned long, T_MAP_IN_ARLIMI*>::iterator it = m_mapInArlimi.find(mapID);
	if (it != m_mapInArlimi.end())
	{
		mapIn = it->second;
		if (mapIn == NULL)
			return false;
		for (vector<unsigned long>::iterator index = mapIn->t_npcList.begin(); index != mapIn->t_npcList.end(); ++index)
		{
			map<unsigned long, T_ARLIMI_DATA*>::iterator data = m_arlimiMap.find(*index);
			if (m_arlimiMap.end() == data)
				continue;
			T_ARLIMI_DATA* arlimi = data->second;
			if (arlimi != NULL && arlimi->t_npcID == npcID && arlimi->t_xPos == xPos && arlimi->t_yPos == yPos)
			{
				arlimi->t_questList.push_back(questID);
				return true;
			}
		}
		mapIn->t_npcList.push_back(m_index);
	}
	else
	{
		mapIn = new(std::nothrow) T_MAP_IN_ARLIMI();
		if (mapIn == NULL)
			return false;
		mapIn->t_mapID = mapID;
		mapIn->t_npcList.push_back(m_index);
		m_mapInArlimi.insert(make_pair((unsigned long)mapID, mapIn));
	}

	T_ARLIMI_DATA* data = new(std::nothrow) T_ARLIMI_DATA();
	if (data == NULL)
		return false;
	data->t_npcID = npcID;
	data->t_xPos = xPos;
	data->t_yPos = yPos;
	data->t_questList.push_back(questID);
	m_arlimiMap.insert(make_pair((unsigned long)m_index, data));
	++m_index;
	return true;
}

// OFFSET: 0x00738568
// FUNCTION: fn_20768
const vector<unsigned long>& CArlimiMap2::GetArlimiIndexList(unsigned long mapID)
{
	static vector<unsigned long> zeroList;
	map<unsigned long, T_MAP_IN_ARLIMI*>::iterator it;
	it = m_mapInArlimi.find(mapID);
	if (it == m_mapInArlimi.end() || it->second == NULL)
		return zeroList;
	return it->second->t_npcList;
}

// OFFSET: 0x00738533
// FUNCTION: fn_20767
CArlimiMap2::T_ARLIMI_DATA* CArlimiMap2::GetArlimiData(unsigned int index)
{
	map<unsigned long, T_ARLIMI_DATA*>::iterator it;
	it = m_arlimiMap.find(index);
	if (it != m_arlimiMap.end())
		return it->second;
	return NULL;
}
