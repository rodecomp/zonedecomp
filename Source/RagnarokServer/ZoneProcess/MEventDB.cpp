// CMEventDB (decompiled): the mobile event's rewards. LTCG builds the constructor for its one object, g_MEventDB
// (ZoneProcess2nd.cpp), and the queries use it too: every caller (CMobileEvent's Load, ReLoad and DeleteMEvent*, no
// source: stand-ins) passes g_MEventDB. Local and parameter names from the base build's PDB.
#include "stdafx.h"
#include "AegisBuilds.h"
#include <new>
#include "MEventDB.h"
#include "AegisChanges.h"
#include "ODBCV2Handler.h"
#include "NCriticalErrorLog.h"
#include "ODBC.h"
#include "ServerInfo.h"

extern int g_isMobileEventOn;
extern int g_freeServer;

CMEventDB* CMEventDB::m_cpSelf = NULL;


CMEventDB::CMEventDB()
{
	m_bOK = true;
}

CMEventDB::~CMEventDB()
{
}

bool CMEventDB::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CMEventDB();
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

// OFFSET: 0x004342F3
// FUNCTION: fn_01620
void CMEventDB::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "MEventDBAsb6.inl"
