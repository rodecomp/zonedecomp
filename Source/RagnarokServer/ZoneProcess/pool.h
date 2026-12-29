// pool<T> (base build PDB: NpcSvr.cpp's, for the NPC events): objects made on demand and handed out again after Free;
// the map says which are in use. The pool deletes what it made.
#pragma once
#include <map>

template <class T>
class pool
{
public:
	// OFFSET: 0x00736CE1
	// FUNCTION: fn_20744
	~pool()
	{
		for (typename std::map<T*, bool>::iterator iter = m_TMap.begin(); iter != m_TMap.end(); ++iter)
		{
			delete iter->first;
		}
	}

	// OFFSET: 0x00736EAF
	// FUNCTION: fn_20747
	T* Alloc()
	{
		typename std::map<T*, bool>::iterator iter = m_TMap.begin();
		for (; iter != m_TMap.end(); ++iter)
		{
			if (!iter->second)
				break;
		}
		T* object;
		if (iter == m_TMap.end())
		{
			object = new T;
			m_TMap[object] = true;
		}
		else
		{
			object = iter->first;
			iter->second = true;
		}
		return object;
	}

	// OFFSET: 0x00737066
	// FUNCTION: fn_20752
	void Free(T* in_Object)
	{
		typename std::map<T*, bool>::iterator iter = m_TMap.find(in_Object);
		if (iter != m_TMap.end() && iter->second == true)
			iter->second = false;
	}

	// OFFSET: 0x00738198
	// FUNCTION: fn_20761
	void Clear()
	{
		for (typename std::map<T*, bool>::iterator iter = m_TMap.begin(); iter != m_TMap.end(); ++iter)
		{
			delete iter->first;
		}
		m_TMap.clear();
	}

public:
	std::map<T*, bool> m_TMap;
};
