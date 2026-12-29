// LTCG passes the constructor's `this` in esi and Create's on the stack.
#include <new>
#include <windows.h>
#include "InstantMapConfiguration.h"

CInstantMapConfiguration* CInstantMapConfiguration::m_cpSelf = NULL;

// OFFSET: 0x00739761
// FUNCTION: fn_20804
CInstantMapConfiguration::CInstantMapConfiguration()
	: m_FirstScriptEventRunSecond(30), m_Allow(false), m_expect_maximum_life_minute(300)
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x00739791
// FUNCTION: fn_20805
CInstantMapConfiguration::~CInstantMapConfiguration()
{
}

// OFFSET: 0x007397BA
// FUNCTION: fn_20807
bool CInstantMapConfiguration::Create()
{
	m_FirstScriptEventRunSecond = GetPrivateProfileIntA("Instant Map", "second of first script event time out check", 30, ".\\RO.inf");
	m_Allow = GetPrivateProfileIntA("Instant Map", "allow", 0, ".\\RO.inf") != 0;
	m_expect_maximum_life_minute = GetPrivateProfileIntA("Instant Map", "expect maximum life minute", 300, ".\\RO.inf");
	return true;
}

// OFFSET: 0x0073980E
// FUNCTION: fn_20808
bool CInstantMapConfiguration::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CInstantMapConfiguration();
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

// OFFSET: 0x00739878
// FUNCTION: fn_20809
void CInstantMapConfiguration::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
