// CPCSessionMap (ASB7, see the header).
#include "CPCSessionMap.h"

#include "PC.h"

// OFFSET: 0x007007F5
// FUNCTION: fn_19289
CPCSessionMap::CPCSessionMap()
{
}

// OFFSET: 0x00700820
// FUNCTION: fn_19290
CPCSessionMap::~CPCSessionMap()
{
	m_Map.clear();
}

// OFFSET: 0x007008C0
// FUNCTION: fn_19293
void CPCSessionMap::Remove(const unsigned __int64 in_Key)
{
	m_Map.erase(in_Key);
}

// OFFSET: 0x007008D3
// FUNCTION: fn_19294
CPC* CPCSessionMap::Find(const unsigned __int64& in_Key)
{
	std::map<unsigned __int64, CPC*>::iterator iter = m_Map.find(in_Key);
	return iter != m_Map.end() ? iter->second : NULL;
}

// OFFSET: 0x007008FB
// FUNCTION: fn_19295
CPC* CPCSessionMap::First() const
{
	std::map<unsigned __int64, CPC*>::const_iterator iter = m_Map.begin();
	return iter != m_Map.end() ? iter->second : NULL;
}

// OFFSET: 0x0070090B
// FUNCTION: fn_19296
CPC* CPCSessionMap::Next(const unsigned __int64& in_Key) const
{
	std::map<unsigned __int64, CPC*>::const_iterator iter = m_Map.lower_bound(in_Key + 1);
	return iter != m_Map.end() ? iter->second : NULL;
}

// OFFSET: 0x00700945
// FUNCTION: fn_19297
bool CPCSessionMap::Add(CPC* in_pPC)
{
	const unsigned __int64 key = in_pPC->GetLoginKey();
	if (m_Map.end() != m_Map.find(key))
		return false;
	m_Map[key] = in_pPC;
	return true;
}
