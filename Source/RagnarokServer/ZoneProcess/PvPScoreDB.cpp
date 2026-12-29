// LTCG builds the constructor for its one object, g_pvpScoreDB (ZoneProcess2nd.cpp), and the queries use it too:
// every caller passes g_pvpScoreDB. Update takes info in ebx, Insert in eax.
#include "PvPScoreDB.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CPvPScoreDB* CPvPScoreDB::m_cpSelf = NULL;


CPvPScoreDB::CPvPScoreDB()
{
	m_bOK = true;
}

CPvPScoreDB::~CPvPScoreDB()
{
}

bool CPvPScoreDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CPvPScoreDB();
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

void CPvPScoreDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "PvPScoreDBAsb6.inl"
