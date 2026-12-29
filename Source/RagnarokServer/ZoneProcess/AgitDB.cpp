// LTCG builds the constructor for its one object, g_AgitDB (ZoneProcess2nd.cpp), and the queries use it too: their
// callers (CAgitMapRes::Save, CMapResMgr::Init) pass g_AgitDB. Update takes pInfo in ecx, Get its vector.
#include "AgitDB.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include <new>

CAgitDB* CAgitDB::m_cpSelf = NULL;

// OFFSET: 0x0041C8F3
// FUNCTION: fn_00835
CAgitDB::CAgitDB()
{
	m_bOK = true;
}

// OFFSET: 0x0041C973
// FUNCTION: fn_00838
CAgitDB::~CAgitDB()
{
}

// OFFSET: 0x0041C99C
// FUNCTION: fn_00840
bool CAgitDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CAgitDB();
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

// OFFSET: 0x0041CA06
// FUNCTION: fn_00841
void CAgitDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "AgitDBAsb6.inl"
