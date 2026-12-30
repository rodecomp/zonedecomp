// ASB6 only (AEGIS_ASB6): the "ADL(Advanced Database Log)": one manager and ten threads write every log record of the
// zone to log.dsn. It replaces the 2013 logs' own CDatabaseLog queues. Class names from ASB6's RTTI and strings; member
// and method names ours unless a string shows them.
#pragma once
#include <windows.h>
#include <deque>
#include <hash_map>
#include <list>
#include <memory>
#include <new>
#include <set>
#include <string>
#include <vector>
#include "N3Inter.h"
#include "N3MessageQueue.h"
#include "N3ODBCCtrl.h"
#include "N3ODBCHandler.h"
#include "N3Object.h"
#include "N3Scheduler.h"
#include "NSystemAsb6.h"
#include "N3Thread.h"

#define ADL_SOURCE(in_File) "ADL(Advanced Database Log)\\" in_File  // the file names in ASB6's error log

// an object of a pool: Init clears it when it goes back. Its class name finds the pool
class CRecycleObject
{
private:
	std::string m_Name;  // +0x4

public:
	// OFFSET: 0x004090B1
	// FUNCTION: fn_00419
	CRecycleObject() : m_Name("") {}
	virtual void Init() = 0;
	// OFFSET: 0x00409172
	// FUNCTION: fn_00422
	virtual ~CRecycleObject() {}

	void SetName(const std::string& in_Name) { m_Name = in_Name; }
	// FOLDED: fn_00152
	std::string GetName() const { return m_Name; }
};

// one record to write
class CLogDBWork : public CRecycleObject
{
public:
	enum { RESULT_OK = 0, RESULT_FAIL = 1 };  // names ours

	int m_Key;  // +0x20: time() when the record was made; also the procedures' last argument

	// OFFSET: 0x00409081
	// FUNCTION: fn_00418
	CLogDBWork() : m_Key(0) {}
	// OFFSET: 0x00409123
	// FUNCTION: fn_00421
	virtual ~CLogDBWork() {}
	// FOLDED: fn_00180
	virtual int Operate(N3ODBCCtrl& in_ODBCCtrl) { return RESULT_OK; }
	int GetKey() const { return m_Key; }
};

class CRecycleObjectMgrInter
{
public:
	virtual void Release(CLogDBWork* in_pObject) = 0;
	// OFFSET: 0x00402500
	// FUNCTION: fn_00119
	virtual ~CRecycleObjectMgrInter() {}
};

// a counted pointer to a record: the last one gives the record back to its pool
class CLogDBWorkPtr
{
private:
	struct REFERENCE
	{
		LONG m_Count;
		CLogDBWork* m_pObject;
		CRecycleObjectMgrInter* m_pMgr;

		REFERENCE(CLogDBWork* in_pObject, CRecycleObjectMgrInter* in_pMgr)
			: m_Count(1), m_pObject(in_pObject), m_pMgr(in_pMgr) {}
		// OFFSET: 0x0040250E
		// FUNCTION: fn_00121
		~REFERENCE()
		{
			if (m_pObject != NULL && m_pMgr != NULL)
			{
				m_pMgr->Release(m_pObject);
				m_pObject = NULL;
			}
		}
	};

	REFERENCE* m_pReference;

public:
	CLogDBWorkPtr() : m_pReference(NULL) {}
	CLogDBWorkPtr(CLogDBWork* in_pObject, CRecycleObjectMgrInter* in_pMgr);
	CLogDBWorkPtr(const CLogDBWorkPtr& in_Other);
	~CLogDBWorkPtr();

	CLogDBWork* get() const { return m_pReference != NULL ? m_pReference->m_pObject : NULL; }
	CLogDBWork* operator->() const { return this->get(); }

private:
	CLogDBWorkPtr& operator=(const CLogDBWorkPtr& in_Other);  // ASB6 has none
};

class CRecycleObjectMemoryPoolInter  // name ours
{
public:
	virtual CLogDBWork* Alloc() = 0;
	virtual void Release(CLogDBWork* in_pObject) = 0;
	// OFFSET: 0x0040581C
	// FUNCTION: fn_00276
	virtual ~CRecycleObjectMemoryPoolInter() {}
};

// the objects of one class: in use and free
template <typename T> class CRecycleObjectMemoryPool : public CRecycleObjectMemoryPoolInter
{
private:
	std::set<T*> m_Used;  // +0x4
	std::deque<T*> m_Free;  // +0x14
	CRITICAL_SECTION m_CS;  // +0x2c

private:
	void Create(int in_Count);
	void Destroy();

public:
	// OFFSET: 0x00404320
	// FUNCTION: fn_00222
	// OFFSET: 0x0040437E
	// FUNCTION: fn_00223
	// OFFSET: 0x004043DC
	// FUNCTION: fn_00224
	// OFFSET: 0x0040443A
	// FUNCTION: fn_00225
	// OFFSET: 0x00404498
	// FUNCTION: fn_00226
	// OFFSET: 0x004044F6
	// FUNCTION: fn_00227
	// OFFSET: 0x00404554
	// FUNCTION: fn_00228
	// OFFSET: 0x004045B2
	// FUNCTION: fn_00229
	// OFFSET: 0x00404610
	// FUNCTION: fn_00230
	// OFFSET: 0x0040466E
	// FUNCTION: fn_00231
	// OFFSET: 0x004046CC
	// FUNCTION: fn_00232
	// OFFSET: 0x0040472A
	// FUNCTION: fn_00233
	// OFFSET: 0x00404788
	// FUNCTION: fn_00234
	// OFFSET: 0x004047E6
	// FUNCTION: fn_00235
	// OFFSET: 0x00404844
	// FUNCTION: fn_00236
	// OFFSET: 0x004048A2
	// FUNCTION: fn_00237
	// OFFSET: 0x00404900
	// FUNCTION: fn_00238
	// OFFSET: 0x0040495E
	// FUNCTION: fn_00239
	// OFFSET: 0x004049BC
	// FUNCTION: fn_00240
	// OFFSET: 0x00404A1A
	// FUNCTION: fn_00241
	// OFFSET: 0x00404A78
	// FUNCTION: fn_00242
	// OFFSET: 0x00404AD6
	// FUNCTION: fn_00243
	CRecycleObjectMemoryPool(int in_Count)
	{
		InitializeCriticalSection(&m_CS);
		this->Create(in_Count);
	}
	~CRecycleObjectMemoryPool();
	// OFFSET: 0x00405C63
	// FUNCTION: fn_00303
	// OFFSET: 0x00405D09
	// FUNCTION: fn_00304
	// OFFSET: 0x00405DAF
	// FUNCTION: fn_00305
	// OFFSET: 0x00405E55
	// FUNCTION: fn_00306
	// OFFSET: 0x00405EFE
	// FUNCTION: fn_00307
	// OFFSET: 0x00405FA7
	// FUNCTION: fn_00308
	// OFFSET: 0x00406050
	// FUNCTION: fn_00309
	// OFFSET: 0x004060F6
	// FUNCTION: fn_00310
	// OFFSET: 0x0040619C
	// FUNCTION: fn_00311
	// OFFSET: 0x00406245
	// FUNCTION: fn_00312
	// OFFSET: 0x004062EB
	// FUNCTION: fn_00313
	// OFFSET: 0x00406391
	// FUNCTION: fn_00314
	// OFFSET: 0x0040643A
	// FUNCTION: fn_00315
	// OFFSET: 0x004064E0
	// FUNCTION: fn_00316
	// OFFSET: 0x00406586
	// FUNCTION: fn_00317
	// OFFSET: 0x0040662F
	// FUNCTION: fn_00318
	// OFFSET: 0x004066D8
	// FUNCTION: fn_00319
	// OFFSET: 0x00406781
	// FUNCTION: fn_00320
	// OFFSET: 0x0040682A
	// FUNCTION: fn_00321
	// OFFSET: 0x004068D3
	// FUNCTION: fn_00322
	// OFFSET: 0x0040697C
	// FUNCTION: fn_00323
	// OFFSET: 0x00406A22
	// FUNCTION: fn_00324
	virtual CLogDBWork* Alloc()
	{
		N2SyncObject sync(m_CS);
		if (m_Free.empty())
		{
			T* object = new (std::nothrow) T;
			if (object != NULL)
			{
				m_Used.insert(object);
				return object;
			}
		}
		else
		{
			T* object = m_Free.front();
			if (object != NULL)
			{
				m_Free.pop_front();
				m_Used.insert(object);
				return object;
			}
		}
		return NULL;
	}
	// OFFSET: 0x004071A7
	// FUNCTION: fn_00326
	virtual void Release(CLogDBWork* in_pObject)
	{
		N2SyncObject sync(m_CS);
		if (in_pObject != NULL)
		{
			in_pObject->Init();
			typename std::set<T*>::iterator iter = m_Used.find(static_cast<T*>(in_pObject));
			if (iter != m_Used.end())
			{
				T* object = *iter;
				m_Used.erase(iter);
				m_Free.push_back(object);
			}
		}
	}
};

// OFFSET: 0x004050A2
// FUNCTION: fn_00258
// OFFSET: 0x00405584
// FUNCTION: fn_00268
// OFFSET: 0x00405507
// FUNCTION: fn_00267
// OFFSET: 0x00404F2B
// FUNCTION: fn_00255
// OFFSET: 0x0040511F
// FUNCTION: fn_00259
// OFFSET: 0x00405390
// FUNCTION: fn_00264
// OFFSET: 0x00405601
// FUNCTION: fn_00269
// OFFSET: 0x00404C3D
// FUNCTION: fn_00249
// OFFSET: 0x00405219
// FUNCTION: fn_00261
// OFFSET: 0x00404CBA
// FUNCTION: fn_00250
// OFFSET: 0x0040519C
// FUNCTION: fn_00260
// OFFSET: 0x00404BC0
// FUNCTION: fn_00248
// OFFSET: 0x00405025
// FUNCTION: fn_00257
// OFFSET: 0x00404EAE
// FUNCTION: fn_00254
// OFFSET: 0x00404DB4
// FUNCTION: fn_00252
// OFFSET: 0x00405296
// FUNCTION: fn_00262
// OFFSET: 0x00404D37
// FUNCTION: fn_00251
// OFFSET: 0x0040548A
// FUNCTION: fn_00266
// OFFSET: 0x0040540D
// FUNCTION: fn_00265
// OFFSET: 0x00405313
// FUNCTION: fn_00263
// OFFSET: 0x00404FA8
// FUNCTION: fn_00256
// OFFSET: 0x00404E31
// FUNCTION: fn_00253
template <typename T> CRecycleObjectMemoryPool<T>::~CRecycleObjectMemoryPool()
{
	this->Destroy();
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00407224
// FUNCTION: fn_00327
// OFFSET: 0x0040729E
// FUNCTION: fn_00328
// OFFSET: 0x00407318
// FUNCTION: fn_00329
// OFFSET: 0x00407392
// FUNCTION: fn_00330
// OFFSET: 0x0040740F
// FUNCTION: fn_00331
// OFFSET: 0x0040748C
// FUNCTION: fn_00332
// OFFSET: 0x00407509
// FUNCTION: fn_00333
// OFFSET: 0x00407583
// FUNCTION: fn_00334
// OFFSET: 0x004075FD
// FUNCTION: fn_00335
// OFFSET: 0x0040767A
// FUNCTION: fn_00336
// OFFSET: 0x004076F4
// FUNCTION: fn_00337
// OFFSET: 0x0040776E
// FUNCTION: fn_00338
// OFFSET: 0x004077EB
// FUNCTION: fn_00339
// OFFSET: 0x00407865
// FUNCTION: fn_00340
// OFFSET: 0x004078DF
// FUNCTION: fn_00341
// OFFSET: 0x0040795C
// FUNCTION: fn_00342
// OFFSET: 0x004079D9
// FUNCTION: fn_00343
// OFFSET: 0x00407A56
// FUNCTION: fn_00344
// OFFSET: 0x00407AD3
// FUNCTION: fn_00345
// OFFSET: 0x00407B50
// FUNCTION: fn_00346
// OFFSET: 0x00407BCD
// FUNCTION: fn_00347
// OFFSET: 0x00407C47
// FUNCTION: fn_00348
template <typename T> void CRecycleObjectMemoryPool<T>::Create(int in_Count)  // 0x407224: objects made in advance
{
	N2SyncObject sync(m_CS);
	for (int i = 0; i < in_Count; ++i)
	{
		T* object = new (std::nothrow) T;
		if (object == NULL)
			break;
		m_Free.push_back(object);
	}
}

// OFFSET: 0x00405BC0
// FUNCTION: fn_00302
template <typename T> void CRecycleObjectMemoryPool<T>::Destroy()
{
	for (typename std::set<T*>::const_iterator used = m_Used.begin(); used != m_Used.end(); ++used)
		delete *used;
	m_Used.clear();
	for (typename std::deque<T*>::const_iterator iter = m_Free.begin(); iter != m_Free.end(); ++iter)
		delete *iter;
	m_Free.clear();
}

// the pools by class name
template <typename T> class CRecycleObjectMgr : public CRecycleObjectMgrInter
{
private:
	typedef stdext::hash_map<std::string, CRecycleObjectMemoryPoolInter*> POOLS;
	POOLS m_Pools;  // +0x4
	CRITICAL_SECTION m_CS;  // +0x30

public:
	CRecycleObjectMgr();
	virtual ~CRecycleObjectMgr();

	// OFFSET: 0x00407CC1
	// FUNCTION: fn_00349
	void Insert(const std::string in_Name, CRecycleObjectMemoryPoolInter* in_pPool)
	{
		N2SyncObject sync(m_CS);
		m_Pools.insert(std::make_pair(in_Name, in_pPool));
	}
	// OFFSET: 0x00402CA3
	// FUNCTION: fn_00145
	T* Alloc(const std::string in_Name)  // NULL for an unknown name
	{
		N2SyncObject sync(m_CS);
		typename POOLS::iterator iter = m_Pools.find(in_Name);
		T* object = iter != m_Pools.end() ? iter->second->Alloc() : NULL;
		return object;
	}
	// OFFSET: 0x00402ED5
	// FUNCTION: fn_00151
	virtual void Release(T* in_pObject)
	{
		N2SyncObject sync(m_CS);
		typename POOLS::iterator iter = m_Pools.find(in_pObject->GetName());
		if (iter != m_Pools.end())
			iter->second->Release(in_pObject);
	}
};

// OFFSET: 0x00401D26
// FUNCTION: fn_00092
template <typename T> CRecycleObjectMgr<T>::CRecycleObjectMgr()
{
	InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x0040202E
// FUNCTION: fn_00103
template <typename T> CRecycleObjectMgr<T>::~CRecycleObjectMgr()
{
	for (typename POOLS::iterator iter = m_Pools.begin(); iter != m_Pools.end(); ++iter)
		delete iter->second;
	DeleteCriticalSection(&m_CS);
}

class CAdvancedDBLogRecycleObjectMgr : public CRecycleObjectMgr<CLogDBWork>
{
public:
	// OFFSET: 0x00401FAF
	// FUNCTION: fn_00101
	CAdvancedDBLogRecycleObjectMgr() {}
	// OFFSET: 0x004024BE
	// FUNCTION: fn_00118
	virtual ~CAdvancedDBLogRecycleObjectMgr() {}
	bool Init();  // a pool for every log class
};

// the records that wait. Records made in the same second (one key) are written one at a time, in order
class CAdvancedDBLogRequestQueue
{
private:
	std::list<CLogDBWorkPtr> m_Works;  // +0x4
	std::list<unsigned long> m_Keys;  // +0x10: the keys being written
	int m_SkipCount;  // +0x1c: Gets that found only records whose key is being written
	HANDLE m_hSemaphore;  // +0x20
	CRITICAL_SECTION m_CS;  // +0x24
	bool m_bOK;  // +0x3c

private:
	bool Create();
	void Destroy();

public:
	CAdvancedDBLogRequestQueue();
	virtual ~CAdvancedDBLogRequestQueue();
	bool isOK() const { return m_bOK; }
	HANDLE GetSemaphoreHandle() const { return m_hSemaphore; }
	int GetSize();
	void PushBack(CLogDBWorkPtr in_Work);
	void PushFront(CLogDBWorkPtr in_Work);
	CLogDBWorkPtr Get();
	void Finish(const unsigned long in_Key);
};

class CAdvancedDBLogThread : public N3Thread, public N3Inter, public N3Object
{
private:
	enum enumDBState { DBSTATE_CONNECT = 0, DBSTATE_DISCONNECT = 1 };  // names ours
	enumDBState m_DBState;  // +0x3c
	N3MessageQueue m_MessageQueue;  // +0x40
	N3ODBCCtrl m_ODBCCtrl;  // +0x7c
	const std::string m_ConnectStr;  // +0x90
	CAdvancedDBLogRequestQueue* m_pRequestQueue;  // +0xac
	bool m_bOK;  // +0xb0: nobody reads it; isOK is N3Thread's

private:
	virtual unsigned int ThreadFunction();
	bool MessageProcess();  // false: quit
	void Connect();

public:
	enum { MSG_QUIT = 0, MSG_CONNECT = 1 };  // the low words of its messages; names ours

	CAdvancedDBLogThread(const std::string& in_ConnectStr, CAdvancedDBLogRequestQueue* in_pRequestQueue);
	virtual ~CAdvancedDBLogThread();
	// FOLDED: fn_00413
	bool Start() { return this->Begin(); }
	// FOLDED: fn_00414
	void Stop() { this->End(); }
	virtual void PostThreadQuitMessage();
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
};

struct PET_PROPERTY;
class CPC;
class CCharacter;
class IVItItem;

class CAdvancedDBLogMgr : public N3Inter, public N3Object
{
private:
	static CAdvancedDBLogMgr* m_cpSelf;  // ASB6 0x8607c8

	bool m_bOK;  // +0xc
	const std::string m_ConnectStr;  // +0x10
	std::vector<CAdvancedDBLogThread*> m_Threads;  // +0x2c
	const unsigned int m_ThreadCount;  // +0x3c
	CAdvancedDBLogRequestQueue m_RequestQueue;  // +0x40
	N3MessageQueue m_MessageQueue;  // +0x80
	N3Scheduler<CAdvancedDBLogMgr> m_Scheduler;  // +0xbc
	CAdvancedDBLogRecycleObjectMgr m_RecycleObjectMgr;  // +0xd0

private:
	CAdvancedDBLogMgr(const unsigned int in_ThreadCount, const std::string& in_ConnectStr);
	virtual ~CAdvancedDBLogMgr();
	bool Create();
	void Destroy();
	void MessageProcess();
	void OnConnectFail(const unsigned int in_ThreadID);
	void OnConnectSuccess(const unsigned int in_ThreadID);
	void OnDisconnect(const unsigned int in_ThreadID);

public:
	enum { MSG_CONNECT_FAIL = 0, MSG_CONNECT_SUCCESS = 1, MSG_DISCONNECT = 2 };  // names ours
	enum { MAX_REQUEST = 15000 };  // records beyond it are dropped

	static bool CreateInstance(const std::string in_ConnectStr, const unsigned int in_ThreadCount);
	static void DestroyInstance();
	static CAdvancedDBLogMgr* GetObj() { return m_cpSelf; }

	bool Start();
	void ConnectAll();
	void Stop();
	void Process();
	int GetRequestCount() { return m_RequestQueue.GetSize(); }
	void Request(CLogDBWorkPtr in_Work);
	void AddItemLog(const int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, const int in_par1, const int in_par2,
		const unsigned long in_AuctionID, const __int64 in_Identity, const std::string in_Data1, const __int64 in_Data2);  // 0x4027d4, name ours
	void SetPetLog(const int in_Type, const unsigned long in_CharacterID, const char* const in_MapName, const PET_PROPERTY& in_Property);  // 0x402916, name ours
	void SetRefiningLog(CPC* in_pPC, const int in_isSuccess, const int in_ITID, const int in_RefiningLevel, const __int64 in_ItemUniqueID,
		const int in_ItemLevel);  // 0x4029d8, with the next two; names ours
	void SetCashLog(const __int64 in_ID, CPC* in_pPC, CCharacter* in_pShopNPC, const int in_ITID, const int in_Count, const int in_UsedCash,
		const int in_UsedPoint, const int in_BeforeCash, const int in_AfterCash, const int in_BeforePoint, const int in_AfterPoint);  // 0x402a6d
	void SetCashShopLog(const int in_Type, const __int64 in_PurchaseID, CPC* in_pPC, const int in_Price, IVItItem* in_pItem);  // 0x402b17
	// no `this` in it: it asks GetObj() (ASB6 0x40194a)
	void AddZenyCheckSumLog(const std::string in_ServerName, int in_ZSID, int in_AID, int in_GID,
		const std::string in_CharacterName, int in_Zeny, int in_CheckSumZeny);
	CLogDBWorkPtr GetWork(const std::string& in_Name);  // an unused record of the class; empty if there is none
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
};
