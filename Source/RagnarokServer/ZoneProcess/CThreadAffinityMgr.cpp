// LTCG passes the constructor's `this` in eax.
#include <new>
#include <stdio.h>
#include "CThreadAffinityMgr.h"

CThreadAffinityMgr* CThreadAffinityMgr::m_cpSelf = NULL;

// OFFSET: 0x0068CA0B
// FUNCTION: fn_16365
CThreadAffinityMgr::CThreadAffinityMgr()
	: m_hMutex(NULL)
{
	m_bOK = true;
}

// OFFSET: 0x0068CA1C
// FUNCTION: fn_16366
CThreadAffinityMgr::~CThreadAffinityMgr()
{
	if (m_hMutex != NULL)
	{
		CloseHandle(m_hMutex);
		m_hMutex = NULL;
	}
}

// OFFSET: 0x0068CA8A
// FUNCTION: fn_16368
bool CThreadAffinityMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CThreadAffinityMgr();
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

// OFFSET: 0x0068CAF4
// FUNCTION: fn_16369
void CThreadAffinityMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// The first processor pair whose mutex no other zone process holds: this process takes its mutex and that pair.
// When every pair is taken, all processors.
// OFFSET: 0x0068CB0C
// FUNCTION: fn_16370
DWORD CThreadAffinityMgr::GetThreadAffinityMask()
{
	SYSTEM_INFO systemInfo;
	GetSystemInfo(&systemInfo);

	for (unsigned int processor = 1; processor <= systemInfo.dwNumberOfProcessors; processor += 2)
	{
		char mutexName[260] = { 0 };
		_snprintf_s(mutexName, sizeof(mutexName), _TRUNCATE, "RAG_ZONESVR_PROCESSOR%02d", processor);

		HANDLE hMutex = OpenMutexA(MUTEX_ALL_ACCESS, FALSE, mutexName);
		if (hMutex == NULL)
		{
			m_hMutex = CreateMutexA(NULL, FALSE, mutexName);
			return 3 << (processor - 1);
		}

		CloseHandle(hMutex);
	}

	DWORD mask = 0;
	for (unsigned int processor = 1; processor <= systemInfo.dwNumberOfProcessors; ++processor)
		mask |= 1 << (processor - 1);

	return mask;
}
