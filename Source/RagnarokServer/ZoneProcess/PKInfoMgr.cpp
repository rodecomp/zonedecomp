// LTCG builds the constructor for its one object, g_PKInfoMgr (ZoneProcess2nd.cpp), and the queries use it too:
// every caller passes g_PKInfoMgr. GetPKInfo takes info in edi.
#include "PKInfoMgr.h"
#include "AegisChanges.h"
#include "AegisBuilds.h"
#include <new>
#include <mmsystem.h>

CPKInfoMgr* CPKInfoMgr::m_cpSelf = NULL;

CPKInfoMgr::CPKInfoMgr()
{
	m_bOK = true;
}

CPKInfoMgr::~CPKInfoMgr()
{
}

bool CPKInfoMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CPKInfoMgr();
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

void CPKInfoMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

#include "PKInfoMgrAsb6.inl"
