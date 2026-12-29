// CCreateLog (see CCreateLog.h), ASB6 0x5fa162-0x5fa271. Included by ZoneProcess2nd.cpp.

CCreateLog* CCreateLog::m_cpSelf = NULL;

// OFFSET: 0x00683473
// FUNCTION: fn_16103
CCreateLog::CCreateLog()
	: NFileLog("logs", "Createlog", true), m_bOK(false)
{
	if (NFileLog::isOK())
		m_bOK = true;
}

// OFFSET: 0x006834BF
// FUNCTION: fn_16104
CCreateLog::~CCreateLog()
{
}

// OFFSET: 0x00683526
// FUNCTION: fn_16106
bool CCreateLog::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CCreateLog();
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

// OFFSET: 0x00683596
// FUNCTION: fn_16107
void CCreateLog::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
