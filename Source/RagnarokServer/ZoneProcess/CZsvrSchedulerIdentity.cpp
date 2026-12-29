// LTCG passes the constructor's `this` in eax.
#include <new>
#include "CZsvrSchedulerIdentity.h"

CZsvrSchedulerIdentity* CZsvrSchedulerIdentity::m_cpSelf = NULL;

// OFFSET: 0x0068D32F
// FUNCTION: fn_16388
CZsvrSchedulerIdentity::CZsvrSchedulerIdentity()
	: m_IdentityCnt(4)
{
	m_bOK = true;
}

// OFFSET: 0x0068D343
// FUNCTION: fn_16389
CZsvrSchedulerIdentity::~CZsvrSchedulerIdentity()
{
}

// OFFSET: 0x0068D3EE
// FUNCTION: fn_16393
unsigned int CZsvrSchedulerIdentity::Get()
{
	unsigned int identity = m_IdentityCnt;
	if (m_IdentityCnt >= 0xFFFFFFFF)
		m_IdentityCnt = 4;
	else
		m_IdentityCnt = identity + 1;
	return identity;
}

// OFFSET: 0x0068D36C
// FUNCTION: fn_16391
bool CZsvrSchedulerIdentity::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CZsvrSchedulerIdentity();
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

// OFFSET: 0x0068D3D6
// FUNCTION: fn_16392
void CZsvrSchedulerIdentity::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
