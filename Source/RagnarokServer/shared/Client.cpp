#include "stdafx.h"
#include "Client.h"
#include "AegisChanges.h"


CClient::CClient()
{
	m_dwErrorCount = 0;
	m_asyncStream = NULL;
	InitializeCriticalSection(&m_disconnector_cs);
	m_nBanTime = 0;
}

CClient::~CClient()
{
	DeleteCriticalSection(&m_disconnector_cs);
}

void CClient::Init()
{
	m_nBanTime = timeGetTime();
}

// OFFSET: 0x007672AC
// FUNCTION: fn_22267
void CClient::AddErrorCnt(const char* filename, const int line, const unsigned long count, const unsigned long time)
{
	EnterCriticalSection(&m_disconnector_cs);
	if (m_dwErrorCount < MAX_ERROR_TOLERANCE)
	{
		m_dwErrorCount += count;
		m_nBanTime = time;
	}
	LeaveCriticalSection(&m_disconnector_cs);
}

