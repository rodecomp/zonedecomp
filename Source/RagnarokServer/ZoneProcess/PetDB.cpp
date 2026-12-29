// LTCG builds the constructor for its one object, g_petDB (ZoneProcess2nd.cpp), and the queries use it too: every
// caller (CPC, CNpcPet, CPCItemInventoryMgr, PCPacketHandler's GM_TryCaptureMonster) passes g_petDB. The *_WithGID
// queries take pInfo in ecx.
#include "PetDB.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CPetDB* CPetDB::m_cpSelf = NULL;


CPetDB::CPetDB()
{
	m_bOK = true;
}

CPetDB::~CPetDB()
{
}

bool CPetDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CPetDB();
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

// OFFSET: 0x004373A2
// FUNCTION: fn_01725
void CPetDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "PetDBAsb6.inl"
