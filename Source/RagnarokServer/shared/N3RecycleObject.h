// N3RecycleObjectPool<T>: objects for use again (ASB7 0x430189, 0x430a9c, 0x431bf6, 0x4303b6). ASB7 only; NRecycleObject.h
// is its newer form. The class names are Gravity's (RTTI), the names of members and methods are ours.
#pragma once

#include <windows.h>
#include <deque>
#include <new>
#include <set>
#include "N3SyncObject.h"

class N3RecycleObject  // virtual table 0x81605c
{
public:
	virtual void Init() = 0;
	virtual ~N3RecycleObject() {}
};

template <typename T> class N3RecycleObjectPool  // 0x3c bytes, virtual table 0x816074
{
public:
	// OFFSET: 0x00430189
	// FUNCTION: fn_01538
	N3RecycleObjectPool(const unsigned int in_Min) : m_Min(in_Min)  // 0x430189
	{
		InitializeCriticalSection(&m_CS);
	}
	// OFFSET: 0x004303B6
	// FUNCTION: fn_01544
	virtual ~N3RecycleObjectPool()  // 0x4303b6
	{
		Destroy();
		DeleteCriticalSection(&m_CS);
	}

	T* Alloc();
	void Free(T* in_pObject);

private:
	void Destroy();

	std::set<T*> m_All;  // +0x4
	std::deque<T*> m_Free;  // +0xc
	CRITICAL_SECTION m_CS;  // +0x20
	const unsigned int m_Min;  // +0x38: so many stay free
};

// OFFSET: 0x00430A9C
// FUNCTION: fn_01561
template <typename T> T* N3RecycleObjectPool<T>::Alloc()  // 0x430a9c
{
	N3SyncObject sync(m_CS);
	T* object;
	if (m_Free.size() > m_Min)
	{
		object = m_Free.front();
		m_Free.pop_front();
		object->Init();
	}
	else
	{
		object = new(std::nothrow) T();
		if (object != NULL)
		{
			object->Init();
			m_All.insert(object);
		}
	}
	return object;
}

// OFFSET: 0x00431BF6
// FUNCTION: fn_01582
template <typename T> void N3RecycleObjectPool<T>::Free(T* in_pObject)  // 0x431bf6
{
	N3SyncObject sync(m_CS);
	const T* const object = in_pObject;
	if (m_All.end() != m_All.find(const_cast<T*>(object)))
		m_Free.push_back(const_cast<T*>(object));
}

// OFFSET: 0x00431B52
// FUNCTION: fn_01579
template <typename T> void N3RecycleObjectPool<T>::Destroy()  // 0x431b52
{
	for (typename std::set<T*>::const_iterator iter = m_All.begin(); iter != m_All.end(); ++iter)
		delete *iter;
	m_All.clear();
	m_Free.clear();
}
