// LTCG builds the constructor for its one object, g_storePasswordDB (ZoneProcess2nd.cpp), and the queries use it
// too: every caller (CPC's storage and cash shop handlers) passes g_storePasswordDB. The queries take info in a
// register (edi for the Get queries, ecx for the Update ones). Local and parameter names from the base build's PDB.
#include "StorePasswordDB.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CStorePasswordDB* CStorePasswordDB::m_cpSelf = NULL;


// OFFSET: 0x0043BC4C
// FUNCTION: fn_01867
CStorePasswordDB::CStorePasswordDB()
{
	m_bOK = true;
}

// OFFSET: 0x0043BC59
// FUNCTION: fn_01868
CStorePasswordDB::~CStorePasswordDB()
{
}

// OFFSET: 0x0043BC82
// FUNCTION: fn_01870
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

// OFFSET: 0x0043BCEC
// FUNCTION: fn_01871
void CStorePasswordDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "StorePasswordDBAsb6.inl"
