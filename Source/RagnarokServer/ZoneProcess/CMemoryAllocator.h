// CMemoryAllocator<T>: a pool of T allocated once and reused, each marked in use or free (the base build's PDB; its
// code is the instance SSIListBase.obj keeps). GetFreeSize and GetAllocSize have no code in the base build. The members
// are defined outside the class without `inline`: the base build calls them all, the constructor and AllFree too.
#pragma once

#include <map>
#include <new>

template <typename T> class CMemoryAllocator
{
public:
	CMemoryAllocator();
	virtual ~CMemoryAllocator();

	T* Alloc();
	void Free(T* in_data);
	int GetFreeSize();
	int GetAllocSize();
	void AllFree();

private:
	std::map<T*, bool> m_list;
};

template <typename T> CMemoryAllocator<T>::CMemoryAllocator()
{
}

template <typename T> CMemoryAllocator<T>::~CMemoryAllocator()
{
	AllFree();
}

template <typename T> T* CMemoryAllocator<T>::Alloc()
{
	for (typename std::map<T*, bool>::iterator iter = m_list.begin(); iter != m_list.end(); ++iter)
	{
		if (iter->second == false)
		{
			iter->second = true;
			return iter->first;
		}
	}

	T* data = new (std::nothrow) T;
	if (data == NULL)
		return NULL;

	m_list[data] = true;
	return data;
}

template <typename T> void CMemoryAllocator<T>::Free(T* in_data)
{
	if (in_data == NULL)
		return;

	typename std::map<T*, bool>::iterator iter = m_list.find(in_data);
	if (iter != m_list.end())
		iter->second = false;
}

// a const_iterator: iterator's begin() converted puts the node in ecx and the head in eax, as in the base build
template <typename T> void CMemoryAllocator<T>::AllFree()
{
	for (typename std::map<T*, bool>::const_iterator iter = m_list.begin(); iter != m_list.end(); ++iter)
		delete iter->first;
	m_list.clear();
}
