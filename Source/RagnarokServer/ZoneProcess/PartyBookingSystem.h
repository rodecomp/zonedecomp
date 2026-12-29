// The party booking system's ads and its index lists (CPartyBookingIndexListImpl: a key, such as a map, a level or
// a job, to the ads' indexes). Types and names from the base build's PDB.
#pragma once
#include <map>
#include <vector>

struct PARTY_BOOKING_DETAIL
{
	short Level;
	short MapID;
	short Job[6];
};

struct PARTY_BOOKING_AD_INFO
{
	unsigned long Index;
	char CharName[24];
	long ExpireTime;
	PARTY_BOOKING_DETAIL Detail;
};

class CPartyBookingIndexListImpl
{
	std::map<short, std::vector<unsigned long> > m_List;
public:
	CPartyBookingIndexListImpl();
	~CPartyBookingIndexListImpl();
	void Insert(const short in_Key, const unsigned long in_Index);
	void Delete(const short in_Key, const unsigned long in_Index);
	const std::vector<unsigned long>* const GetIndexes(const short in_Key);
};
