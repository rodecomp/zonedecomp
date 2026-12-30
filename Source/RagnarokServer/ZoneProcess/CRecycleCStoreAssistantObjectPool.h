// CRecycleCStoreAssistantObjectPool<T>: the pool of the store assistants (ASB7 0x597da8, 0x598720, 0x599818, 0x59800b).
// ASB7 only. The class name is Gravity's (RTTI), the names of members and methods are ours.
#pragma once
#include "AegisBuilds.h"

#include <deque>
#include <new>
#include <set>

template <class T>
class CRecycleCStoreAssistantObjectPool  // 0x20 bytes, virtual table 0x82eb7c
{
public:
	// OFFSET: 0x00597DA8
	// FUNCTION: fn_08700
	CRecycleCStoreAssistantObjectPool() {}
	virtual ~CRecycleCStoreAssistantObjectPool();

	T* Alloc();  // makes ADD_COUNT more at each call until there are enough; NULL: none could be made
	void Free(T* in_pObject);

private:
	enum { ENOUGH_COUNT = 1000, ADD_COUNT = 100 };

	std::set<T*> m_All;  // +0x4
	std::deque<T*> m_Free;  // +0xc
};

// OFFSET: 0x0059800B
// FUNCTION: fn_08706
template <class T>
CRecycleCStoreAssistantObjectPool<T>::~CRecycleCStoreAssistantObjectPool()
{
	for (typename std::set<T*>::iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete *iter;
	m_All.clear();
	m_Free.clear();
}

// OFFSET: 0x00598720
// FUNCTION: fn_08720
template <class T>
T* CRecycleCStoreAssistantObjectPool<T>::Alloc()
{
	if (m_Free.size() <= ENOUGH_COUNT)
	{
		for (int i = 0; i < ADD_COUNT; ++i)
		{
			T* object = new(std::nothrow) T();
			if (object != NULL && m_All.insert(object).second)
				m_Free.push_back(object);
		}
	}
	if (m_Free.empty())
		return NULL;
	T* object = m_Free.front();
	m_Free.pop_front();
	return object;
}

// OFFSET: 0x00599818
// FUNCTION: fn_08751
template <class T>
void CRecycleCStoreAssistantObjectPool<T>::Free(T* in_pObject)
{
	if (m_All.find(in_pObject) != m_All.end())
		m_Free.push_back(in_pObject);
}
