// ASB6 only (AEGIS_ASB6): the ADL's manager, threads, request queue and pools (ASB6 0x4011fd-0x405a57). Included in
// ItemLog.cpp.
#include "AdvancedDBLog/AdvancedDBLogMgr.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "AdvancedDBLog/CPlayTimeMapLogMgr.h"
#include "CZsvrSchedulerIdentity.h"
#include "N3MessageMgr.h"
#include "NCriticalErrorLog.h"
#include "NOutputTextMgr.h"
#include <algorithm>
#include <new>

CAdvancedDBLogMgr* CAdvancedDBLogMgr::m_cpSelf = NULL;

// --- the counted pointer ---

// OFFSET: 0x00401D81
// FUNCTION: fn_00094
CLogDBWorkPtr::CLogDBWorkPtr(CLogDBWork* in_pObject, CRecycleObjectMgrInter* in_pMgr) : m_pReference(NULL)
{
	m_pReference = new (std::nothrow) REFERENCE(in_pObject, in_pMgr);
}

// OFFSET: 0x00401D69
// FUNCTION: fn_00093
CLogDBWorkPtr::CLogDBWorkPtr(const CLogDBWorkPtr& in_Other) : m_pReference(in_Other.m_pReference)
{
	if (in_Other.m_pReference != NULL)
		InterlockedIncrement(&m_pReference->m_Count);
}

// OFFSET: 0x004020BA
// FUNCTION: fn_00104
CLogDBWorkPtr::~CLogDBWorkPtr()
{
	if (m_pReference != NULL)
	{
		if (InterlockedDecrement(&m_pReference->m_Count) == 0)
		{
			delete m_pReference;
			m_pReference = NULL;
		}
	}
}

// --- the pools ---

// OFFSET: 0x00406AC8
// FUNCTION: fn_00325
bool CAdvancedDBLogRecycleObjectMgr::Init()
{
	this->Insert("CItemLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CItemLogDB>(0));
	this->Insert("CMakingLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CMakingLogDB>(0));
	this->Insert("CRefiningLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CRefiningLogDB>(0));
	this->Insert("CSkillLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CSkillLogDB>(0));
	this->Insert("CStatusLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CStatusLogDB>(0));
	this->Insert("CCompositionLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CCompositionLogDB>(0));
	this->Insert("CPresentLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CPresentLogDB>(0));
	this->Insert("CHomunLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CHomunLogDB>(0));
	this->Insert("CLevelUPJobChangeLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CLevelUPJobChangeLogDB>(0));
	this->Insert("CMercenaryLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CMercenaryLogDB>(0));
	this->Insert("CBOSSMOBhuntingLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CBOSSMOBhuntingLogDB>(0));
	this->Insert("CPetLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CPetLogDB>(0));
	this->Insert("CChangeMaterialLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CChangeMaterialLogDB>(0));
	this->Insert("CPlayTimeLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CPlayTimeLogDB>(0));
	this->Insert("CBankingLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CBankingLogDB>(0));
	this->Insert("CZenyCheckSumDBLog", new (std::nothrow) CRecycleObjectMemoryPool<CZenyCheckSumDBLog>(0));
	this->Insert("CRoDexLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CRoDexLogDB>(0));
	this->Insert("CPackageItemTestLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CPackageItemTestLogDB>(0));
	this->Insert("CMacroDetectorLogDB", new (std::nothrow) CRecycleObjectMemoryPool<CMacroDetectorLogDB>(0));
	this->Insert("CTWSSCashDBLog", new (std::nothrow) CRecycleObjectMemoryPool<CTWSSCashDBLog>(0));
	this->Insert("CTWSSCashShopDBLog", new (std::nothrow) CRecycleObjectMemoryPool<CTWSSCashShopDBLog>(0));
	this->Insert("CNprotectGameguardCSAuthDBLog", new (std::nothrow) CRecycleObjectMemoryPool<CNprotectGameguardCSAuthDBLog>(0));
	return true;
}

// --- the request queue ---

// OFFSET: 0x00408536
// FUNCTION: fn_00383
CAdvancedDBLogRequestQueue::CAdvancedDBLogRequestQueue()
	: m_SkipCount(0), m_hSemaphore(NULL), m_bOK(false)
{
	m_Works.clear();
	if (this->Create() == true)
		m_bOK = true;
}

// OFFSET: 0x004086B6
// FUNCTION: fn_00388
CAdvancedDBLogRequestQueue::~CAdvancedDBLogRequestQueue()
{
	this->Destroy();
}

// OFFSET: 0x004087B4
// FUNCTION: fn_00391
bool CAdvancedDBLogRequestQueue::Create()
{
	InitializeCriticalSection(&m_CS);
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7fffffff, "");
	if (m_hSemaphore == NULL)
		return false;
	return true;
}

// OFFSET: 0x004087DF
// FUNCTION: fn_00392
void CAdvancedDBLogRequestQueue::Destroy()
{
	LeaveCriticalSection(&m_CS);  // ASB6 0x40526b: not DeleteCriticalSection
	if (m_hSemaphore != NULL)
	{
		CloseHandle(m_hSemaphore);
		m_hSemaphore = NULL;
	}
}

// OFFSET: 0x00408C3E
// FUNCTION: fn_00404
int CAdvancedDBLogRequestQueue::GetSize()
{
	N2SyncObject sync(m_CS);
	return m_Works.size();
}

// OFFSET: 0x004089AB
// FUNCTION: fn_00394
void CAdvancedDBLogRequestQueue::PushBack(CLogDBWorkPtr in_Work)
{
	N2SyncObject sync(m_CS);
	m_Works.push_back(in_Work);
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x00408A08
// FUNCTION: fn_00395
void CAdvancedDBLogRequestQueue::PushFront(CLogDBWorkPtr in_Work)
{
	N2SyncObject sync(m_CS);
	m_Works.push_front(in_Work);
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// the first of the front 40 records whose key no thread is writing. If there is none, the Finish of such a key gives
// the semaphore's count back
// OFFSET: 0x00408801
// FUNCTION: fn_00393
CLogDBWorkPtr CAdvancedDBLogRequestQueue::Get()
{
	static CLogDBWorkPtr empty;

	N2SyncObject sync(m_CS);
	if (m_Works.empty())
		return empty;
	int count = 1;
	for (std::list<CLogDBWorkPtr>::iterator iter = m_Works.begin(); iter != m_Works.end(); ++iter, ++count)
	{
		if (count > 40)
			break;
		CLogDBWorkPtr work = *iter;
		if (work->GetKey() != 0)
		{
			std::list<unsigned long>::iterator key = std::find(m_Keys.begin(), m_Keys.end(), static_cast<unsigned long>(work->GetKey()));
			if (m_Keys.end() != key)
				continue;
		}
		const unsigned long key = work->GetKey();
		m_Keys.push_back(key);
		m_Works.erase(iter);
		return work;
	}
	++m_SkipCount;
	return empty;
}

// OFFSET: 0x00408739
// FUNCTION: fn_00390
void CAdvancedDBLogRequestQueue::Finish(const unsigned long in_Key)
{
	N2SyncObject sync(m_CS);
	std::list<unsigned long>::iterator iter = std::find(m_Keys.begin(), m_Keys.end(), in_Key);
	if (m_Keys.end() != iter)
		m_Keys.erase(iter);
	if (m_SkipCount > 0)
	{
		--m_SkipCount;
		ReleaseSemaphore(m_hSemaphore, 1, NULL);
	}
}

// --- the threads ---

// OFFSET: 0x00408C73
// FUNCTION: fn_00405
CAdvancedDBLogThread::CAdvancedDBLogThread(const std::string& in_ConnectStr, CAdvancedDBLogRequestQueue* in_pRequestQueue)
	: N3Thread("CAdvancedDBLogThread"), m_DBState(DBSTATE_DISCONNECT), m_ConnectStr(in_ConnectStr),
	  m_pRequestQueue(in_pRequestQueue)
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	if (N3Thread::isOK())
		m_bOK = true;
}

// OFFSET: 0x00408D4B
// FUNCTION: fn_00406
CAdvancedDBLogThread::~CAdvancedDBLogThread()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00408EAA
// FUNCTION: fn_00411
void CAdvancedDBLogThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(N3MSGID(LogDBThread, MSG_QUIT), 0, 0);
}

// FOLDED: fn_00412
void CAdvancedDBLogThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00408E2F
// FUNCTION: fn_00410
void CAdvancedDBLogThread::Connect()
{
	if (m_DBState != DBSTATE_DISCONNECT)
		return;
	if (!m_ODBCCtrl.Connect(m_ConnectStr))
	{
		m_ODBCCtrl.Disconnect();
		N3MessageMgr::GetObj()->Post(CAdvancedDBLogMgr::GetObj()->GetMyID(),
			N3MSGID(CLogDBManager, CAdvancedDBLogMgr::MSG_CONNECT_FAIL), this->GetMyID(), 0);
		return;
	}
	m_DBState = DBSTATE_CONNECT;
	N3MessageMgr::GetObj()->Post(CAdvancedDBLogMgr::GetObj()->GetMyID(),
		N3MSGID(CLogDBManager, CAdvancedDBLogMgr::MSG_CONNECT_SUCCESS), this->GetMyID(), 0);
}

// OFFSET: 0x00408FE8
// FUNCTION: fn_00416
bool CAdvancedDBLogThread::MessageProcess()
{
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) == true)
	{
		switch (std::tr1::get<1>(message))
		{
		case N3MSGID(LogDBThread, MSG_QUIT):
			return false;
		case N3MSGID(LogDBThread, MSG_CONNECT):
			this->Connect();
			break;
		}
	}
	return true;
}

// a record that fails goes back to the front of the queue, and the thread connects anew
// OFFSET: 0x00408ED2
// FUNCTION: fn_00415
unsigned int CAdvancedDBLogThread::ThreadFunction()
{
	while (true)
	{
		if (m_DBState != DBSTATE_CONNECT)
		{
			WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE);
			if (!this->MessageProcess())
				return 0;
		}
		else
		{
			HANDLE handles[2] = { m_MessageQueue.GetSemaphoreHandle(), m_pRequestQueue->GetSemaphoreHandle() };
			const DWORD result = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
			if (result == WAIT_OBJECT_0)
			{
				if (!this->MessageProcess())
					return 0;
			}
			else if (result == WAIT_OBJECT_0 + 1)
			{
				CLogDBWorkPtr work = m_pRequestQueue->Get();
				if (work.get() != NULL)
				{
					if (work->Operate(m_ODBCCtrl) == CLogDBWork::RESULT_FAIL)
					{
						m_ODBCCtrl.Disconnect();
						m_DBState = DBSTATE_DISCONNECT;
						N3MessageMgr::GetObj()->Post(CAdvancedDBLogMgr::GetObj()->GetMyID(),
							N3MSGID(CLogDBManager, CAdvancedDBLogMgr::MSG_DISCONNECT), this->GetMyID(), 0);
						m_pRequestQueue->PushFront(work);
					}
					m_pRequestQueue->Finish(work->GetKey());
				}
			}
		}
	}
}

// --- the manager ---

namespace
{
// tells a thread to connect, a second after it was scheduled
class lcLogDBConnect : public N3SchedulerTask<CAdvancedDBLogMgr>
{
private:
	const unsigned int m_ThreadID;

public:
	lcLogDBConnect(const unsigned int in_ThreadID, const unsigned long in_Delay)  // 0x401fdb
		: N3SchedulerTask<CAdvancedDBLogMgr>(InstanceCZsvrSchedulerIdentity()->Get(), timeGetTime() + in_Delay),
		  m_ThreadID(in_ThreadID) {}
	virtual bool operator()(CAdvancedDBLogMgr* in_cpOwner)
	{
		N3MessageMgr::GetObj()->Post(m_ThreadID, N3MSGID(N3Object::LogDBThread, CAdvancedDBLogThread::MSG_CONNECT), 0, 0);
		return true;
	}
};
}

// OFFSET: 0x00401EE0
// FUNCTION: fn_00100
CAdvancedDBLogMgr::CAdvancedDBLogMgr(const unsigned int in_ThreadCount, const std::string& in_ConnectStr)
	: m_bOK(false), m_ConnectStr(in_ConnectStr), m_ThreadCount(in_ThreadCount)
{
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	if (this->Create() && m_RecycleObjectMgr.Init())
		m_bOK = true;
}

// OFFSET: 0x004023EB
// FUNCTION: fn_00117
CAdvancedDBLogMgr::~CAdvancedDBLogMgr()
{
	this->Destroy();
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00402D99
// FUNCTION: fn_00147
bool CAdvancedDBLogMgr::Create()
{
	if (!CPlayTimeMapLogMgr::CreateInstance())
		return false;
	if (!CPlayTimeMapLogMgr::GetObj()->LoadLuaFile())
		return false;
	for (unsigned int i = 0; i < m_ThreadCount; ++i)
	{
		CAdvancedDBLogThread* thread = new (std::nothrow) CAdvancedDBLogThread(m_ConnectStr, &m_RequestQueue);
		if (thread == NULL)
			return false;
		if (!thread->isOK())
		{
			delete thread;
			return false;
		}
		m_Threads.push_back(thread);
	}
	return true;
}

// OFFSET: 0x00402EB1
// FUNCTION: fn_00150
void CAdvancedDBLogMgr::Destroy()
{
	for (std::vector<CAdvancedDBLogThread*>::iterator iter = m_Threads.begin(); iter != m_Threads.end(); ++iter)
		delete *iter;
	CPlayTimeMapLogMgr::DestroyInstance();
}

// OFFSET: 0x00402E2E
// FUNCTION: fn_00148
bool CAdvancedDBLogMgr::CreateInstance(const std::string in_ConnectStr, const unsigned int in_ThreadCount)
{
	m_cpSelf = new (std::nothrow) CAdvancedDBLogMgr(in_ThreadCount, in_ConnectStr);
	if (m_cpSelf == NULL)
		return false;
	const bool isOK = m_cpSelf->m_bOK;
	if (!isOK)
		return false;
	return true;
}

void CAdvancedDBLogMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0040323B
// FUNCTION: fn_00161
bool CAdvancedDBLogMgr::Start()
{
	for (std::vector<CAdvancedDBLogThread*>::iterator iter = m_Threads.begin(); iter != m_Threads.end(); ++iter)
		if (!(*iter)->Begin())
			return false;
	return true;
}

// OFFSET: 0x00402D0C
// FUNCTION: fn_00146
void CAdvancedDBLogMgr::ConnectAll()
{
	for (std::vector<CAdvancedDBLogThread*>::iterator iter = m_Threads.begin(); iter != m_Threads.end(); ++iter)
	{
		CAdvancedDBLogThread* thread = *iter;
		m_Scheduler.Insert(N3Scheduler<CAdvancedDBLogMgr>::TASKPTR(new (std::nothrow) lcLogDBConnect(thread->GetMyID() , 1000)));
	}
}

void CAdvancedDBLogMgr::Stop()
{
	if (this == NULL)  // ASB6 0x40161c tests it
		return;
	for (std::vector<CAdvancedDBLogThread*>::iterator iter = m_Threads.begin(); iter != m_Threads.end(); ++iter)
		if (*iter != NULL)
			(*iter)->End();
}

void CAdvancedDBLogMgr::Process()
{
	m_Scheduler.Process(this);
	this->MessageProcess();
}

// OFFSET: 0x004031C9
// FUNCTION: fn_00159
void CAdvancedDBLogMgr::MessageProcess()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
		return;
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) != true)
		return;
	const unsigned int threadID = std::tr1::get<2>(message);
	switch (std::tr1::get<1>(message))
	{
	case N3MSGID(CLogDBManager, MSG_CONNECT_FAIL):
		this->OnConnectFail(threadID);
		break;
	case N3MSGID(CLogDBManager, MSG_CONNECT_SUCCESS):
		this->OnConnectSuccess(threadID);
		break;
	case N3MSGID(CLogDBManager, MSG_DISCONNECT):
		this->OnDisconnect(threadID);
		break;
	}
}

// OFFSET: 0x00402F9F
// FUNCTION: fn_00154
void CAdvancedDBLogMgr::OnConnectFail(const unsigned int in_ThreadID)
{
	NOutputTextMgr::GetObj()->InsertFmt("[LogDB (%d) ] connect faid", in_ThreadID);
	NCriticalErrorLog::GetObj()->WriteFmt(ADL_SOURCE("CAdvancedDBLogMgr.cpp"), 0xe8, "[LogDB (%d) ] connect fail", in_ThreadID);
	m_Scheduler.Insert(N3Scheduler<CAdvancedDBLogMgr>::TASKPTR(new (std::nothrow) lcLogDBConnect(in_ThreadID , 1000)));
}

// OFFSET: 0x00403050
// FUNCTION: fn_00155
void CAdvancedDBLogMgr::OnConnectSuccess(const unsigned int in_ThreadID)
{
	NCriticalErrorLog::GetObj()->WriteFmt(ADL_SOURCE("CAdvancedDBLogMgr.cpp"), 221,
		"CAdvancedDBLogThread(0x%X) database connect success", in_ThreadID);
	NOutputTextMgr::GetObj()->InsertFmt("CAdvancedDBLogThread(0x%X) database connect success", in_ThreadID);
}

// OFFSET: 0x00403089
// FUNCTION: fn_00156
void CAdvancedDBLogMgr::OnDisconnect(const unsigned int in_ThreadID)
{
	NOutputTextMgr::GetObj()->InsertFmt("[LogDB (%d) ] disconnect", in_ThreadID);
	NCriticalErrorLog::GetObj()->WriteFmt(ADL_SOURCE("CAdvancedDBLogMgr.cpp"), 0xf1, "[LogDB (%d) ] disconnect", in_ThreadID);
	m_Scheduler.Insert(N3Scheduler<CAdvancedDBLogMgr>::TASKPTR(new (std::nothrow) lcLogDBConnect(in_ThreadID , 1000)));
}

// OFFSET: 0x004027D4
// FUNCTION: fn_00138
void CAdvancedDBLogMgr::AddItemLog(const int in_Type, CPC* in_src, CCharacter* in_des, IVItItem* in_item, const int in_par1,
	const int in_par2, const unsigned long in_AuctionID, const __int64 in_Identity, const std::string in_Data1, const __int64 in_Data2)
{
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL && itemLogDB->SetItemLog(in_Type, in_src, in_des, in_item, in_par1, in_par2, in_AuctionID, in_Identity, in_Data1, in_Data2))
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
}

// OFFSET: 0x004028C3
// FUNCTION: fn_00139
void CAdvancedDBLogMgr::Request(CLogDBWorkPtr in_Work)
{
	if (m_RequestQueue.GetSize() < MAX_REQUEST)
		m_RequestQueue.PushBack(in_Work);
}

// OFFSET: 0x00402916
// FUNCTION: fn_00140
void CAdvancedDBLogMgr::SetPetLog(const int in_Type, const unsigned long in_CharacterID, const char* const in_MapName, const PET_PROPERTY& in_Property)
{
	char mapName[16] = { 0 };
	_snprintf_s(mapName, sizeof(mapName), _TRUNCATE, "%s", in_MapName);
	CLogDBWorkPtr logWork = this->GetWork(std::string("CPetLogDB"));
	CPetLogDB* const petLogDB = static_cast<CPetLogDB*>(logWork.get());
	if (petLogDB != NULL)
	{
		petLogDB->SetPetLog(in_CharacterID, in_Property, mapName, in_Type);
		this->Request(logWork);
	}
}

// OFFSET: 0x004029D8
// FUNCTION: fn_00141
void CAdvancedDBLogMgr::SetRefiningLog(CPC* in_pPC, const int in_isSuccess, const int in_ITID, const int in_RefiningLevel,
	const __int64 in_ItemUniqueID, const int in_ItemLevel)
{
	CLogDBWorkPtr logWork = this->GetWork(std::string("CRefiningLogDB"));
	CRefiningLogDB* const refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
	if (refiningLogDB != NULL)
	{
		refiningLogDB->SetRefiningLog(in_pPC, in_isSuccess, in_ITID, in_RefiningLevel, in_ItemUniqueID, in_ItemLevel);
		this->Request(logWork);
	}
}

// the item and the count are not in the record
// OFFSET: 0x00402A6D
// FUNCTION: fn_00142
void CAdvancedDBLogMgr::SetCashLog(const __int64 in_ID, CPC* in_pPC, CCharacter* in_pShopNPC, const int in_ITID, const int in_Count,
	const int in_UsedCash, const int in_UsedPoint, const int in_BeforeCash, const int in_AfterCash, const int in_BeforePoint,
	const int in_AfterPoint)
{
	CLogDBWorkPtr logWork = this->GetWork(std::string("CTWSSCashDBLog"));
	CTWSSCashDBLog* const cashLogDB = static_cast<CTWSSCashDBLog*>(logWork.get());
	if (cashLogDB != NULL)
	{
		cashLogDB->Set(in_ID, in_pPC, in_pShopNPC, in_ITID, in_Count, in_UsedCash, in_UsedPoint, in_BeforeCash, in_AfterCash,
			in_BeforePoint, in_AfterPoint);
		this->Request(logWork);
	}
}

// OFFSET: 0x00402B17
// FUNCTION: fn_00143
void CAdvancedDBLogMgr::SetCashShopLog(const int in_Type, const __int64 in_PurchaseID, CPC* in_pPC, const int in_Price,
	IVItItem* in_pItem)
{
	CLogDBWorkPtr logWork = this->GetWork(std::string("CTWSSCashShopDBLog"));
	CTWSSCashShopDBLog* const cashShopLogDB = static_cast<CTWSSCashShopDBLog*>(logWork.get());
	if (cashShopLogDB != NULL)
	{
		cashShopLogDB->Set(in_Type, in_PurchaseID, in_pPC, in_Price, in_pItem);
		this->Request(logWork);
	}
}

// OFFSET: 0x00403A13
// FUNCTION: fn_00192
CLogDBWorkPtr CAdvancedDBLogMgr::GetWork(const std::string& in_Name)
{
	return CLogDBWorkPtr(m_RecycleObjectMgr.Alloc(in_Name), &m_RecycleObjectMgr);
}

// OFFSET: 0x0040322F
// FUNCTION: fn_00160
void CAdvancedDBLogMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
