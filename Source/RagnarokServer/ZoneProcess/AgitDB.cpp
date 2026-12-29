// LTCG builds the constructor for its one object, g_AgitDB (ZoneProcess2nd.cpp), and the queries use it too: their
// callers (CAgitMapRes::Save, CMapResMgr::Init) pass g_AgitDB. Update takes pInfo in ecx, Get its vector.
#include "AgitDB.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include <new>

CAgitDB* CAgitDB::m_cpSelf = NULL;

CAgitDB::CAgitDB()
{
	m_bOK = true;
}

CAgitDB::~CAgitDB()
{
}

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

void CAgitDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "AgitDBAsb6.inl"
