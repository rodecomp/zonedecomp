// LTCG passes the constructor's `this` on the stack.
#include <new>
#include "NCriticalErrorLog.h"

NCriticalErrorLog* NCriticalErrorLog::m_cpSelf = NULL;

// OFFSET: 0x0075556D
// FUNCTION: fn_21853
NCriticalErrorLog::NCriticalErrorLog()
	: NFileLog("logs", "CriticalError", false), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x007555B9
// FUNCTION: fn_21854
NCriticalErrorLog::~NCriticalErrorLog()
{
}

// OFFSET: 0x00755620
// FUNCTION: fn_21856
bool NCriticalErrorLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) NCriticalErrorLog();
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

// OFFSET: 0x00755690
// FUNCTION: fn_21857
void NCriticalErrorLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
