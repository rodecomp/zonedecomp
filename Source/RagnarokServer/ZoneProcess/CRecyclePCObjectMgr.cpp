// CRecyclePCObjectMgr (ASB7, see the header).
#include "CRecyclePCObjectMgr.h"

#include "PC.h"
#include <new>

CRecyclePCObjectMgr* CRecyclePCObjectMgr::m_cpSelf = NULL;

// OFFSET: 0x00700A6E
// FUNCTION: fn_19301
CRecyclePCObjectMgr::CRecyclePCObjectMgr(const int in_MaxCount) : m_MaxCount(in_MaxCount)
{
	m_bOK = true;
}

// OFFSET: 0x00700AC2
// FUNCTION: fn_19302
CRecyclePCObjectMgr::~CRecyclePCObjectMgr()
{
	for (std::map<CPC*, __int64>::iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete iter->first;
	m_All.clear();
	m_Free.clear();
}

// OFFSET: 0x00700B8E
// FUNCTION: fn_19304
bool CRecyclePCObjectMgr::Add()
{
	CPC* pc = new(std::nothrow) CPC();
	if (pc == NULL)
		return false;
	m_All[pc] = STATE_FREE;
	m_Free.push_back(pc);
	return true;
}

// OFFSET: 0x00700C01
// FUNCTION: fn_19305
bool CRecyclePCObjectMgr::CreateInstance(const int in_MaxCount)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CRecyclePCObjectMgr(in_MaxCount);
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

// OFFSET: 0x00700C6F
// FUNCTION: fn_19306
void CRecyclePCObjectMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00700C88
// FUNCTION: fn_19307
CPC* CRecyclePCObjectMgr::Alloc()
{
	if (m_Free.empty())
		return NULL;
	CPC* pc = m_Free.front();
	m_Free.pop_front();
	m_All[pc] = STATE_USED;
	return pc;
}

// OFFSET: 0x00700CE1
// FUNCTION: fn_19308
std::string CRecyclePCObjectMgr::GetName() const
{
	return "CRecyclePCObjectMgr";
}

// OFFSET: 0x00700D14
// FUNCTION: fn_19309
void CRecyclePCObjectMgr::Process()
{
	if (m_All.size() < m_MaxCount && m_Free.size() < MIN_FREE_COUNT)
		Add();
}

// OFFSET: 0x00700D27
// FUNCTION: fn_19310
void CRecyclePCObjectMgr::Free(CPC* in_pPC)
{
	std::map<CPC*, __int64>::iterator iter = m_All.find(in_pPC);
	if (iter == m_All.end())
		return;
	if (iter->second != STATE_USED)
		return;
	m_All[in_pPC] = STATE_FREE;
	m_Free.push_back(in_pPC);
}
