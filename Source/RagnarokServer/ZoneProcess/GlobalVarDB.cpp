// LTCG builds the constructor for its one object, g_globalVarDB (ZoneProcess2nd.cpp), and the queries use it too:
// every caller (CNpcEvent's and CScriptEventHandler's global variable functions) passes g_globalVarDB. GetGlobalStr
// takes name in edi. Gravity compares the return codes both ways round (`SQL_SUCCESS == m_retcode` compiles to a
// register compare, `m_retcode == SQL_SUCCESS` to an immediate one).
#include "GlobalVarDB.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>

CGlobalVarDB* CGlobalVarDB::m_cpSelf = NULL;


CGlobalVarDB::CGlobalVarDB()
{
	m_bOK = true;
}

CGlobalVarDB::~CGlobalVarDB()
{
}

// OFFSET: 0x0042DE89
// FUNCTION: fn_01467
bool CGlobalVarDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CGlobalVarDB();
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

// OFFSET: 0x0042E039
// FUNCTION: fn_01469
void CGlobalVarDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "GlobalVarDBAsb6.inl"
