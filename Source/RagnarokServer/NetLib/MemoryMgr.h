// CMemoryMgr: the zone's memory pool (NetLib/MemoryMgr.h), as the base build's PDB and code have it: a pool of
// lcMemory entries, each an object made by Init and a used flag, guarded by an N3SyncObject. The lobby server's copy
// is an older revision (a map of objects).
#ifndef __MEMORYMGR_H
#define __MEMORYMGR_H

#include <windows.h>
#include <new>
#include "../shared/N3SyncObject.h"

template<class T>
class CMemoryMgr
{
	class lcMemory
	{
	public:
		T* m_pObject;
		bool m_bUsed;

	public:
		// OFFSET: 0x0047A503
		// FUNCTION: fn_03570
		// OFFSET: 0x0053E279
		// FUNCTION: fn_06678
		// OFFSET: 0x00597EAF
		// FUNCTION: fn_08702
		// OFFSET: 0x00597EC0
		// FUNCTION: fn_08703
		// OFFSET: 0x005A3988
		// FUNCTION: fn_09067
		// OFFSET: 0x0069CDB9
		// FUNCTION: fn_16875
		// OFFSET: 0x00724D62
		// FUNCTION: fn_20301
		// OFFSET: 0x0075C03E
		// FUNCTION: fn_22154
		// OFFSET: 0x0075C04F
		// FUNCTION: fn_22155
		// OFFSET: 0x0075C060
		// FUNCTION: fn_22156
		// OFFSET: 0x0075C071
		// FUNCTION: fn_22157
		lcMemory() : m_pObject(NULL), m_bUsed(false) {}
		// OFFSET: 0x0047A617
		// FUNCTION: fn_03573
		// OFFSET: 0x0053E955
		// FUNCTION: fn_06697
		// OFFSET: 0x0059819F
		// FUNCTION: fn_08708
		// OFFSET: 0x005981A6
		// FUNCTION: fn_08709
		// OFFSET: 0x005A3A93
		// FUNCTION: fn_09070
		// OFFSET: 0x0069CE6C
		// FUNCTION: fn_16877
		// OFFSET: 0x00724E80
		// FUNCTION: fn_20304
		// OFFSET: 0x0075C3C2
		// FUNCTION: fn_22163
		// OFFSET: 0x0075C3C9
		// FUNCTION: fn_22164
		// OFFSET: 0x0075C3D0
		// FUNCTION: fn_22165
		// OFFSET: 0x0075C3D7
		// FUNCTION: fn_22166
		virtual ~lcMemory() {}
	};

private:
	lcMemory* m_MemoryPool;
	int m_MemoryCnt;
	CRITICAL_SECTION m_cs;

public:
	// --- guild32 additions ---
	int GetFreeSize() const;  // CZGuildMgr::GetOffset calls it out of line (the base build's copy is ICF-folded)
	// --- end guild32 additions ---
	CMemoryMgr();
	virtual ~CMemoryMgr();
	bool Init(int in_Cnt);
	T* Alloc();
	void Free(T* in_pObject);
	void Reset();
	int GetAllocSize() const;
	int GetCapacity() const { return m_MemoryCnt; }
};

// OFFSET: 0x0047A49A
// FUNCTION: fn_03568
// OFFSET: 0x0053D928
// FUNCTION: fn_06651
// OFFSET: 0x00597D6A
// FUNCTION: fn_08698
// OFFSET: 0x00597D89
// FUNCTION: fn_08699
// OFFSET: 0x005A3932
// FUNCTION: fn_09065
// OFFSET: 0x0069CD9A
// FUNCTION: fn_16874
// OFFSET: 0x0075BED8
// FUNCTION: fn_22149
// OFFSET: 0x0075BEF7
// FUNCTION: fn_22150
// OFFSET: 0x0075BF16
// FUNCTION: fn_22151
// OFFSET: 0x0075BF35
// FUNCTION: fn_22152
template<class T>
CMemoryMgr<T>::CMemoryMgr() : m_MemoryPool(NULL), m_MemoryCnt(0)
{
	InitializeCriticalSection(&m_cs);
}

// OFFSET: 0x0047A514
// FUNCTION: fn_03571
// OFFSET: 0x0053E28A
// FUNCTION: fn_06679
// OFFSET: 0x00597ED1
// FUNCTION: fn_08704
// OFFSET: 0x00597F6E
// FUNCTION: fn_08705
// OFFSET: 0x005A3999
// FUNCTION: fn_09068
// OFFSET: 0x0069CDCA
// FUNCTION: fn_16876
// OFFSET: 0x00724D73
// FUNCTION: fn_20302
// OFFSET: 0x0075C082
// FUNCTION: fn_22158
// OFFSET: 0x0075C124
// FUNCTION: fn_22159
// OFFSET: 0x0075C1C6
// FUNCTION: fn_22160
// OFFSET: 0x0075C268
// FUNCTION: fn_22161
template<class T>
CMemoryMgr<T>::~CMemoryMgr()
{
	if (m_MemoryPool != NULL)
	{
		for (int i = 0; i < m_MemoryCnt; ++i)
		{
			if (m_MemoryPool[i].m_pObject != NULL)
			{
				delete m_MemoryPool[i].m_pObject;
				m_MemoryPool[i].m_pObject = NULL;
			}
		}
		delete[] m_MemoryPool;
		m_MemoryPool = NULL;
	}
	DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x0047A8D9
// FUNCTION: fn_03583
// OFFSET: 0x00540A97
// FUNCTION: fn_06769
// OFFSET: 0x0059A7EC
// FUNCTION: fn_08779
// OFFSET: 0x0059A8FF
// FUNCTION: fn_08780
// OFFSET: 0x005A3EF4
// FUNCTION: fn_09086
// OFFSET: 0x0069CF15
// FUNCTION: fn_16880
// OFFSET: 0x007251FD
// FUNCTION: fn_20311
// OFFSET: 0x0075D086
// FUNCTION: fn_22216
// OFFSET: 0x0075D17D
// FUNCTION: fn_22217
// OFFSET: 0x0075D274
// FUNCTION: fn_22218
// OFFSET: 0x0075D36B
// FUNCTION: fn_22219
template<class T>
bool CMemoryMgr<T>::Init(int in_Cnt)
{
	NSYSTEM::NSyncObject sync(m_cs);

	if (m_MemoryPool != NULL)
	{
		delete[] m_MemoryPool;
		m_MemoryPool = NULL;
	}

	m_MemoryCnt = in_Cnt;
	m_MemoryPool = new(std::nothrow) lcMemory[m_MemoryCnt];
	if (m_MemoryPool == NULL)
	{
		m_MemoryCnt = 0;
		return false;
	}

	for (int i = 0; i < m_MemoryCnt; ++i)
	{
		m_MemoryPool[i].m_pObject = new(std::nothrow) T;
		if (m_MemoryPool[i].m_pObject == NULL)
			return false;
	}

	return true;
}

// OFFSET: 0x0047A6E2
// FUNCTION: fn_03577
template<class T>
T* CMemoryMgr<T>::Alloc()
{
	NSYSTEM::NSyncObject sync(m_cs);

	for (int i = 0; i < m_MemoryCnt; ++i)
	{
		if (m_MemoryPool[i].m_bUsed != true)
		{
			m_MemoryPool[i].m_bUsed = true;
			return m_MemoryPool[i].m_pObject;
		}
	}

	return NULL;
}

// Free's callers in the base build keep it entered 8-aligned: CGuild::ClearAll and its Delete*Info pad their frames,
// CIVItItemFactory::FreeInventoryItem pushes a pad. LTCG does that when a function with a frame (here the lock's EH
// frame) has a local of an 8-aligned type, even one the optimizer drops: the 64-bit local below changes no byte of
// Free and makes its callers pad as the base build's do. What
// Gravity's local was is lost.
// OFFSET: 0x0047A82B
// FUNCTION: fn_03580
template<class T>
void CMemoryMgr<T>::Free(T* in_pObject)
{
	NSYSTEM::NSyncObject sync(m_cs);
	__int64 alignmentNeed = 0;

	for (int i = 0; i < m_MemoryCnt; ++i)
	{
		if (m_MemoryPool[i].m_pObject == in_pObject)
		{
			m_MemoryPool[i].m_bUsed = false;
			break;
		}
	}
}

// OFFSET: 0x0047AB26
// FUNCTION: fn_03588
template<class T>
void CMemoryMgr<T>::Reset()
{
	NSYSTEM::NSyncObject sync(m_cs);

	for (int i = 0; i < m_MemoryCnt; ++i)
		m_MemoryPool[i].m_bUsed = false;
}

// OFFSET: 0x00599A3F
// FUNCTION: fn_08754
template<class T>
int CMemoryMgr<T>::GetAllocSize() const
{
	NSYSTEM::NSyncObject sync(const_cast<CRITICAL_SECTION&>(m_cs));

	int count = 0;
	for (int i = 0; i < m_MemoryCnt; ++i)
	{
		if (m_MemoryPool[i].m_bUsed)
			++count;
	}

	return count;
}

// --- guild32 additions ---
template<class T>
int CMemoryMgr<T>::GetFreeSize() const
{
	NSYSTEM::NSyncObject sync(const_cast<CRITICAL_SECTION&>(m_cs));

	int count = 0;
	for (int i = 0; i < m_MemoryCnt; ++i)
	{
		if (!m_MemoryPool[i].m_bUsed)
			++count;
	}

	return count;
}
// --- end guild32 additions ---

#endif
