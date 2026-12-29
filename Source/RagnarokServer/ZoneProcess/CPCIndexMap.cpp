// CPCIndexMap (ASB7, see the header).
#include "CPCIndexMap.h"

#include "PC.h"

// OFFSET: 0x006FFE85
// FUNCTION: fn_19266
CPCIndexMap::CPCIndexMap()
{
}

// OFFSET: 0x006FFF5D
// FUNCTION: fn_19269
CPCIndexMap::~CPCIndexMap()
{
	m_ByAID.clear();
	m_ByGID.clear();
	m_ByName.clear();
}

// OFFSET: 0x0070001C
// FUNCTION: fn_19271
void CPCIndexMap::Remove(CPC* in_pPC)
{
	m_ByAID.erase(in_pPC->GetAccountID());
	m_ByGID.erase(in_pPC->GetCharacterID());
	m_ByName.erase(std::string(in_pPC->GetNamePtr()));
}

// OFFSET: 0x0070008A
// FUNCTION: fn_19272
__int64 CPCIndexMap::FindByAID(const unsigned int in_AID) const
{
	std::map<unsigned int, __int64>::const_iterator iter = m_ByAID.find(in_AID);
	if (m_ByAID.end() == iter)
		return 0;
	return iter->second;
}

// OFFSET: 0x007000C1
// FUNCTION: fn_19273
__int64 CPCIndexMap::FindByGID(const unsigned int in_GID) const
{
	std::map<unsigned int, __int64>::const_iterator iter = m_ByGID.find(in_GID);
	if (m_ByGID.end() == iter)
		return 0;
	return iter->second;
}

// OFFSET: 0x007000F8
// FUNCTION: fn_19274
__int64 CPCIndexMap::FindByName(const std::string in_Name) const
{
	std::map<std::string, __int64>::const_iterator iter = m_ByName.find(in_Name);
	if (m_ByName.end() == iter)
		return 0;
	return iter->second;
}

// OFFSET: 0x0070014F
// FUNCTION: fn_19275
bool CPCIndexMap::Add(CPC* in_pPC)
{
	if (m_ByName.end() != m_ByName.find(std::string(in_pPC->GetNamePtr())))
		return false;

	const __int64 key = in_pPC->GetLoginKey();
	const unsigned int AID = in_pPC->GetAccountID();
	const unsigned int GID = in_pPC->GetCharacterID();
	const std::string name = in_pPC->GetNamePtr();
	m_ByAID[AID] = key;
	m_ByGID[GID] = key;
	if (name == "")
		return false;
	m_ByName[name] = key;
	return true;
}
