// LTCG builds the constructor for its one object, g_PEventDB (ZoneProcess2nd.cpp), and the queries use it too:
// every caller (CNpcEvent's FuncPEventGet, FuncPEventAdd and FuncPEventDel) passes g_PEventDB. GetPointEvent takes
// Point in ebx. Local and parameter names from the base build's PDB.
#include "PEventDB.h"
#include "AegisBuilds.h"
#include "AegisChanges.h"
#include <new>

CPEventDB* CPEventDB::m_cpSelf = NULL;

// OFFSET: 0x00438C8F
// FUNCTION: fn_01774
CPEventDB::CPEventDB()
{
	m_bOK = true;
}

// OFFSET: 0x00438C9C
// FUNCTION: fn_01775
CPEventDB::~CPEventDB()
{
}

// OFFSET: 0x00438DF2
// FUNCTION: fn_01778
bool CPEventDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CPEventDB();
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

// OFFSET: 0x00438F8C
// FUNCTION: fn_01780
void CPEventDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "PEventDBAsb6.inl"
