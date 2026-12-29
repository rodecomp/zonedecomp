// LTCG builds the constructor for its one object, g_storePasswordDB (ZoneProcess2nd.cpp), and the queries use it
// too: every caller (CPC's storage and cash shop handlers) passes g_storePasswordDB. The queries take info in a
// register (edi for the Get queries, ecx for the Update ones). Local and parameter names from the base build's PDB.
#include "StorePasswordDB.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CStorePasswordDB* CStorePasswordDB::m_cpSelf = NULL;


CStorePasswordDB::CStorePasswordDB()
{
	m_bOK = true;
}

CStorePasswordDB::~CStorePasswordDB()
{
}

bool CStorePasswordDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CStorePasswordDB();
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

void CStorePasswordDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "StorePasswordDBAsb6.inl"
