// LTCG passes the constructor's `this` in eax.
#include <new>
#include "ZoneSkillGroupUniqueIDGenerator.h"
#include "ZoneUniqueIDGenerator.h"

CZoneSkillGroupUniqueIDGenerator* CZoneSkillGroupUniqueIDGenerator::m_cpSelf = NULL;

// FOLDED: fn_08853
CZoneSkillGroupUniqueIDGenerator::CZoneSkillGroupUniqueIDGenerator()
{
	m_bOK = true;
}

// OFFSET: 0x00692708
// FUNCTION: fn_16490
bool CZoneSkillGroupUniqueIDGenerator::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CZoneSkillGroupUniqueIDGenerator();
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

void CZoneSkillGroupUniqueIDGenerator::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006926FA
// FUNCTION: fn_16489
unsigned int CZoneSkillGroupUniqueIDGenerator::Alloc()
{
	return CZoneUniqueIDGenerator::GetObj()->Alloc();
}
