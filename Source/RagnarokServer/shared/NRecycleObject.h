// Objects that are made once and used again, by the name of their pool (ASB7). The class names are the target's (RTTI
// at 0x86af58, 0x86ef08 and 0x86ef18); the members' names are ours. ASB7 only.
#pragma once
#include "../ZoneProcess/AegisBuilds.h"

#include <windows.h>
#include <algorithm>
#include <deque>
#include <hash_map>
#include <list>
#include <new>
#include <string>
#include "N3SyncObject.h"

class NRecycleObject
{
public:
	NRecycleObject(const std::string in_Name);  // 0x6c579a
	virtual void Reset() = 0;  // called each time the pool gives the object out
	virtual ~NRecycleObject() {}  // 0x6c58f1

	const std::string GetName() const;

private:
	const std::string m_Name;  // +4, its pool's
};

class NRecycleObjectPoolInter
{
public:
	virtual NRecycleObject* Alloc() = 0;  // NULL: no memory
	virtual bool Free(NRecycleObject* in_pObject) = 0;  // false: not made here
	virtual ~NRecycleObjectPoolInter() {}
};

// The pool of one class (0x40 bytes). A free object is used again only once in_Max of them are free; until then a new
// one is made.
template <typename T> class NRecycleObjectPool : public NRecycleObjectPoolInter
{
public:
	// OFFSET: 0x006E1484
	// FUNCTION: fn_18574
	// OFFSET: 0x006E14E9
	// FUNCTION: fn_18575
	// OFFSET: 0x006E154E
	// FUNCTION: fn_18576
	// OFFSET: 0x006E15B3
	// FUNCTION: fn_18577
	// OFFSET: 0x006E1618
	// FUNCTION: fn_18578
	// OFFSET: 0x006E167D
	// FUNCTION: fn_18579
	// OFFSET: 0x006E16E2
	// FUNCTION: fn_18580
	// OFFSET: 0x006E1747
	// FUNCTION: fn_18581
	// OFFSET: 0x006E17AC
	// FUNCTION: fn_18582
	// OFFSET: 0x006E1811
	// FUNCTION: fn_18583
	// OFFSET: 0x006E1876
	// FUNCTION: fn_18584
	// OFFSET: 0x006E18DB
	// FUNCTION: fn_18585
	// OFFSET: 0x006E1940
	// FUNCTION: fn_18586
	// OFFSET: 0x006E19A5
	// FUNCTION: fn_18587
	// OFFSET: 0x006E1A0A
	// FUNCTION: fn_18588
	// OFFSET: 0x006E1A6F
	// FUNCTION: fn_18589
	// OFFSET: 0x006E1AD4
	// FUNCTION: fn_18590
	// OFFSET: 0x006E1B39
	// FUNCTION: fn_18591
	// OFFSET: 0x006E1B9E
	// FUNCTION: fn_18592
	// OFFSET: 0x006E1C03
	// FUNCTION: fn_18593
	// OFFSET: 0x006E1C68
	// FUNCTION: fn_18594
	// OFFSET: 0x006E1CCD
	// FUNCTION: fn_18595
	// OFFSET: 0x006E1D32
	// FUNCTION: fn_18596
	// OFFSET: 0x006E1D97
	// FUNCTION: fn_18597
	// OFFSET: 0x006E1DFC
	// FUNCTION: fn_18598
	// OFFSET: 0x006E1E61
	// FUNCTION: fn_18599
	// OFFSET: 0x006E1EC6
	// FUNCTION: fn_18600
	// OFFSET: 0x006E1F2B
	// FUNCTION: fn_18601
	// OFFSET: 0x006E1F90
	// FUNCTION: fn_18602
	// OFFSET: 0x006E1FF5
	// FUNCTION: fn_18603
	// OFFSET: 0x006E205A
	// FUNCTION: fn_18604
	// OFFSET: 0x006E20BF
	// FUNCTION: fn_18605
	// OFFSET: 0x006E2124
	// FUNCTION: fn_18606
	// OFFSET: 0x006E2189
	// FUNCTION: fn_18607
	// OFFSET: 0x006E21EE
	// FUNCTION: fn_18608
	NRecycleObjectPool(const unsigned int in_Max) : m_Max(in_Max)  // 0x6e1484 and 34 more
	{
		m_bOK = false;
		InitializeCriticalSection(&m_CS);
		m_bOK = true;
	}
	// OFFSET: 0x006E3BCB
	// FUNCTION: fn_18684
	// OFFSET: 0x006E3C66
	// FUNCTION: fn_18685
	// OFFSET: 0x006E3D04
	// FUNCTION: fn_18686
	// OFFSET: 0x006E3D9F
	// FUNCTION: fn_18687
	// OFFSET: 0x006E3E3A
	// FUNCTION: fn_18688
	// OFFSET: 0x006E3ED5
	// FUNCTION: fn_18689
	// OFFSET: 0x006E3F70
	// FUNCTION: fn_18690
	// OFFSET: 0x006E400B
	// FUNCTION: fn_18691
	// OFFSET: 0x006E40A9
	// FUNCTION: fn_18692
	// OFFSET: 0x006E4144
	// FUNCTION: fn_18693
	// OFFSET: 0x006E41E2
	// FUNCTION: fn_18694
	// OFFSET: 0x006E4280
	// FUNCTION: fn_18695
	// OFFSET: 0x006E431E
	// FUNCTION: fn_18696
	// OFFSET: 0x006E43B9
	// FUNCTION: fn_18697
	// OFFSET: 0x006E4454
	// FUNCTION: fn_18698
	// OFFSET: 0x006E44EF
	// FUNCTION: fn_18699
	// OFFSET: 0x006E458A
	// FUNCTION: fn_18700
	// OFFSET: 0x006E4625
	// FUNCTION: fn_18701
	// OFFSET: 0x006E46C0
	// FUNCTION: fn_18702
	// OFFSET: 0x006E475B
	// FUNCTION: fn_18703
	// OFFSET: 0x006E47F6
	// FUNCTION: fn_18704
	// OFFSET: 0x006E4891
	// FUNCTION: fn_18705
	// OFFSET: 0x006E492C
	// FUNCTION: fn_18706
	// OFFSET: 0x006E49CA
	// FUNCTION: fn_18707
	// OFFSET: 0x006E4A68
	// FUNCTION: fn_18708
	// OFFSET: 0x006E4B03
	// FUNCTION: fn_18709
	// OFFSET: 0x006E4BA1
	// FUNCTION: fn_18710
	// OFFSET: 0x006E4C3F
	// FUNCTION: fn_18711
	// OFFSET: 0x006E4CDD
	// FUNCTION: fn_18712
	// OFFSET: 0x006E4D78
	// FUNCTION: fn_18713
	// OFFSET: 0x006E4E13
	// FUNCTION: fn_18714
	// OFFSET: 0x006E4EAE
	// FUNCTION: fn_18715
	// OFFSET: 0x006E4F49
	// FUNCTION: fn_18716
	// OFFSET: 0x006E4FE4
	// FUNCTION: fn_18717
	// OFFSET: 0x006E5082
	// FUNCTION: fn_18718
	virtual NRecycleObject* Alloc()  // 0x6e3bcb and 34 more
	{
		N3SyncObject sync(m_CS);
		if (m_FreeList.size() < m_Max)
		{
			T* object = new (std::nothrow) T;
			if (object == NULL)
				return NULL;
			m_List.push_back(object);
			object->Reset();
			return object;
		}
		NRecycleObject* object = m_FreeList.front();
		m_FreeList.pop_front();
		object->Reset();
		return object;
	}
	// OFFSET: 0x006E5C21
	// FUNCTION: fn_18721
	virtual bool Free(NRecycleObject* in_pObject)  // 0x6e5c21
	{
		N3SyncObject sync(m_CS);
		if (in_pObject == NULL)
			return false;
		if (std::find(m_List.begin(), m_List.end(), in_pObject) == m_List.end())
			return false;
		m_FreeList.push_back(in_pObject);
		return true;
	}
	virtual ~NRecycleObjectPool()  // 0x6e2292
	{
		for (std::list<NRecycleObject*>::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
			delete *iter;
		DeleteCriticalSection(&m_CS);
	}

private:
	bool m_bOK;  // +4
	std::deque<NRecycleObject*> m_FreeList;  // +8
	std::list<NRecycleObject*> m_List;  // +0x1c: all that were made, free or not
	const unsigned int m_Max;  // +0x24
	CRITICAL_SECTION m_CS;  // +0x28
};

// the pools by name
class NRecycleObjectPoolMgr
{
public:
	// OFFSET: 0x0076EA10
	// FUNCTION: fn_22495
	NRecycleObjectPoolMgr() { m_bOK = true; }  // 0x76ea10
	virtual NRecycleObject* Alloc(const std::string in_Name);  // 0x76eab1; NULL: no such pool, or no memory
	virtual bool Free(const std::string in_Name, NRecycleObject* in_pObject);  // 0x76eafb
	virtual ~NRecycleObjectPoolMgr();  // 0x76ea43

protected:
	bool m_bOK;  // +4
	stdext::hash_map<std::string, NRecycleObjectPoolInter*> m_PoolMap;  // +8
};
