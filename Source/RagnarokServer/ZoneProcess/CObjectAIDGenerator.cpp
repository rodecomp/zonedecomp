// CObjectAIDGenerator (ASB7, see the header).
#include "CObjectAIDGenerator.h"

#include "NCriticalErrorLog.h"
#include <new>

CObjectAIDGenerator* CObjectAIDGenerator::m_cpSelf = NULL;

// OFFSET: 0x0041EDCD
// FUNCTION: fn_00927
CObjectAIDGenerator::~CObjectAIDGenerator()
{
}

// OFFSET: 0x0041ED65
// FUNCTION: fn_00926
CObjectAIDGenerator::CObjectAIDGenerator(const int in_MinimumAID, const int in_MaximumAID)
	: m_MinimumAID(in_MinimumAID), m_MaximumAID(in_MaximumAID)
{
	m_bOK = false;
	for (int AID = m_MinimumAID; AID <= m_MaximumAID; ++AID)
		m_AIDPool.push_back(AID);
	m_bOK = true;
}

// OFFSET: 0x0041EE34
// FUNCTION: fn_00929
int CObjectAIDGenerator::Alloc()
{
	if (m_AIDPool.empty())
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cobjectaidgenerator.cpp", 0x1d, "CObjectAIDGenerator::Alloc() error ***********");
		return 0;
	}
	const int AID = m_AIDPool.front();
	m_AIDPool.pop_front();
	return AID;
}

// OFFSET: 0x0041EEFE
// FUNCTION: fn_00931
void CObjectAIDGenerator::Free(const int in_AID)
{
	if (in_AID != 0)
		m_AIDPool.push_back(in_AID);
}

// OFFSET: 0x0041EE76
// FUNCTION: fn_00930
bool CObjectAIDGenerator::CreateInstance(const int in_MinimumAID, const int in_MaximumAID)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CObjectAIDGenerator(in_MinimumAID, in_MaximumAID);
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

// OFFSET: 0x0041EEE6
// FUNCTION: fn_24755
void CObjectAIDGenerator::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
