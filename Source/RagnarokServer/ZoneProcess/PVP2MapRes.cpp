// CPVP2MapRes: a PvP map with a ranking of its players by their points. Gravity's 2005 zone makes this map type; the 2013 zone's PDB
// still declares every member of it (src/aegis/dataonly/PVP2MapRes.cpp).
#include "AegisChanges.h"
#include <string>
#include <windows.h>
#include <list>
#include <algorithm>
#include <map>
#include "PVP2MapRes.h"
#include "CharacterMgr.h"
#include "ZoneEnums.h"

CPVP2MapRes::CPVP2MapRes(const int in_mapType) : CMapRes(in_mapType)
{
	m_winpointPool.Init(256);
}

CPVP2MapRes::~CPVP2MapRes()
{
	Reset();
}

void CPVP2MapRes::Reset()
{
	CMapRes::Reset();
	ClearWinpoint();
}

std::list<WINPOINT *>::iterator CPVP2MapRes::UpperBound(int point)
{
	std::list<WINPOINT *>::iterator first = m_list.begin();
	int n = m_list.size();
	while (n > 0) {
		int half = n / 2;
		std::list<WINPOINT *>::iterator mid = first;
		std::advance(mid, half);
		if ((*mid)->winpoint > point) {
			first = ++mid;
			n = n - half - 1;
		} else {
			n = half;
		}
	}
	return first;
}

void CPVP2MapRes::DeleteFromList(WINPOINT *w)
{
	std::list<WINPOINT *>::iterator it = UpperBound(w->winpoint);
	while ((*it)->AID != w->AID)
		++it;
	m_list.erase(it);
}

bool CPVP2MapRes::UpdateWinPoint(unsigned long aid, int point)
{
	WINPOINT *w;
	std::map<unsigned long,WINPOINT *>::iterator it = m_map.find(aid);
	if (it != m_map.end()) {
		w = it->second;
		DeleteFromList(w);
	} else {
		if (m_map.size() >= 256)
			return false;
		w = m_winpointPool.Alloc();
		if (!w)
			return false;
		w->AID = aid;
		m_map.insert(std::make_pair(aid, w));
	}
	w->winpoint = point;
	m_list.insert(UpperBound(point - 1), w);
	BroadCastRankingInfo();
	return true;
}

void CPVP2MapRes::BroadCastRankingInfo()
{
	int total = m_list.size();
	int rank = 0;
	int run = 1;
	unsigned long last = 0xffffffff;
	std::list<WINPOINT *>::iterator it = m_list.begin();
	while (it != m_list.end()) {
		WINPOINT *w = *it;
		if (last != w->winpoint) {
			rank += run;
			run = 1;
			last = w->winpoint;
		} else if (rank == 1) {
			rank = 2;
		} else {
			run++;
		}
		if (!InstanceCCharacterMgr()->SendMsg(0, w->AID, CM_RANKINGINFO, rank, total, 0 , MSGpar::CVar())) {
			++it;
			continue;
		}
		std::map<unsigned long,WINPOINT *>::iterator m = m_map.find((*it)->AID);
		if (m == m_map.end()) {
			++it;
			continue;
		}
		m_winpointPool.Free(m->second);
		m_map.erase(m);
		it = m_list.erase(it);
	}
}

bool CPVP2MapRes::DeleteWinPoint(unsigned long aid)
{
	std::map<unsigned long,WINPOINT *>::iterator it = m_map.find(aid);
	if (it == m_map.end())
		return false;
	WINPOINT *w = it->second;
	DeleteFromList(w);
	m_map.erase(it);
	m_winpointPool.Free(w);
	BroadCastRankingInfo();
	return true;
}

void CPVP2MapRes::ClearWinpoint()
{
	for (std::map<unsigned long,WINPOINT *>::iterator it = m_map.begin(); it != m_map.end(); ++it)
		m_winpointPool.Free(it->second);
	m_map.clear();
	m_list.clear();
}
