// LTCG passes the constructor's `this` in eax.
#include <new>
#include "ZoneUniqueIDGenerator.h"

CZoneUniqueIDGenerator* CZoneUniqueIDGenerator::m_cpSelf = NULL;

// OFFSET: 0x0069278D
// FUNCTION: fn_16492
CZoneUniqueIDGenerator::CZoneUniqueIDGenerator()
	: m_ID(0)
{
	m_bOK = true;
}

// OFFSET: 0x00692797
// FUNCTION: fn_16493
bool CZoneUniqueIDGenerator::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CZoneUniqueIDGenerator();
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

void CZoneUniqueIDGenerator::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
