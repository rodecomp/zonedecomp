// CPVP2MapRes: a PvP map with a ranking of its players by their points
#pragma once
#include "AegisChanges.h"
#include <list>
#include <map>
#include "MapRes.h"
#include "../NetLib/MemoryMgr.h"
#include "WINPOINT.h"

class CPVP2MapRes : public CMapRes
{
public:
	CPVP2MapRes(const int in_mapType);
	virtual ~CPVP2MapRes();
	virtual void Reset();
	bool UpdateWinPoint(unsigned long, int);
	bool DeleteWinPoint(unsigned long);
private:
	void DeleteFromList(WINPOINT*);
	std::list<WINPOINT*>::iterator UpperBound(int);
	void BroadCastRankingInfo();
	void ClearWinpoint();

	CMemoryMgr<WINPOINT> m_winpointPool;
	std::list<WINPOINT*> m_list;  // sorted by points, highest first
	std::map<unsigned long, WINPOINT*> m_map;  // by AID
};
