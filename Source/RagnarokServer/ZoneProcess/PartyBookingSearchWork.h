// CPartyBookingSearchWork: a character's party booking search, its result indexes sent a page at a time.
// Recycled by CObjectRecycleMgr<CPartyBookingSearchWork> (CPartyBookingSystemMgr's). Names from the base build's PDB.
#pragma once
#include <list>

class CPC;

class CPartyBookingSearchWork
{
	std::list<unsigned long> m_SearchResultList;
	short m_Level;
	short m_MapID;
	short m_Job;
public:
	CPartyBookingSearchWork();
	~CPartyBookingSearchWork();
	void Init(short in_MapID, short in_Level, short in_Job);
	void AddIndex(unsigned long in_Index);
	void SendZC_PARTY_BOOKING_ACK_SEARCH(CPC* const in_cpPlayer, unsigned long in_LastIndex, short in_ResultCount);
	bool IsExistSearchResult(short in_MapID, short in_Level, short in_Job);
};
