// CZoneStrMgr (ASB7, see the header).
#include "stdafx.h"
#include "CZoneStrMgr.h"

#include <new>

CZoneStrMgr* CZoneStrMgr::m_cpSelf = NULL;

// OFFSET: 0x0043D5A4
// FUNCTION: fn_01904
CZoneStrMgr::CZoneStrMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0043D6F4
// FUNCTION: fn_01909
CZoneStrMgr::~CZoneStrMgr()
{
}

// OFFSET: 0x0043D762
// FUNCTION: fn_01911
bool CZoneStrMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CZoneStrMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;  // (sic: no false)
	}
	return true;
}

// OFFSET: 0x0043D7C9
// FUNCTION: fn_01912
void CZoneStrMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0043D7E1
// FUNCTION: fn_01913
std::string CZoneStrMgr::Get(std::string in_Key) const
{
	std::map<std::string, std::string>::const_iterator iter = m_Strings.find(in_Key);
	if (iter != m_Strings.end())
		return iter->second;
	return "0";  // 0x43d82b
}

// OFFSET: 0x0043D853
// FUNCTION: fn_01914
void CZoneStrMgr::Set(std::string in_Key, std::string in_Value)
{
	m_Strings[in_Key] = in_Value;
}
