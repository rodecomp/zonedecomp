// CIdentifyEnterTraceLog (ASB7, see the header).
#include "CIdentifyEnterTraceLog.h"

#include <new>

CIdentifyEnterTraceLog* CIdentifyEnterTraceLog::m_cpSelf = NULL;

// OFFSET: 0x00424E17
// FUNCTION: fn_01143
CIdentifyEnterTraceLog::CIdentifyEnterTraceLog()
	: NFileLog("logs", "IdentifyEnterTraceLog", false), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x00424E63
// FUNCTION: fn_01144
CIdentifyEnterTraceLog::~CIdentifyEnterTraceLog()
{
}

// OFFSET: 0x00424ECA
// FUNCTION: fn_01146
bool CIdentifyEnterTraceLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CIdentifyEnterTraceLog();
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

// OFFSET: 0x00424F3A
// FUNCTION: fn_01147
void CIdentifyEnterTraceLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
