// NMessageMgr (NMessageMgr.h), included by N3MessageMgr.cpp behind AEGIS_ASB6.
#include "NMessageMgr.h"
#include "NSystemAsb6.h"

NMessageMgr* NMessageMgr::m_cpSelf = NULL;

// OFFSET: 0x0076AE12
// FUNCTION: fn_22404
NMessageMgr::NMessageMgr()
{
	m_bOK = false;
	::InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0076AE53
// FUNCTION: fn_22405
NMessageMgr::~NMessageMgr()
{
	::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076AED3
// FUNCTION: fn_22407
bool NMessageMgr::CreateInstance()
{
	m_cpSelf = new (std::nothrow) NMessageMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x0076AF34
// FUNCTION: fn_22408
void NMessageMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

bool NMessageMgr::Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam,
	const unsigned int in_lParam)
{
	NSYSTEM::NSyncObject sync(m_CS);
	OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_ToInter);
	if (itor == m_ObjContainer.end())
		return false;
	itor->second->Receive(in_Msg, in_wParam, in_lParam);
	return true;
}
