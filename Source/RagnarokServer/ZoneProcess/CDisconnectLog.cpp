// LTCG passes the constructor's `this` on the stack.
#include <new>
#include "CDisconnectLog.h"

CDisconnectLog* CDisconnectLog::m_cpSelf = NULL;

// OFFSET: 0x00683338
// FUNCTION: fn_16098
CDisconnectLog::CDisconnectLog()
	: NFileLog("logs", "Disconnect", false), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x00683384
// FUNCTION: fn_16099
CDisconnectLog::~CDisconnectLog()
{
}

// OFFSET: 0x006833EB
// FUNCTION: fn_16101
bool CDisconnectLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CDisconnectLog();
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

// OFFSET: 0x0068345B
// FUNCTION: fn_16102
void CDisconnectLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
