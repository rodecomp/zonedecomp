// CRecycleQuestEventObjectMgr (ASB7, see the header).
#include "stdafx.h"
#include "CRecycleQuestEventObjectMgr.h"


CRecycleQuestEventObjectMgr* CRecycleQuestEventObjectMgr::m_cpSelf = NULL;

// OFFSET: 0x00425055
// FUNCTION: fn_01153
CRecycleQuestEventObjectMgr::CRecycleQuestEventObjectMgr() : m_bOK(false)
{
	if (Init())
		m_bOK = true;
}

// OFFSET: 0x004251E9
// FUNCTION: fn_01156
CRecycleQuestEventObjectMgr::~CRecycleQuestEventObjectMgr()
{
}

// OFFSET: 0x00425391
// FUNCTION: fn_01162
CHuntInfo* CRecycleQuestEventObjectMgr::AllocHuntInfo()
{
	return m_HuntInfo.Alloc();
}

// OFFSET: 0x00425399
// FUNCTION: fn_01163
CQuestEventInfo* CRecycleQuestEventObjectMgr::AllocQuestEventInfo()
{
	return m_QuestEventInfo.Alloc();
}

// OFFSET: 0x004253A1
// FUNCTION: fn_01164
bool CRecycleQuestEventObjectMgr::Init()
{
	for (int i = 1; i <= START_COUNT; ++i)
	{
		if (!m_QuestEventInfo.Add())
			return false;
		if (!m_HuntInfo.Add())
			return false;
	}
	return true;
}

// OFFSET: 0x004253D4
// FUNCTION: fn_01165
bool CRecycleQuestEventObjectMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CRecycleQuestEventObjectMgr;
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

// OFFSET: 0x0042543F
// FUNCTION: fn_01166
void CRecycleQuestEventObjectMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00425458
// FUNCTION: fn_01167
void CRecycleQuestEventObjectMgr::FreeHuntInfo(CHuntInfo* in_pInfo)
{
	m_HuntInfo.Free(in_pInfo);
}

// OFFSET: 0x00425464
// FUNCTION: fn_01168
void CRecycleQuestEventObjectMgr::FreeQuestEventInfo(CQuestEventInfo* in_pInfo)
{
	m_QuestEventInfo.Free(in_pInfo);
}

// OFFSET: 0x00425528
// FUNCTION: fn_01171
std::string CRecycleQuestEventObjectMgr::GetName() const
{
	return "CRecycleQuestEventObjectMgr";
}

// OFFSET: 0x0042555F
// FUNCTION: fn_01173
void CRecycleQuestEventObjectMgr::Process()
{
	if (m_QuestEventInfo.GetFreeCount() < MIN_COUNT)
		m_QuestEventInfo.Add();
	if (m_HuntInfo.GetFreeCount() < MIN_COUNT)
		m_HuntInfo.Add();
}
