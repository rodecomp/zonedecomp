// LTCG builds the constructor for its one object, g_charInfoDB (ZoneProcess2nd.cpp), and the queries use it too:
// every caller (CPC, CPCQuestEvent...) passes g_charInfoDB. GetCharacterID takes name in ecx and AID in edx,
// LoadMPInfo the list in ebx, the Update*List functions the length in ecx.
#include "AegisChanges.h"
#include "CharInfoDB.h"
#include "AegisBuilds.h"
#include <new>
#include "NCriticalErrorLog.h"
#include <string.h>

CCharInfoDB* CCharInfoDB::m_cpSelf = NULL;

CCharInfoDB::CCharInfoDB()
{
	m_bOK = true;
}

CCharInfoDB::~CCharInfoDB()
{
}

bool CCharInfoDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CCharInfoDB();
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

void CCharInfoDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "CharInfoDBAsb6.inl"
