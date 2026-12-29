// LTCG passes the constructor's `this` on the stack.
#include <new>
#include "CProgrammerSupportLog.h"

CProgrammerSupportLog* CProgrammerSupportLog::m_cpSelf = NULL;

// OFFSET: 0x00767572
// FUNCTION: fn_22280
CProgrammerSupportLog::CProgrammerSupportLog()
	: NFileLog("logs", "ps", true), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x007675BE
// FUNCTION: fn_22281
CProgrammerSupportLog::~CProgrammerSupportLog()
{
}

// OFFSET: 0x00767625
// FUNCTION: fn_22283
bool CProgrammerSupportLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CProgrammerSupportLog();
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

// OFFSET: 0x00767695
// FUNCTION: fn_22284
void CProgrammerSupportLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
