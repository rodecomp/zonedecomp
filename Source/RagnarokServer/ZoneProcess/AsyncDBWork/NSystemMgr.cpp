// LTCG passes the constructor's `this` in esi.
#include "NSystemMgr.h"
#include "NIDAllocator.h"
#include "NInterMessageSystem.h"

NSystemMgr* NSystemMgr::m_cpSelf = NULL;

// OFFSET: 0x006D45E0
// FUNCTION: fn_18187
NSystemMgr::NSystemMgr()
{
	m_bOK = false;
	if (false == Create())
		return;
	m_bOK = true;
}

NSystemMgr::~NSystemMgr()
{
	Destory();
}

// FOLDED: fn_01124
const bool NSystemMgr::isOK() const
{
	return m_bOK;
}

void NSystemMgr::Destory()
{
	NInterMessageSystem::DestoryInstance();
	NIDAllocator::DestoryInstance();
}

// OFFSET: 0x006D465A
// FUNCTION: fn_18190
bool NSystemMgr::Create()
{
	if (false == NIDAllocator::CreateInstance())
		return false;
	if (false == NIDAllocator::GetObj()->RegisterGroup("Thread", 1, 100))
		return false;
	if (false == NInterMessageSystem::CreateInstance())
		return false;
	return true;
}

// OFFSET: 0x006D46B1
// FUNCTION: fn_18191
bool NSystemMgr::CreateInstance()
{
	if (NULL != m_cpSelf)
		return false;
	m_cpSelf = new NSystemMgr();
	if (NULL == m_cpSelf)
		return false;
	if (false == m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

void NSystemMgr::DestoryInstance()
{
	if (NULL != m_cpSelf)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
