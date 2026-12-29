// CAsyncStreamRecycleMgr (ASB7, see the header).
#include "CAsyncStreamRecycleMgr.h"

#include "../NetLib/AsyncStream.h"
#include "StlWipe.h"
#include <new>

CAsyncStreamRecycleMgr* CAsyncStreamRecycleMgr::m_cpSelf = NULL;

// OFFSET: 0x0041D44A
// FUNCTION: fn_00856
CAsyncStreamRecycleMgr::CAsyncStreamRecycleMgr(const int in_MaxCount) : m_MaxCount(in_MaxCount)
{
	m_bOK = false;
	InitializeCriticalSection(&m_cs);
	m_bOK = true;
}

CAsyncStreamRecycleMgr::~CAsyncStreamRecycleMgr()
{
	WipeFirst(m_All);
	m_Free.clear();
	DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0041D64F
// FUNCTION: fn_00863
bool CAsyncStreamRecycleMgr::Add()
{
	EnterCriticalSection(&m_cs);
	CAsyncStream* stream = new(std::nothrow) CAsyncStream();
	if (stream == NULL)
	{
		LeaveCriticalSection(&m_cs);  // ours: the target goes with the lock held (0x41d699)
		return false;
	}
	m_All[stream] = STATE_FREE;
	m_Free.push_back(stream);
	LeaveCriticalSection(&m_cs);
	return true;
}

// OFFSET: 0x0041D6D3
// FUNCTION: fn_00864
bool CAsyncStreamRecycleMgr::CreateInstance(const int in_MaxCount)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CAsyncStreamRecycleMgr(in_MaxCount);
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

void CAsyncStreamRecycleMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0041D75A
// FUNCTION: fn_00866
CAsyncStream* CAsyncStreamRecycleMgr::Alloc()
{
	if (m_Free.empty())
		return NULL;
	EnterCriticalSection(&m_cs);
	CAsyncStream* stream = m_Free.front();
	m_Free.pop_front();
	m_All[stream] = STATE_USED;
	LeaveCriticalSection(&m_cs);
	return stream;
}

// OFFSET: 0x0041D7C0
// FUNCTION: fn_00867
std::string CAsyncStreamRecycleMgr::GetName() const
{
	return "CAsyncStreamRecycleMgr";
}

// OFFSET: 0x0041D7F3
// FUNCTION: fn_00868
void CAsyncStreamRecycleMgr::Process()
{
	if (m_All.size() < m_MaxCount && m_Free.size() < MIN_FREE_COUNT)
		Add();
}

// OFFSET: 0x0041D806
// FUNCTION: fn_00869
void CAsyncStreamRecycleMgr::Free(CAsyncStream* in_pStream)
{
	EnterCriticalSection(&m_cs);
	std::map<CAsyncStream*, __int64>::iterator iter = m_All.find(in_pStream);
	if (iter != m_All.end() && iter->second == STATE_USED)
	{
		m_All[in_pStream] = STATE_FREE;
		m_Free.push_back(in_pStream);
		LeaveCriticalSection(&m_cs);  // as in the target: a stream that isn't one in use leaves the lock held (0x41d838)
	}
}
