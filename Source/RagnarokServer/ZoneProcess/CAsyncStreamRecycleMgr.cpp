// CAsyncStreamRecycleMgr (ASB7, see the header).
#include "CAsyncStreamRecycleMgr.h"

#include "Client/C2StreamObject.h"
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

// OFFSET: 0x0041D541
// FUNCTION: fn_00859
CAsyncStreamRecycleMgr::~CAsyncStreamRecycleMgr()
{
	for (std::map<CAsyncStream*, __int64>::iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete iter->first;
	m_All.clear();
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
		return false;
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

// OFFSET: 0x0041D741
// FUNCTION: fn_00865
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
