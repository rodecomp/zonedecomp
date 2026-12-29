// LTCG passes the constructor's `this` on the stack.
#include <new>
#include "NTraceLog.h"

NTraceLog* NTraceLog::m_cpSelf = NULL;

// OFFSET: 0x00768CB8
// FUNCTION: fn_22314
NTraceLog::NTraceLog()
	: NFileLog("logs", "Trace", false), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x00768D04
// FUNCTION: fn_22315
NTraceLog::~NTraceLog()
{
}

// OFFSET: 0x00768D6B
// FUNCTION: fn_22317
bool NTraceLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) NTraceLog();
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

// OFFSET: 0x00768DDB
// FUNCTION: fn_22318
void NTraceLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
