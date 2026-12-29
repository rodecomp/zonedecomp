// CObjectRecycleMgr<T>: a singleton pool of T objects: Get takes one from the wastepaper basket (or makes one), Put
// gives it back (or deletes it once the basket holds m_ObjectMaxCnt). Members from the base build's PDB; its header
// in Gravity's tree isn't identified.
#pragma once
#include <list>
#include <new>

template <class T>
class CObjectRecycleMgr
{
protected:
	static CObjectRecycleMgr<T>* m_cpSelf;

private:
	bool m_bOK;
	std::list<T*> m_WastepaperBasket;
	int m_ObjectNewCnt;
	int m_ObjectDeleteCnt;
	const int m_ObjectMaxCnt;

public:
	T* Get();

	// OFFSET: 0x0041DFFA
	// FUNCTION: fn_00888
	// OFFSET: 0x0059BD52
	// FUNCTION: fn_08799
	// OFFSET: 0x006C0FF7
	// FUNCTION: fn_17649
	void Put(T* in_pObject)
	{
		if (in_pObject == NULL)
			return;

		if (m_WastepaperBasket.size() > (unsigned int)m_ObjectMaxCnt)
		{
			++m_ObjectDeleteCnt;
			delete in_pObject;
		}
		else
		{
			m_WastepaperBasket.push_back(in_pObject);
		}
	}

	const bool isOK() const { return m_bOK; }
	const int GetObjectNewCnt() const { return m_ObjectNewCnt; }
	const int GetObjectDeleteCnt() const { return m_ObjectDeleteCnt; }
	const int GetObjectMaxCnt() const { return m_ObjectMaxCnt; }

	static bool CreateInstance(const int in_MaxCnt);
	static void DestoryInstance();
	static CObjectRecycleMgr<T>* Instance() { return m_cpSelf; }

private:
	CObjectRecycleMgr(const int in_MaxCnt);
	~CObjectRecycleMgr();
};

template <class T> CObjectRecycleMgr<T>* CObjectRecycleMgr<T>::m_cpSelf;

// outside the class, so it is not inline: the original calls Get even where it has one caller
// OFFSET: 0x0041DB3F
// FUNCTION: fn_00880
// OFFSET: 0x0041DB98
// FUNCTION: fn_00881
// OFFSET: 0x0041DBF1
// FUNCTION: fn_00882
// OFFSET: 0x0041E7AB
// FUNCTION: fn_00913
// OFFSET: 0x0041E804
// FUNCTION: fn_00914
// OFFSET: 0x0041E85D
// FUNCTION: fn_00915
// OFFSET: 0x00486E57
// FUNCTION: fn_03856
// OFFSET: 0x00486EB0
// FUNCTION: fn_03857
// OFFSET: 0x00486F09
// FUNCTION: fn_03858
// OFFSET: 0x00486F65
// FUNCTION: fn_03859
// OFFSET: 0x00486FC1
// FUNCTION: fn_03860
// OFFSET: 0x0048701D
// FUNCTION: fn_03861
// OFFSET: 0x00487079
// FUNCTION: fn_03862
// OFFSET: 0x004870D2
// FUNCTION: fn_03863
// OFFSET: 0x0048712B
// FUNCTION: fn_03864
// OFFSET: 0x00487184
// FUNCTION: fn_03865
// OFFSET: 0x00511809
// FUNCTION: fn_05878
// OFFSET: 0x005999E3
// FUNCTION: fn_08753
// OFFSET: 0x0067D8BB
// FUNCTION: fn_15944
// OFFSET: 0x006BDF87
// FUNCTION: fn_17517
// OFFSET: 0x006BDFE0
// FUNCTION: fn_17518
// OFFSET: 0x006BE0EB
// FUNCTION: fn_17521
// OFFSET: 0x006BE144
// FUNCTION: fn_17522
// OFFSET: 0x006BE039
// FUNCTION: fn_17519
// OFFSET: 0x006BE092
// FUNCTION: fn_17520
// OFFSET: 0x006C0914
// FUNCTION: fn_17635
// OFFSET: 0x006C096D
// FUNCTION: fn_17636
// OFFSET: 0x006C09C6
// FUNCTION: fn_17637
// OFFSET: 0x006C0A1F
// FUNCTION: fn_17638
// OFFSET: 0x00748DFE
// FUNCTION: fn_21382
template <class T>
T* CObjectRecycleMgr<T>::Get()
{
	if (m_WastepaperBasket.empty())
	{
		++m_ObjectNewCnt;
		return new (std::nothrow) T();
	}

	T* object = m_WastepaperBasket.front();
	m_WastepaperBasket.pop_front();
	return object;
}

// OFFSET: 0x0068773B
// FUNCTION: fn_16256
template <class T>
CObjectRecycleMgr<T>::CObjectRecycleMgr(const int in_MaxCnt)
	: m_ObjectNewCnt(0), m_ObjectDeleteCnt(0), m_ObjectMaxCnt(in_MaxCnt)
{
	m_bOK = false;
	m_bOK = true;
}

// OFFSET: 0x0068795D
// FUNCTION: fn_16263
// OFFSET: 0x006879C2
// FUNCTION: fn_16264
// OFFSET: 0x00687A28
// FUNCTION: fn_16265
template <class T>
CObjectRecycleMgr<T>::~CObjectRecycleMgr()
{
	for (typename std::list<T*>::iterator iter = m_WastepaperBasket.begin(); iter != m_WastepaperBasket.end(); ++iter)
	{
		if (*iter != NULL)
			delete *iter;
	}
}

// OFFSET: 0x00687CE4
// FUNCTION: fn_16276
// OFFSET: 0x00687D5B
// FUNCTION: fn_16277
// OFFSET: 0x00687DD2
// FUNCTION: fn_16278
// OFFSET: 0x00687E49
// FUNCTION: fn_16279
// OFFSET: 0x00687EC0
// FUNCTION: fn_16280
// OFFSET: 0x00687F37
// FUNCTION: fn_16281
// OFFSET: 0x00687FAE
// FUNCTION: fn_16282
// OFFSET: 0x00688025
// FUNCTION: fn_16283
// OFFSET: 0x0068809C
// FUNCTION: fn_16284
// OFFSET: 0x00688113
// FUNCTION: fn_16285
// OFFSET: 0x0068818A
// FUNCTION: fn_16286
// OFFSET: 0x00688201
// FUNCTION: fn_16287
// OFFSET: 0x00688278
// FUNCTION: fn_16288
// OFFSET: 0x006882EF
// FUNCTION: fn_16289
// OFFSET: 0x00688366
// FUNCTION: fn_16290
// OFFSET: 0x006883DD
// FUNCTION: fn_16291
// OFFSET: 0x00688454
// FUNCTION: fn_16292
// OFFSET: 0x006884CB
// FUNCTION: fn_16293
// OFFSET: 0x00688542
// FUNCTION: fn_16294
// OFFSET: 0x00688795
// FUNCTION: fn_16299
// OFFSET: 0x0068880C
// FUNCTION: fn_16300
// OFFSET: 0x00688883
// FUNCTION: fn_16301
// OFFSET: 0x006888FA
// FUNCTION: fn_16302
// OFFSET: 0x00688971
// FUNCTION: fn_16303
// OFFSET: 0x006889E8
// FUNCTION: fn_16304
// OFFSET: 0x00688A5F
// FUNCTION: fn_16305
// OFFSET: 0x006886A7
// FUNCTION: fn_16297
// OFFSET: 0x006885B9
// FUNCTION: fn_16295
// OFFSET: 0x00688630
// FUNCTION: fn_16296
// OFFSET: 0x0068871E
// FUNCTION: fn_16298
template <class T>
bool CObjectRecycleMgr<T>::CreateInstance(const int in_MaxCnt)
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new (std::nothrow) CObjectRecycleMgr<T>(in_MaxCnt);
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

// OFFSET: 0x00688CDA
// FUNCTION: fn_16318
// OFFSET: 0x00688BB2
// FUNCTION: fn_16310
// OFFSET: 0x00688C46
// FUNCTION: fn_16314
// OFFSET: 0x00688BFC
// FUNCTION: fn_16312
// OFFSET: 0x00688C21
// FUNCTION: fn_16313
// OFFSET: 0x00688BD7
// FUNCTION: fn_16311
// OFFSET: 0x00688E02
// FUNCTION: fn_16326
// OFFSET: 0x00688E27
// FUNCTION: fn_16327
// OFFSET: 0x00688B8D
// FUNCTION: fn_16309
// OFFSET: 0x00688B43
// FUNCTION: fn_16307
// OFFSET: 0x00688D49
// FUNCTION: fn_16321
// OFFSET: 0x00688C90
// FUNCTION: fn_16316
// OFFSET: 0x00688CFF
// FUNCTION: fn_16319
// OFFSET: 0x00688C6B
// FUNCTION: fn_16315
// OFFSET: 0x00688DDD
// FUNCTION: fn_16325
template <class T>
void CObjectRecycleMgr<T>::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
