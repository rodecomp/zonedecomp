// CPartyBookingIndexListImpl (decompiled from the base build).
#include "PartyBookingSystem.h"
#include <algorithm>

// OFFSET: 0x006BFED5
// FUNCTION: fn_17613
CPartyBookingIndexListImpl::CPartyBookingIndexListImpl()
{
	m_List.clear();
}

// OFFSET: 0x006BFF02
// FUNCTION: fn_17614
CPartyBookingIndexListImpl::~CPartyBookingIndexListImpl()
{
	m_List.clear();
}

// OFFSET: 0x006BFFC3
// FUNCTION: fn_17617
void CPartyBookingIndexListImpl::Insert(const short in_Key, const unsigned long in_Index)
{
	std::map<short, std::vector<unsigned long> >::iterator iter = m_List.find(in_Key);
	if (iter != m_List.end())
	{
		iter->second.push_back(in_Index);
	}
	else
	{
		std::vector<unsigned long> indexes;
		indexes.push_back(in_Index);
		m_List.insert(std::make_pair(in_Key, indexes));
	}
}

// OFFSET: 0x006BFF54
// FUNCTION: fn_17615
void CPartyBookingIndexListImpl::Delete(const short in_Key, const unsigned long in_Index)
{
	std::map<short, std::vector<unsigned long> >::iterator iter = m_List.find(in_Key);
	if (iter == m_List.end())
		return;

	std::vector<unsigned long>& indexes = iter->second;
	std::vector<unsigned long>::iterator found = std::find(indexes.begin(), indexes.end(), in_Index);
	if (found != indexes.end())
		indexes.erase(found);
}

// OFFSET: 0x006BFF9C
// FUNCTION: fn_17616
const std::vector<unsigned long>* const CPartyBookingIndexListImpl::GetIndexes(const short in_Key)
{
	std::map<short, std::vector<unsigned long> >::iterator iter = m_List.find(in_Key);
	if (iter == m_List.end())
		return NULL;

	return &iter->second;
}
