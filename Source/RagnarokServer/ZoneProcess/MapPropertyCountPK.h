// CMapPropertyCountPK: a PvP map's win point ranking (PDB: members and names). The entries come from a pool of 256,
// are found by AID and kept in a list by win points.
#pragma once
#include <list>
#include <map>
#include "../NetLib/MemoryMgr.h"
#include "WINPOINT.h"

class CMapPropertyCountPK
{
	CMemoryMgr<WINPOINT> m_winpointPool;
	std::list<WINPOINT*> m_list;
	std::map<unsigned long, WINPOINT*> m_map;
public:
	CMapPropertyCountPK();
	virtual ~CMapPropertyCountPK();
	bool UpdateWinPoint(unsigned long AID, int winpoint);
	bool DeleteWinPoint(unsigned long AID);
	void Reset();
private:
	void DeleteFromList(WINPOINT* point);
	std::list<WINPOINT*>::iterator UpperBound(int winpoint);
	void BroadCastRankingInfo();
	void ClearWinpoint();
};
