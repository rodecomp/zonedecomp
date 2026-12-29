// CScriptEnumMgr (ASB7, see the header).
#include "CScriptEnumMgr.h"

#include <new>

CScriptEnumMgr* CScriptEnumMgr::m_cpSelf = NULL;

// OFFSET: 0x0043B8DB
// FUNCTION: fn_01854
CScriptEnumMgr::CScriptEnumMgr()
{
	m_bOK = true;
}

// OFFSET: 0x0043B9A3
// FUNCTION: fn_01857
CScriptEnumMgr::~CScriptEnumMgr()
{
}

// OFFSET: 0x0043BA11
// FUNCTION: fn_01859
bool CScriptEnumMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CScriptEnumMgr;
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0043BA7B
// FUNCTION: fn_01860
void CScriptEnumMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0043BA93
// FUNCTION: fn_01861
int CScriptEnumMgr::Get(const char* in_Name) const
{
	const std::map<std::string, int>::const_iterator iter = m_List.find(in_Name);
	if (iter != m_List.end())
		return iter->second;
	else
		return -1;
}
