// CRecycleQuestEventObjectMgr: the pools of the players' quests and hunting missions (ASB7 0x424fe1-0x4255f9). ASB7 only.
// The class names are Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <deque>
#include <map>
#include <new>
#include "CRemainderProcess.h"
#include "Mission_Hunt.h"
#include "QuestEventInfo.h"

template <class T> class CRecycleQuestEventObjectPool  // 0x20 bytes
{
public:
	CRecycleQuestEventObjectPool();
	virtual ~CRecycleQuestEventObjectPool();
	T* Alloc();  // makes one when none is free
	void Free(T* in_pObject);
	bool Add();
	unsigned int GetFreeCount() const;  // 0x42555b

private:
	enum { STATE_FREE = 0, STATE_USED = 1 };

	std::map<T*, __int64> m_All;  // +0x4: every object made, with its state
	std::deque<T*> m_Free;  // +0xc
};

// OFFSET: 0x00424FE1
// FUNCTION: fn_01151
// OFFSET: 0x0042501B
// FUNCTION: fn_01152
template <class T> CRecycleQuestEventObjectPool<T>::CRecycleQuestEventObjectPool()
{
}

// OFFSET: 0x004250AD
// FUNCTION: fn_01154
// OFFSET: 0x0042514B
// FUNCTION: fn_01155
template <class T> CRecycleQuestEventObjectPool<T>::~CRecycleQuestEventObjectPool()
{
	for (typename std::map<T*, __int64>::iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete iter->first;
	m_All.clear();
	m_Free.clear();
}

// OFFSET: 0x004252B1
// FUNCTION: fn_01160
// OFFSET: 0x00425321
// FUNCTION: fn_01161
template <class T> bool CRecycleQuestEventObjectPool<T>::Add()
{
	T* object = new (std::nothrow) T;
	if (object == NULL)
		return false;
	m_All[object] = STATE_FREE;
	m_Free.push_back(object);
	return true;
}

// OFFSET: 0x00425470
// FUNCTION: fn_01169
// OFFSET: 0x004254CC
// FUNCTION: fn_01170
template <class T> T* CRecycleQuestEventObjectPool<T>::Alloc()
{
	if (m_Free.empty())
	{
		if (!Add())
			return NULL;
	}
	T* object = m_Free.front();
	m_Free.pop_front();
	m_All[object] = STATE_USED;
	return object;
}

// OFFSET: 0x00425598
// FUNCTION: fn_01174
template <class T> void CRecycleQuestEventObjectPool<T>::Free(T* in_pObject)
{
	typename std::map<T*, __int64>::iterator iter = m_All.find(in_pObject);
	if (iter == m_All.end())
		return;
	if (iter->second != STATE_USED)
		return;
	m_All[in_pObject] = STATE_FREE;
	m_Free.push_back(in_pObject);
}

// FOLDED: fn_01172
template <class T> unsigned int CRecycleQuestEventObjectPool<T>::GetFreeCount() const
{
	return m_Free.size();
}

class CRecycleQuestEventObjectMgr : public CRemainderProcess  // 0x48 bytes
{
public:
	static bool CreateInstance();  // 0x4253d4
	static void DestroyInstance();  // 0x42543f
	static CRecycleQuestEventObjectMgr* GetObj() { return m_cpSelf; }

	virtual void Process();  // 0x42555f: one more of each while fewer than MIN_COUNT are free
	virtual std::string GetName() const;  // 0x425528

	CHuntInfo* AllocHuntInfo();  // 0x425391
	CQuestEventInfo* AllocQuestEventInfo();  // 0x425399
	void FreeHuntInfo(CHuntInfo* in_pInfo);  // 0x425458
	void FreeQuestEventInfo(CQuestEventInfo* in_pInfo);  // 0x425464

private:
	enum { MIN_COUNT = 1000, START_COUNT = 5000 };

	CRecycleQuestEventObjectMgr();  // 0x425055
	virtual ~CRecycleQuestEventObjectMgr();  // 0x4251e9
	bool Init();  // 0x4253a1

private:
	static CRecycleQuestEventObjectMgr* m_cpSelf;  // 0x976808

	CRecycleQuestEventObjectPool<CQuestEventInfo> m_QuestEventInfo;  // +0x4
	CRecycleQuestEventObjectPool<CHuntInfo> m_HuntInfo;  // +0x24
	bool m_bOK;  // +0x44
};
