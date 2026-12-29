#include "NAsyncDBWork.h"  // first: its stdafx.h includes winsock2.h before windows.h
#include "NAsyncDBRequestCircularQueue.h"
#include "../NSyncObject.h"
#include "NAsyncWork.h"  // only its flag header in the base build
#include <algorithm>

// OFFSET: 0x006D1C04
// FUNCTION: fn_18119
NAsyncDBRequestCircularQueue::NAsyncDBRequestCircularQueue(const int in_MaxEleNum)
	: m_MaxEleNum(in_MaxEleNum), m_hSemaphore(NULL), m_DuplicateRefCnt(0)
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	if (false == this->Create())
		return;
	if (false == CAsyncWorkNotifyCompleteMgr::GetObj()->Insert(this))
		return;
	m_bOK = true;
}

// OFFSET: 0x006D1C82
// FUNCTION: fn_18121
NAsyncDBRequestCircularQueue::~NAsyncDBRequestCircularQueue()
{
	this->Destory();
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x006D1D8D
// FUNCTION: fn_18125
bool NAsyncDBRequestCircularQueue::Create()
{
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
	if (NULL == m_hSemaphore)
		return false;
	return true;
}

// OFFSET: 0x006D1DAE
// FUNCTION: fn_18126
void NAsyncDBRequestCircularQueue::Destory()
{
	if (NULL != m_hSemaphore)
	{
		CloseHandle(m_hSemaphore);
		m_hSemaphore = NULL;
	}
}

// OFFSET: 0x006D1EEF
// FUNCTION: fn_18130
const bool NAsyncDBRequestCircularQueue::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D1E96
// FUNCTION: fn_18129
const bool NAsyncDBRequestCircularQueue::Write3(NAsyncDBWork* const in_cpAsyncDBWork)
{
	NSyncObject sync(m_CS);
	if (m_Container.size() >= (unsigned int)m_MaxEleNum)
		return false;
	m_Container.push_back(in_cpAsyncDBWork);
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
	return true;
}

// OFFSET: 0x006D1E0E
// FUNCTION: fn_18128
NAsyncDBWork* NAsyncDBRequestCircularQueue::Read3()
{
	NSyncObject sync(m_CS);
	if (m_Container.size() == 0)
		return NULL;

	int num = 0;
	std::list<NAsyncDBWork*>::iterator iter = m_Container.begin();
	while (num < 40)
	{
		if (iter == m_Container.end())
			break;
		NAsyncDBWork* work = *iter;
		// 0x6440c5: one list of running IDs for these works and the NAsyncWork ones; the key is 0
		if (CAsyncWorkSerializeMgr::GetObj()->Insert(work->GetID()))
		{
			m_Container.erase(iter);
			return work;
		}
		++num;
		++iter;
	}

	++m_DuplicateRefCnt;
	return NULL;
}

// OFFSET: 0x006D1D30
// FUNCTION: fn_18124
void NAsyncDBRequestCircularQueue::Complete3(const NAsyncDBWork* in_cpAsyncDBWork)
{
	NSyncObject sync(m_CS);
	CAsyncWorkSerializeMgr::GetObj()->Remove(in_cpAsyncDBWork->GetID());

	if (m_DuplicateRefCnt > 0)
	{
		--m_DuplicateRefCnt;
		ReleaseSemaphore(m_hSemaphore, 1, NULL);
	}
}

// OFFSET: 0x006D1DC6
// FUNCTION: fn_18127
void NAsyncDBRequestCircularQueue::OnComplete()
{
	NSyncObject sync(m_CS);
	if (m_DuplicateRefCnt > 0)
	{
		--m_DuplicateRefCnt;
		ReleaseSemaphore(m_hSemaphore, 1, NULL);
	}
}

#include "NAsyncWorkAsb6.inl"
