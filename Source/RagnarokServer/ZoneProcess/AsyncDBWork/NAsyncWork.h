// The asynchronous work framework of ASB6 (and ASB7): ten threads take works from a request queue, run them and hand
// them to the main thread, which answers them (CAsyncWorkMgr::Process, last in the zone's turn). No class of works and
// no function that adds one is in the ASB6 exe: the threads only wait. Class names are the target's (RTTI) but for
// NAsyncWork; member names are ours. NAsyncWorkAsb6.inc holds the functions.
#pragma once

#include "AegisBuilds.h"

#include <windows.h>
#include <hash_map>
#include <list>
#include <string>
#include <utility>
#include <vector>
#include "N3Inter.h"
#include "N3MessageQueue.h"
#include "N3Object.h"
#include "NRecycleObject.h"
#include "N3SyncObject.h"
#include "N3Thread.h"
#include "NSystemAsb6.h"
typedef NSYSTEM::NObject WORKOBJECT;
typedef NSYSTEM::NThread WORKTHREAD;
typedef NSYSTEM::NMessageQueue WORKMESSAGEQUEUE;

// what must not run side by side: works with the same key (the ID in its low half) run one after the other; name ours
typedef unsigned __int64 WORKKEY;

// one work, from a pool; the class name is the target's (0x86af64)
class NAsyncWork : public NRecycleObject
{
public:
	NAsyncWork(const std::string in_Name);  // 0x6c5736
	virtual ~NAsyncWork();
	virtual bool Operate();  // on a work thread; true: once more (0x429e85: false)
	virtual void Answer();   // on the main thread; name ours (0x40fca3: nothing)

	const WORKKEY GetKey() const { return m_Key; }

	WORKKEY m_Key;  // +0x20
};

// the names of the pools: pointers at 0x94e634-0x94e6d4 in the target. Four have no pool: the two ...Test,
// CharDBWriteRoDexReturn and GetCntUnReadRodex. Name of the namespace ours
namespace WORKNAME
{
extern const char* CharDBBringItemFromMail;
extern const char* CharDBCheckReceiveCharName;
extern const char* CharDBDeleteReturnRoDex;
extern const char* CharDBWriteRoDexReturn;
extern const char* CharDBWriteRoDexTest;
extern const char* GetAllRoDex;
extern const char* CharDBGetCntUnReadRodex;
extern const char* CharDBGetRemoveZenyFromRoDex;
extern const char* CharDBWriteRoDexNpc;
extern const char* CharDBWriteRoDexStoreAssistant;
extern const char* CheckMacroDetectorAnswer;
extern const char* DeleteHomun;
extern const char* GetCntUnReadRodex;
extern const char* GetMacroDetector;
extern const char* GlobalDBDeleteRoDex;
extern const char* GlobalDBGetCntUnReadRodex;
extern const char* GlobalDBGetItemFromRoDex;
extern const char* CharDBGetZenyFromRoDex;
extern const char* CharDBDeleteRoDex;
extern const char* GlobalDBGetZenyFromRoDex;
extern const char* GlobalDBReadRoDex;
extern const char* CharDBReadRoDex;
extern const char* CharDBWriteRoDex;
extern const char* GlobalDBRemoveItemFromRoDex;
extern const char* GlobalDBRemoveZenyFromRoDex;
extern const char* GlobalDBWriteRoDexTest;
extern const char* InsertHomun;
extern const char* InsertMacroDetector;
extern const char* DeleteFamily;
extern const char* UpdateAchievement;
extern const char* UpdateHomun;
extern const char* UpdateMapNameToRestartMapADBWork;
extern const char* CheckAttendanceUpdate;
extern const char* DISMISS_ASSISTANT_BUYING;
extern const char* DISMISS_ASSISTANT_VENDING;
extern const char* INSERTASSISTANTBUYING;
extern const char* INSERTASSISTANTVENDIG;
extern const char* UPDATE_ASSISTANT_BUYING;
extern const char* UPDATE_ASSISTANT_VENDING;
}

class CAsyncWorkRecycleObjectPoolMgr : public NRecycleObjectPoolMgr
{
public:
	virtual ~CAsyncWorkRecycleObjectPoolMgr();
	// OFFSET: 0x006E2253
	// FUNCTION: fn_18609
	CAsyncWorkRecycleObjectPoolMgr()  // 0x6e2253
	{
		m_bOK = false;
		if (Create())
			m_bOK = true;
	}

	bool Create();  // 0x6e511d: every class's pool; a new class of works needs a line there

private:
	void Destroy();  // 0x6e5bfc

	bool m_bOK;  // +0x2c: the base has one of its own
	// false: there is a pool of that name; name ours
	__forceinline bool Add(const char* in_pName, NRecycleObjectPoolInter* in_pPool) { return m_PoolMap.insert(std::make_pair(in_pName, in_pPool)).second; }
};

// owns a work: a copy takes it over, the destructor gives it back to its pool
class NAsyncWorkPtr
{
public:
	NAsyncWorkPtr(const std::string in_Name);  // empty, whatever the name
	// 0x75b2d8: a work of the pool
	NAsyncWorkPtr(CAsyncWorkRecycleObjectPoolMgr* in_cpPoolMgr, const std::string in_Name);
	NAsyncWorkPtr(const NAsyncWorkPtr& in_Ptr);
	virtual ~NAsyncWorkPtr();

	NAsyncWork* Get() const { return m_cpWork; }

private:
	NAsyncWorkPtr& operator=(const NAsyncWorkPtr&);

	mutable CAsyncWorkRecycleObjectPoolMgr* m_cpPoolMgr;
	mutable NAsyncWork* m_cpWork;
};

// numbers for works that need no order among them, from 100
class CAsyncWorkIdentityMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CAsyncWorkIdentityMgr* GetObj() { return m_cpSelf; }

	unsigned int GetID();

private:
	CAsyncWorkIdentityMgr();
	virtual ~CAsyncWorkIdentityMgr();

	bool m_bOK;  // +4
	int m_ID;
	static CAsyncWorkIdentityMgr* m_cpSelf;  // target 0x860e44
};

// the works being run, by ID and key
class CAsyncWorkSerializeMgr
{
public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CAsyncWorkSerializeMgr* GetObj() { return m_cpSelf; }

	bool Insert(const WORKKEY in_Key);  // false: one is being run
	void Remove(const WORKKEY in_Key);

private:
	CAsyncWorkSerializeMgr();
	virtual ~CAsyncWorkSerializeMgr();

	bool m_bOK;              // +4
	CRITICAL_SECTION m_CS;   // +8
	std::list<WORKKEY> m_List;  // +0x20
	static CAsyncWorkSerializeMgr* m_cpSelf;  // target 0x860e3c
};

// a queue of works: told when the other queue's thread has finished a work, as its own first one may wait for that ID
class CAsyncWorkNotify
{
public:
	virtual void OnComplete() = 0;  // name ours
	// OFFSET: 0x006D1C7B
	// FUNCTION: fn_18120
	virtual ~CAsyncWorkNotify() {}
};

// the two queues that share CAsyncWorkSerializeMgr: NAsyncDBRequestCircularQueue and NAsyncWorkRequestQueue
class CAsyncWorkNotifyCompleteMgr
{
public:
	static bool CreateInstance();  // 0x767766
	static void DestroyInstance();  // 0x7677d0
	static CAsyncWorkNotifyCompleteMgr* GetObj() { return m_cpSelf; }

	bool Insert(CAsyncWorkNotify* in_cpNotify);  // 0x7677e8, name ours; false: both are there
	void Notify(const CAsyncWorkNotify* in_cpNotify);  // 0x76780f, name ours: this queue has finished a work

private:
	CAsyncWorkNotifyCompleteMgr();  // 0x767728
	virtual ~CAsyncWorkNotifyCompleteMgr();

	CAsyncWorkNotify* m_cpFirst;   // +4
	CAsyncWorkNotify* m_cpSecond;  // +8
	bool m_bOK;  // +0xc
	static CAsyncWorkNotifyCompleteMgr* m_cpSelf;  // target 0x97fb74
};

class NAsyncWorkRequestQueue
	: public CAsyncWorkNotify
{
public:
	NAsyncWorkRequestQueue();
	virtual ~NAsyncWorkRequestQueue();

	bool isOK() const { return m_bOK; }
	HANDLE GetSemaphoreHandle() const { return m_hSemaphore; }
	void PutFront(const NAsyncWorkPtr& in_Work);
	void PutBack(const NAsyncWorkPtr& in_Work);  // 0x77bc62
	virtual void OnComplete();  // 0x77bc1a
	void Complete(const WORKKEY in_Key);  // 0x77bab7
	NAsyncWorkPtr Get();  // empty: no work, or all of the first 40 wait for one being run
	void Complete(const unsigned int in_ID);

private:
	std::list<NAsyncWorkPtr> m_List;
	unsigned int m_DuplicateCount;  // takes that found only waiting works
	HANDLE m_hSemaphore;
	CRITICAL_SECTION m_CS;
	bool m_bOK;
};

class NAsyncWorkResponseQueue
{
public:
	NAsyncWorkResponseQueue();
	virtual ~NAsyncWorkResponseQueue();

	bool isOK() const { return m_bOK; }
	void Put(const NAsyncWorkPtr& in_Work);
	std::pair<bool, NAsyncWorkPtr> Get();  // 0x76e848: false without a work

private:
	std::list<NAsyncWorkPtr> m_List;
	CRITICAL_SECTION m_CS;
	bool m_bOK;  // +0x28
};

class NAsyncWorkThread : public WORKOBJECT, public NSYSTEM::NInter, public WORKTHREAD
{
public:
	enum
	{
		MSG_QUIT = 0x50000,
	};

	NAsyncWorkThread(NAsyncWorkRequestQueue* in_cpRequestQueue, NAsyncWorkResponseQueue* in_cpResponseQueue);
	virtual ~NAsyncWorkThread();

	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
	virtual void PostThreadQuitMessage();
	bool isOK() const { return m_bOK; }
	bool Start();
	void Stop();

private:
	virtual unsigned int ThreadFunction();

	bool m_bOK;  // +0x3c
	WORKMESSAGEQUEUE m_MessageQueue;  // +0x40
	NAsyncWorkRequestQueue* m_cpRequestQueue;
	NAsyncWorkResponseQueue* m_cpResponseQueue;
};

class NAsyncWorkMgr
{
public:
	NAsyncWorkMgr(const unsigned int in_ThreadCount);  // 0x75b3c2
	virtual void Process(const unsigned int in_Count);  // the answers of up to in_Count works; the first virtual
	void Request(const NAsyncWorkPtr& in_Work);  // 0x75b654: takes the work; name ours
	virtual ~NAsyncWorkMgr();

	bool Start();
	void Stop();

protected:
	NAsyncWorkResponseQueue* m_cpResponseQueue;  // CAsyncWorkMgr::Process reads it
	bool m_bOK;

private:
	bool Create(const unsigned int in_ThreadCount);  // 0x75b488
	void Destroy();

	unsigned int m_ThreadCount;  // +0xc, name ours: only the constructor sets it
public:
	unsigned int GetThreadCount() const { return m_ThreadCount; }  // name ours
private:
	NAsyncWorkRequestQueue* m_cpRequestQueue;
	std::vector<NAsyncWorkThread*> m_ThreadList;
};

class CAsyncWorkMgr : public NAsyncWorkMgr
{
public:
	static bool CreateInstance(const unsigned int in_ThreadCount);  // 0x6e12b1
	static void DestroyInstance();
	static CAsyncWorkMgr* GetObj() { return m_cpSelf; }
	virtual void Process(const unsigned int in_Count);  // 0x6e1338
	virtual ~CAsyncWorkMgr();
	CAsyncWorkRecycleObjectPoolMgr* GetPoolMgr() { return &m_PoolMgr; }
	// 0x6e122f, name ours: writes an account's attendance. The wait ID, 0: there is no work
	unsigned int RequestCheckAttendanceUpdate(int in_AID, int in_Date, int in_Count, bool in_isReward);


private:
	CAsyncWorkMgr(const unsigned int in_ThreadCount);  // 0x6e112a

	bool Create();

	bool m_bOK;  // +0x20: the base has one of its own
	CAsyncWorkRecycleObjectPoolMgr m_PoolMgr;
	static CAsyncWorkMgr* m_cpSelf;  // target 0x860bb0
};
