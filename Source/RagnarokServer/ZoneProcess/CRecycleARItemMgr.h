// CRecycleARItemMgr: the pools of all counted items, and CARItemPtr, the pointer that counts an item's users (ASB7
// 0x703421-0x70528f). ASB7 only. The class names are Gravity's (RTTI: CARItemPtr, CRecycleARItemMgr,
// CRecycleARItemObjectPool<T>, its CObject), the names of members and methods are ours, but AllocBlankInventoryItem
// (a text at 0x42aa9a).
#pragma once
#include "AegisBuilds.h"

#include <deque>
#include <new>
#include <set>
#include "CRemainderProcess.h"
#include "IVItItem.h"
#include "InventoryItemType.h"

class CARItemPtr  // 8 bytes, virtual table 0x875fd8
{
public:
	CARItemPtr();  // 0x703468
	CARItemPtr(IVItItem* in_pItem);  // 0x703421
	CARItemPtr(const CARItemPtr& in_Other);  // 0x703443: as in the target, a copy of an empty one is not set at all
	virtual ~CARItemPtr();  // 0x703475
	void operator=(const CARItemPtr& in_Other);  // 0x7034e2: an empty one changes nothing

	IVItItem* get() const { return m_pItem; }
	IVItItem* operator->() const { return m_pItem; }
	// ours, for the code that all zones share; not from a temporary one, whose item may go back to the pool
	operator IVItItem*() const & { return m_pItem; }
	operator IVItItem*() const && = delete;

private:
	IVItItem* m_pItem;  // +0x4
};

template <class T>
class CRecycleARItemObjectPool  // 0x20 bytes
{
public:
	class CObject : public T
	{
	public:
		// OFFSET: 0x007038D1
		// FUNCTION: fn_19372
		// OFFSET: 0x00703901
		// FUNCTION: fn_19373
		// OFFSET: 0x00703931
		// FUNCTION: fn_19374
		// OFFSET: 0x00703961
		// FUNCTION: fn_19375
		// OFFSET: 0x00703991
		// FUNCTION: fn_19376
		// OFFSET: 0x007039C1
		// FUNCTION: fn_19377
		CObject() : m_RefCount(0) {}
		// OFFSET: 0x00703EC6
		// FUNCTION: fn_19387
		virtual ~CObject() {}
		// OFFSET: 0x007046AB
		// FUNCTION: fn_19417
		// OFFSET: 0x007046AF
		// FUNCTION: fn_19418
		// OFFSET: 0x007046B3
		// FUNCTION: fn_19419
		virtual void AddRef() { ++m_RefCount; }  // 0x7046ab
		// OFFSET: 0x007053A9
		// FUNCTION: fn_19459
		// OFFSET: 0x007053AD
		// FUNCTION: fn_19460
		// OFFSET: 0x007053B1
		// FUNCTION: fn_19461
		virtual void Release() { --m_RefCount; }
		// FOLDED: fn_19019
		// FOLDED: fn_19083
		// OFFSET: 0x00704DC8
		// FUNCTION: fn_19435
		virtual int GetRefCount() { return m_RefCount; }

		int m_RefCount;
	};

	// OFFSET: 0x00703775
	// FUNCTION: fn_19366
	// OFFSET: 0x007037AF
	// FUNCTION: fn_19367
	// OFFSET: 0x007037E9
	// FUNCTION: fn_19368
	// OFFSET: 0x00703823
	// FUNCTION: fn_19369
	// OFFSET: 0x0070385D
	// FUNCTION: fn_19370
	// OFFSET: 0x00703897
	// FUNCTION: fn_19371
	CRecycleARItemObjectPool() {}
	virtual ~CRecycleARItemObjectPool();

	bool Init();  // 0x7050ac: the first ones
	CObject* Alloc();  // 0x7046b7: more at each call until there are enough; NULL: none could be made
	void Free(T* in_pObject);  // 0x5998cf
	int GetTotalCount() const;  // 0x6bf2bf
	int GetFreeCount() const;

private:
	enum { ENOUGH_COUNT = 1000, ADD_COUNT = 100, INIT_ROUNDS = 10 };

	std::set<T*> m_All;  // +0x4
	std::deque<T*> m_Free;  // +0xc
};

// OFFSET: 0x00703A81
// FUNCTION: fn_19379
// OFFSET: 0x00703B20
// FUNCTION: fn_19380
// OFFSET: 0x00703BBF
// FUNCTION: fn_19381
// OFFSET: 0x00703C5E
// FUNCTION: fn_19382
// OFFSET: 0x00703CFD
// FUNCTION: fn_19383
// OFFSET: 0x00703D9C
// FUNCTION: fn_19384
template <class T>
CRecycleARItemObjectPool<T>::~CRecycleARItemObjectPool()
{
	for (typename std::set<T*>::iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete *iter;
	m_All.clear();
	m_Free.clear();
}

// OFFSET: 0x00704DFD
// FUNCTION: fn_19439
// OFFSET: 0x00704EA8
// FUNCTION: fn_19440
// OFFSET: 0x00704F56
// FUNCTION: fn_19441
// OFFSET: 0x00705001
// FUNCTION: fn_19442
// OFFSET: 0x007050AC
// FUNCTION: fn_19443
// OFFSET: 0x00705157
// FUNCTION: fn_19444
template <class T>
bool CRecycleARItemObjectPool<T>::Init()
{
	if (!m_All.empty() || !m_Free.empty())
		return false;
	for (int round = 1; round <= INIT_ROUNDS; ++round)
	{
		for (int i = 0; i < ADD_COUNT; ++i)
		{
			CObject* const object = new(std::nothrow) CObject();
			if (object == NULL)
				return false;
			if (m_All.insert(object).second)
				m_Free.push_back(object);
		}
	}
	return m_Free.size() >= ENOUGH_COUNT;
}

// OFFSET: 0x007046B7
// FUNCTION: fn_19420
// OFFSET: 0x00704766
// FUNCTION: fn_19421
// OFFSET: 0x00704818
// FUNCTION: fn_19422
// OFFSET: 0x007048C7
// FUNCTION: fn_19423
// OFFSET: 0x00704976
// FUNCTION: fn_19424
// OFFSET: 0x00704A25
// FUNCTION: fn_19425
template <class T>
typename CRecycleARItemObjectPool<T>::CObject* CRecycleARItemObjectPool<T>::Alloc()
{
	if (m_Free.size() <= ENOUGH_COUNT)
	{
		for (int i = 0; i < ADD_COUNT; ++i)
		{
			CObject* const object = new(std::nothrow) CObject();
			if (object != NULL && m_All.insert(object).second)
				m_Free.push_back(object);
		}
	}
	if (m_Free.empty())
		return NULL;
	CObject* const object = static_cast<CObject*>(m_Free.front());
	m_Free.pop_front();
	object->m_RefCount = 0;
	return object;
}

template <class T>
void CRecycleARItemObjectPool<T>::Free(T* in_pObject)
{
	CObject* const object = static_cast<CObject*>(in_pObject);
	if (m_All.find(object) != m_All.end())
		m_Free.push_back(object);
}

// OFFSET: 0x006BF2BF
// FUNCTION: fn_17574
template <class T>
int CRecycleARItemObjectPool<T>::GetTotalCount() const
{
	return m_All.size();
}

// FOLDED: fn_01172
template <class T>
int CRecycleARItemObjectPool<T>::GetFreeCount() const
{
	return m_Free.size();
}

class CRecycleARItemMgr : public CRemainderProcess  // 0xd0 bytes, virtual table 0x876290
{
public:
	static bool CreateInstance();  // 0x704c5c
	static void DestroyInstance();  // 0x704ce2
	static CRecycleARItemMgr* GetObj() { return m_cpSelf; }

	virtual void Process();  // 0x70528f: counts the items for the window
	virtual std::string GetName() const;  // 0x704d79

	CARItemPtr AllocBlankInventoryItem(const int in_Type);  // 0x704ad4, INVENTORYITEMTYPE_*
	CARItemPtr AllocInventoryItem(const ITEMID in_ITID, const short in_Count);  // 0x704b70
	void Free(IVItItem* in_pItem);  // 0x704cfb
	int GetFreeCount() const;  // 0x704dac
	int GetTotalCount() const;  // 0x704dba

private:
	// OFFSET: 0x007039F1
	// FUNCTION: fn_19378
	CRecycleARItemMgr() : m_TotalCount(0), m_FreeCount(0), m_bOK(true) {}  // 0x7039f1
	// OFFSET: 0x00703F1D
	// FUNCTION: fn_19388
	virtual ~CRecycleARItemMgr() {}
	bool Init();  // 0x705202

private:
	static CRecycleARItemMgr* m_cpSelf;  // 0x97f840

	CRecycleARItemObjectPool<IVItNormalItem> m_NormalPool;  // +0x4
	CRecycleARItemObjectPool<IVItNormalArrowItem> m_ArrowPool;  // +0x24
	CRecycleARItemObjectPool<IVItEquipItem> m_EquipPool;  // +0x44
	CRecycleARItemObjectPool<IVItQuestItem> m_QuestPool;  // +0x64
	CRecycleARItemObjectPool<IVItCashPointItem> m_CashPointPool;  // +0x84
	CRecycleARItemObjectPool<IVItMoneyItem> m_MoneyPool;  // +0xa4
	int m_TotalCount;  // +0xc4
	int m_FreeCount;  // +0xc8
	bool m_bOK;  // +0xcc
};
