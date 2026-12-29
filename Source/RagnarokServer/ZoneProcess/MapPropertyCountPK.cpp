// CMapPropertyCountPK: a PvP map's win point ranking. Parameter names are ours.
#include "../shared/AegisChanges.h"
#include "ZoneEnums.h"
#include "ZoneEnums.h"
#include "MapPropertyCountPK.h"
#include "CharacterMgr.h"
#include <algorithm>

// OFFSET: 0x0069D00C
// FUNCTION: fn_16881
CMapPropertyCountPK::CMapPropertyCountPK()
{
	m_winpointPool.Init(256);
}

// OFFSET: 0x0069D063
// FUNCTION: fn_16882
CMapPropertyCountPK::~CMapPropertyCountPK()
{
	Reset();
}

// OFFSET: 0x0069D2B4
// FUNCTION: fn_16888
void CMapPropertyCountPK::Reset()
{
	ClearWinpoint();
}

// OFFSET: 0x0069D36C
// FUNCTION: fn_16890
std::list<WINPOINT*>::iterator CMapPropertyCountPK::UpperBound(int winpoint)
{
	// the list is sorted by win points, the highest first
	int count = (int)m_list.size();
	std::list<WINPOINT*>::iterator first = m_list.begin();
	while (count > 0)
	{
		int half = count / 2;
		std::list<WINPOINT*>::iterator mid = first;
		std::advance(mid, half);
		if ((*mid)->winpoint > winpoint)
		{
			first = ++mid;
			count -= half + 1;
		}
		else
			count = half;
	}
	return first;
}

// OFFSET: 0x0069D21C
// FUNCTION: fn_16886
void CMapPropertyCountPK::DeleteFromList(WINPOINT* point)
{
	std::list<WINPOINT*>::iterator iter = UpperBound(point->winpoint);
	for (; (*iter)->AID != point->AID; ++iter)
		;
	m_list.erase(iter);
}

// OFFSET: 0x0069D2B9
// FUNCTION: fn_16889
bool CMapPropertyCountPK::UpdateWinPoint(unsigned long AID, int winpoint)
{
	WINPOINT* point;
	std::map<unsigned long, WINPOINT*>::iterator iter = m_map.find(AID);
	if (iter != m_map.end())
	{
		point = iter->second;
		DeleteFromList(point);
	}
	else
	{
		if (m_map.size() >= 256)
			return false;
		point = m_winpointPool.Alloc();
		if (point == NULL)
			return false;
		point->AID = AID;
		m_map.insert(std::make_pair(AID, point));
	}
	point->winpoint = winpoint;
	std::list<WINPOINT*>::iterator pos = UpperBound(winpoint - 1);
	m_list.insert(pos, point);
	BroadCastRankingInfo();
	return true;
}

// OFFSET: 0x0069D0FA
// FUNCTION: fn_16884
void CMapPropertyCountPK::BroadCastRankingInfo()
{
	int size = m_list.size();
	int prevWinpoint = -1;
	unsigned long rank = 0;
	int count = 1;
	std::list<WINPOINT*>::iterator iter = m_list.begin();
	while (iter != m_list.end())
	{
		int winpoint = (*iter)->winpoint;
		if (prevWinpoint != winpoint)
		{
			rank += count;
			count = 1;
			prevWinpoint = winpoint;
		}
		else if (rank == 1)
			rank = 2;
		else
			++count;
		if (InstanceCCharacterMgr()->SendMsg(NULL, (*iter)->AID, CM_RANKINGINFO, rank, size, 0, MSGpar::CVar()) == 0)
		{
			++iter;
		}
		else
		{
			std::map<unsigned long, WINPOINT*>::iterator found = m_map.find((*iter)->AID);
			if (found == m_map.end())
			{
				++iter;
				continue;
			}
			m_winpointPool.Free(found->second);
			m_map.erase(found);
			iter = m_list.erase(iter);
		}
	}
}

// OFFSET: 0x0069D255
// FUNCTION: fn_16887
bool CMapPropertyCountPK::DeleteWinPoint(unsigned long AID)
{
	std::map<unsigned long, WINPOINT*>::iterator iter = m_map.find(AID);
	if (iter == m_map.end())
		return false;
	WINPOINT* point = iter->second;
	DeleteFromList(point);
	m_map.erase(iter);
	m_winpointPool.Free(point);
	BroadCastRankingInfo();
	return true;
}

// OFFSET: 0x0069D1D7
// FUNCTION: fn_16885
void CMapPropertyCountPK::ClearWinpoint()
{
	for (std::map<unsigned long, WINPOINT*>::iterator iter = m_map.begin(); iter != m_map.end(); ++iter)
		m_winpointPool.Free(iter->second);
	m_map.clear();
	m_list.clear();
}

