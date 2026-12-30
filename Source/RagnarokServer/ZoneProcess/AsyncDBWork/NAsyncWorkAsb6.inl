// The asynchronous work framework (NAsyncWork.h), included by NAsyncDBRequestCircularQueue.cpp behind AEGIS_ASB6.
// Target: 0x6985e5-0x698860, 0x69a66e-0x69a6bd, 0x695cb9-0x695f4b, 0x6adac0-0x6ae370, 0x69ece8.
#include "NAsyncWork.h"
#include "N3MessageMgr.h"
#include "NMessageMgr.h"
typedef NMessageMgr WORKMESSAGEMGR;
#include "NSystemAsb6.h"
#include <new>

// OFFSET: 0x006C5736
// FUNCTION: fn_17806
NAsyncWork::NAsyncWork(const std::string in_Name) : NRecycleObject(in_Name), m_Key(0)
{
}

// OFFSET: 0x006C57E1
// FUNCTION: fn_17808
NAsyncWork::~NAsyncWork()
{
}

// FOLDED: fn_01344
bool NAsyncWork::Operate()
{
	return false;
}

// FOLDED: fn_00591
void NAsyncWork::Answer()
{
}

// OFFSET: 0x0075B2D8
// FUNCTION: fn_22116
NAsyncWorkPtr::NAsyncWorkPtr(CAsyncWorkRecycleObjectPoolMgr* in_cpPoolMgr, const std::string in_Name)
	: m_cpPoolMgr(in_cpPoolMgr), m_cpWork(NULL)
{
	if (m_cpPoolMgr != NULL)
		m_cpWork = static_cast<NAsyncWork*>(m_cpPoolMgr->Alloc(in_Name));
}

NAsyncWorkPtr::NAsyncWorkPtr(const std::string in_Name) : m_cpPoolMgr(NULL), m_cpWork(NULL)
{
}

// OFFSET: 0x0075B2B2
// FUNCTION: fn_22115
NAsyncWorkPtr::NAsyncWorkPtr(const NAsyncWorkPtr& in_Ptr) : m_cpPoolMgr(in_Ptr.m_cpPoolMgr), m_cpWork(in_Ptr.m_cpWork)
{
	in_Ptr.m_cpPoolMgr = NULL;
	in_Ptr.m_cpWork = NULL;
}

#include "RodexADBWorks.h"
#include "CUpdateMapNameToRestartMapADBWork.h"
#include "FamilyHomunADBWorks.h"
#include "CDumpAnalysisHelper.h"
#include "MacroDetectorADBWorks.h"
#include "StoreAssistantADBWorks.h"
#include "CheckAttendance/CAsyncWorkCheckAttendanceUpdate.h"
#include "Achievement/CUpdateAchievementADBWork.h"

namespace WORKNAME
{
const char* CharDBBringItemFromMail = "CharDBBringItemFromMail";
const char* CharDBCheckReceiveCharName = "CharDBCheckReceiveCharName";
const char* CharDBDeleteReturnRoDex = "CharDBDeleteReturnRoDex";
const char* CharDBWriteRoDexReturn = "CharDBWriteRoDexReturn";
const char* CharDBWriteRoDexTest = "CharDBWriteRoDexTest";
const char* GetAllRoDex = "GetAllRoDex";
const char* CharDBGetCntUnReadRodex = "CharDBGetCntUnReadRodex";
const char* CharDBGetRemoveZenyFromRoDex = "CharDBGetRemoveZenyFromRoDex";
const char* CharDBWriteRoDexNpc = "CharDBWriteRoDexNpc";
const char* CharDBWriteRoDexStoreAssistant = "CharDBWriteRoDexStoreAssistant";
const char* CheckMacroDetectorAnswer = "CheckMacroDetectorAnswer";
const char* DeleteHomun = "DeleteHomun";
const char* GetCntUnReadRodex = "GetCntUnReadRodex";
const char* GetMacroDetector = "GetMacroDetector";
const char* GlobalDBDeleteRoDex = "GlobalDBDeleteRoDex";
const char* GlobalDBGetCntUnReadRodex = "GlobalDBGetCntUnReadRodex";
const char* GlobalDBGetItemFromRoDex = "GlobalDBGetItemFromRoDex";
const char* CharDBGetZenyFromRoDex = "CharDBGetZenyFromRoDex";
const char* CharDBDeleteRoDex = "CharDBDeleteRoDex";
const char* GlobalDBGetZenyFromRoDex = "GlobalDBGetZenyFromRoDex";
const char* GlobalDBReadRoDex = "GlobalDBReadRoDex";
const char* CharDBReadRoDex = "CharDBReadRoDex";
const char* CharDBWriteRoDex = "CharDBWriteRoDex";
const char* GlobalDBRemoveItemFromRoDex = "GlobalDBRemoveItemFromRoDex";
const char* GlobalDBRemoveZenyFromRoDex = "GlobalDBRemoveZenyFromRoDex";
const char* GlobalDBWriteRoDexTest = "GlobalDBWriteRoDexTest";
const char* InsertHomun = "InsertHomun";
const char* InsertMacroDetector = "InsertMacroDetector";
const char* DeleteFamily = "DeleteFamily";
const char* UpdateAchievement = "UpdateAchievement";
const char* UpdateHomun = "UpdateHomun";
const char* UpdateMapNameToRestartMapADBWork = "UpdateMapNameToRestartMapADBWork";
const char* CheckAttendanceUpdate = "CheckAttendanceUpdate";
const char* DISMISS_ASSISTANT_BUYING = "DISMISS_ASSISTANT_BUYING";
const char* DISMISS_ASSISTANT_VENDING = "DISMISS_ASSISTANT_VENDING";
const char* INSERTASSISTANTBUYING = "INSERTASSISTANTBUYING";
const char* INSERTASSISTANTVENDIG = "INSERTASSISTANTVENDIG";
const char* UPDATE_ASSISTANT_BUYING = "UPDATE_ASSISTANT_BUYING";
const char* UPDATE_ASSISTANT_VENDING = "UPDATE_ASSISTANT_VENDING";
}

// OFFSET: 0x006E3688
// FUNCTION: fn_18645
CAsyncWorkRecycleObjectPoolMgr::~CAsyncWorkRecycleObjectPoolMgr()
{
	Destroy();
}

// OFFSET: 0x006E5BFC
// FUNCTION: fn_18720
void CAsyncWorkRecycleObjectPoolMgr::Destroy()
{
	for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter)
		delete iter->second;
}

// 0x6e511d: the target's order
// OFFSET: 0x006E511D
// FUNCTION: fn_18719
bool CAsyncWorkRecycleObjectPoolMgr::Create()
{
	if (!Add(WORKNAME::CharDBGetCntUnReadRodex, new (std::nothrow) NRecycleObjectPool<CCharDBGetCntUnReadRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBGetCntUnReadRodex, new (std::nothrow) NRecycleObjectPool<CGlobalDBGetCntUnReadRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBWriteRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBWriteRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBWriteRoDexNpc, new (std::nothrow) NRecycleObjectPool<CCharDBWriteRoDexNpc>(100)))
		return false;
	if (!Add(WORKNAME::CharDBReadRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBReadRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBDeleteRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBDeleteRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBDeleteReturnRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBDeleteReturnRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBGetZenyFromRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBGetZenyFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBGetRemoveZenyFromRoDex, new (std::nothrow) NRecycleObjectPool<CCharDBRemoveZenyFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::CharDBBringItemFromMail, new (std::nothrow) NRecycleObjectPool<CCharDBBringItemFromMail>(100)))
		return false;
	if (!Add(WORKNAME::CharDBCheckReceiveCharName, new (std::nothrow) NRecycleObjectPool<CCharDBCheckReceiveCharName>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBGetItemFromRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBGetItemFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBRemoveItemFromRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBRemoveItemFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBGetZenyFromRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBGetZenyFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBRemoveZenyFromRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBRemoveZenyFromRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBDeleteRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBDeleteRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GlobalDBReadRoDex, new (std::nothrow) NRecycleObjectPool<CGlobalDBReadRoDex>(100)))
		return false;
	if (!Add(WORKNAME::GetAllRoDex, new (std::nothrow) NRecycleObjectPool<CGetAllRoDex>(100)))
		return false;
	if (!Add(WORKNAME::UpdateAchievement, new (std::nothrow) NRecycleObjectPool<CUpdateAchievementADBWork>(100)))
		return false;
	if (!Add(WORKNAME::InsertMacroDetector, new (std::nothrow) NRecycleObjectPool<CInsertMacroDetectorADBWork>(10)))
		return false;
	if (!Add(WORKNAME::GetMacroDetector, new (std::nothrow) NRecycleObjectPool<CGetMacroDetectorADBWork>(10)))
		return false;
	if (!Add(WORKNAME::CheckMacroDetectorAnswer, new (std::nothrow) NRecycleObjectPool<CCheckMacroDetectorAnswerADBWork>(100)))
		return false;
	if (!Add(WORKNAME::INSERTASSISTANTVENDIG, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CInsertAssistantVendigADBWork>(100)))
		return false;
	if (!Add(WORKNAME::INSERTASSISTANTBUYING, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CInsertAssistantBuyingADBWork>(100)))
		return false;
	if (!Add(WORKNAME::UPDATE_ASSISTANT_VENDING, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CUpdateAssistantVendingADBWork>(100)))
		return false;
	if (!Add(WORKNAME::UPDATE_ASSISTANT_BUYING, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CUpdateAssistantBuyingADBWork>(100)))
		return false;
	if (!Add(WORKNAME::DISMISS_ASSISTANT_VENDING, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CDismissAssistantVendingADBWork>(100)))
		return false;
	if (!Add(WORKNAME::DISMISS_ASSISTANT_BUYING, new (std::nothrow) NRecycleObjectPool<StoreAssistantEmployment::CDismissAssistantBuyingADBWork>(100)))
		return false;
	if (!Add(WORKNAME::CharDBWriteRoDexStoreAssistant, new (std::nothrow) NRecycleObjectPool<CCharDBWriteRoDexStoreAssistant>(100)))
		return false;
	if (!Add(WORKNAME::DeleteFamily, new (std::nothrow) NRecycleObjectPool<CNewDeleteFamilyADBWork>(100)))
		return false;
	if (!Add(WORKNAME::InsertHomun, new (std::nothrow) NRecycleObjectPool<CInsertHomunADBWork>(100)))
		return false;
	if (!Add(WORKNAME::UpdateHomun, new (std::nothrow) NRecycleObjectPool<CUpdateHomunADBWork>(100)))
		return false;
	if (!Add(WORKNAME::DeleteHomun, new (std::nothrow) NRecycleObjectPool<CDeleteHomunADBWork>(100)))
		return false;
	if (!Add(WORKNAME::CheckAttendanceUpdate, new (std::nothrow) NRecycleObjectPool<CAsyncWorkCheckAttendanceUpdate>(100)))
		return false;
	if (!Add(WORKNAME::UpdateMapNameToRestartMapADBWork, new (std::nothrow) NRecycleObjectPool<CUpdateMapNameToRestartMapADBWork>(100)))
		return false;
	return true;
}

// OFFSET: 0x0077BC62
// FUNCTION: fn_22958
void NAsyncWorkRequestQueue::PutBack(const NAsyncWorkPtr& in_Work)
{
	NSYSTEM::NSyncObject sync(m_CS);
	m_List.push_back(in_Work);
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x0077BC1A
// FUNCTION: fn_22957
void NAsyncWorkRequestQueue::OnComplete()
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (m_DuplicateCount != 0)
	{
		--m_DuplicateCount;
		ReleaseSemaphore(m_hSemaphore, 1, NULL);
	}
}

// OFFSET: 0x0077BAB7
// FUNCTION: fn_22955
void NAsyncWorkRequestQueue::Complete(const WORKKEY in_Key)
{
	NSYSTEM::NSyncObject sync(m_CS);
	CAsyncWorkSerializeMgr::GetObj()->Remove(in_Key);
	if (m_DuplicateCount != 0)
	{
		--m_DuplicateCount;
		ReleaseSemaphore(m_hSemaphore, 1, NULL);
	}
}

CAsyncWorkNotifyCompleteMgr* CAsyncWorkNotifyCompleteMgr::m_cpSelf = NULL;

// OFFSET: 0x00767728
// FUNCTION: fn_22287
CAsyncWorkNotifyCompleteMgr::CAsyncWorkNotifyCompleteMgr() : m_cpFirst(NULL), m_cpSecond(NULL)
{
	m_bOK = true;
}

// OFFSET: 0x0076773D
// FUNCTION: fn_22288
CAsyncWorkNotifyCompleteMgr::~CAsyncWorkNotifyCompleteMgr()
{
}

// OFFSET: 0x00767766
// FUNCTION: fn_22290
bool CAsyncWorkNotifyCompleteMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAsyncWorkNotifyCompleteMgr;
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

// OFFSET: 0x007677D0
// FUNCTION: fn_22291
void CAsyncWorkNotifyCompleteMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x007677E8
// FUNCTION: fn_22292
bool CAsyncWorkNotifyCompleteMgr::Insert(CAsyncWorkNotify* in_cpNotify)
{
	if (m_cpFirst == NULL)
	{
		m_cpFirst = in_cpNotify;
		return true;
	}
	if (m_cpSecond == NULL)
	{
		m_cpSecond = in_cpNotify;
		return true;
	}
	return false;
}

// OFFSET: 0x0076780F
// FUNCTION: fn_22293
void CAsyncWorkNotifyCompleteMgr::Notify(const CAsyncWorkNotify* in_cpNotify)
{
	if (m_cpFirst == in_cpNotify)
		m_cpSecond->OnComplete();
	else if (m_cpSecond == in_cpNotify)
		m_cpFirst->OnComplete();
}

// OFFSET: 0x0075B654
// FUNCTION: fn_22125
void NAsyncWorkMgr::Request(const NAsyncWorkPtr& in_Work)
{
	m_cpRequestQueue->PutBack(in_Work);
}

// OFFSET: 0x0075B33C
// FUNCTION: fn_22117
NAsyncWorkPtr::~NAsyncWorkPtr()
{
	if (m_cpWork != NULL)
	{
		m_cpPoolMgr->Free(m_cpWork->GetName(), m_cpWork);
		m_cpWork = NULL;
	}
}

CAsyncWorkIdentityMgr* CAsyncWorkIdentityMgr::m_cpSelf = NULL;

// OFFSET: 0x0075DE45
// FUNCTION: fn_22251
CAsyncWorkIdentityMgr::CAsyncWorkIdentityMgr() : m_ID(100)
{
	m_bOK = true;
}

// OFFSET: 0x0075DE95
// FUNCTION: fn_22255
bool CAsyncWorkIdentityMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAsyncWorkIdentityMgr;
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

// OFFSET: 0x0075DE59
// FUNCTION: fn_22252
CAsyncWorkIdentityMgr::~CAsyncWorkIdentityMgr()
{
}

// OFFSET: 0x0075DEFF
// FUNCTION: fn_22256
void CAsyncWorkIdentityMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0075DE60
// FUNCTION: fn_22253
unsigned int CAsyncWorkIdentityMgr::GetID()
{
	++m_ID;
	if (m_ID < 100)
		m_ID = 100;
	return m_ID;
}

CAsyncWorkSerializeMgr* CAsyncWorkSerializeMgr::m_cpSelf = NULL;

// OFFSET: 0x0076B044
// FUNCTION: fn_22412
CAsyncWorkSerializeMgr::CAsyncWorkSerializeMgr()
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0076B08B
// FUNCTION: fn_22413
CAsyncWorkSerializeMgr::~CAsyncWorkSerializeMgr()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076B168
// FUNCTION: fn_22416
bool CAsyncWorkSerializeMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAsyncWorkSerializeMgr;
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

// OFFSET: 0x0076B1D2
// FUNCTION: fn_22417
void CAsyncWorkSerializeMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0076B1EA
// FUNCTION: fn_22418
bool CAsyncWorkSerializeMgr::Insert(const WORKKEY in_Key)
{
	NSYSTEM::NSyncObject sync(m_CS);
	std::list<WORKKEY>::iterator iter = std::find(m_List.begin(), m_List.end(), in_Key);
	if (iter == m_List.end())
	{
		m_List.push_back(in_Key);
		return true;
	}
	return false;
}

// OFFSET: 0x0076B104
// FUNCTION: fn_22415
void CAsyncWorkSerializeMgr::Remove(const WORKKEY in_Key)
{
	NSYSTEM::NSyncObject sync(m_CS);
	std::list<WORKKEY>::iterator iter = std::find(m_List.begin(), m_List.end(), in_Key);
	if (iter != m_List.end())
		m_List.erase(iter);
}

// OFFSET: 0x0077B9A1
// FUNCTION: fn_22952
NAsyncWorkRequestQueue::NAsyncWorkRequestQueue() : m_DuplicateCount(0), m_hSemaphore(NULL), m_bOK(false)
{
	InitializeCriticalSection(&m_CS);
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
	if (m_hSemaphore != NULL && CAsyncWorkNotifyCompleteMgr::GetObj()->Insert(this))
		m_bOK = true;
}

// OFFSET: 0x0077BA1E
// FUNCTION: fn_22953
NAsyncWorkRequestQueue::~NAsyncWorkRequestQueue()
{
	if (m_hSemaphore != NULL)
	{
		CloseHandle(m_hSemaphore);
		m_hSemaphore = NULL;
	}
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0077BCAE
// FUNCTION: fn_22959
void NAsyncWorkRequestQueue::PutFront(const NAsyncWorkPtr& in_Work)
{
	NSYSTEM::NSyncObject sync(m_CS);
	m_List.push_front(in_Work);
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x0077BB12
// FUNCTION: fn_22956
NAsyncWorkPtr NAsyncWorkRequestQueue::Get()
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (m_List.size() == 0)
		return NAsyncWorkPtr(NULL, "");
	int count = 1;
	for (std::list<NAsyncWorkPtr>::iterator iter = m_List.begin(); iter != m_List.end() && count <= 40; ++iter, ++count)
	{
		if (CAsyncWorkSerializeMgr::GetObj()->Insert(iter->Get()->GetKey()))
		{
			NAsyncWorkPtr work(*iter);
			m_List.erase(iter);
			return work;
		}
	}
	++m_DuplicateCount;
	return NAsyncWorkPtr(NULL, "");
}

// The key is not given back as it was taken: only its low half comes here.

// OFFSET: 0x0076E739
// FUNCTION: fn_22486
NAsyncWorkResponseQueue::NAsyncWorkResponseQueue()
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0076E7CF
// FUNCTION: fn_22488
NAsyncWorkResponseQueue::~NAsyncWorkResponseQueue()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076E923
// FUNCTION: fn_22491
void NAsyncWorkResponseQueue::Put(const NAsyncWorkPtr& in_Work)
{
	NSYSTEM::NSyncObject sync(m_CS);
	m_List.push_back(in_Work);
}

// OFFSET: 0x0076E848
// FUNCTION: fn_22490
std::pair<bool, NAsyncWorkPtr> NAsyncWorkResponseQueue::Get()
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (m_List.empty())
		return std::make_pair(false, NAsyncWorkPtr(NULL, ""));
	else
	{
		NAsyncWorkPtr work(m_List.front());
		m_List.pop_front();
		return std::make_pair(true, work);
	}
}

// OFFSET: 0x0077BCFC
// FUNCTION: fn_22960
NAsyncWorkThread::NAsyncWorkThread(NAsyncWorkRequestQueue* in_cpRequestQueue, NAsyncWorkResponseQueue* in_cpResponseQueue)
	: WORKTHREAD("AsyncWorkThread"), m_cpRequestQueue(in_cpRequestQueue), m_cpResponseQueue(in_cpResponseQueue)
{
	m_bOK = false;
	WORKMESSAGEMGR::GetObj()->Insert(GetMyID(), this);
	m_bOK = true;
}

// OFFSET: 0x0077BD99
// FUNCTION: fn_22961
NAsyncWorkThread::~NAsyncWorkThread()
{
	WORKMESSAGEMGR::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x0077BE71
// FUNCTION: fn_22966
void NAsyncWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0077BE5F
// FUNCTION: fn_22965
void NAsyncWorkThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// OFFSET: 0x0077BE7D
// FUNCTION: fn_22967
bool NAsyncWorkThread::Start()
{
	return WORKTHREAD::Begin();
}

// OFFSET: 0x00722866
// FUNCTION: fn_20165
void NAsyncWorkThread::Stop()
{
	WORKTHREAD::End();
}

// OFFSET: 0x0077BE85
// FUNCTION: fn_22968
unsigned int NAsyncWorkThread::ThreadFunction()
{
	while (true)
	{
		HANDLE handles[2] = { m_MessageQueue.GetSemaphoreHandle(), m_cpRequestQueue->GetSemaphoreHandle() };
		DWORD wait = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
		if (wait == WAIT_OBJECT_0)
		{
			std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> msg = m_MessageQueue.Get();
			if (std::tr1::get<0>(msg) == true && std::tr1::get<1>(msg) == MSG_QUIT)
				return 0;
		}
		else if (wait == WAIT_OBJECT_0 + 1)
		{
			NAsyncWorkPtr work = m_cpRequestQueue->Get();
			if (work.Get() != NULL)
			{
				const WORKKEY key = work.Get()->m_Key;
				if (work.Get()->Operate())
					m_cpRequestQueue->PutFront(work);
				else
					m_cpResponseQueue->Put(work);
				m_cpRequestQueue->Complete(key);
				CAsyncWorkNotifyCompleteMgr::GetObj()->Notify(m_cpRequestQueue);
			}
		}
	}
}

// OFFSET: 0x0075B3C2
// FUNCTION: fn_22119
NAsyncWorkMgr::NAsyncWorkMgr(const unsigned int in_ThreadCount)
	: m_cpResponseQueue(NULL), m_ThreadCount(in_ThreadCount), m_cpRequestQueue(NULL)
{
	m_bOK = false;
	if (Create(in_ThreadCount))
		m_bOK = true;
}

// OFFSET: 0x0075B414
// FUNCTION: fn_22120
NAsyncWorkMgr::~NAsyncWorkMgr()
{
	Destroy();
}

// OFFSET: 0x0075B488
// FUNCTION: fn_22122
bool NAsyncWorkMgr::Create(const unsigned int in_ThreadCount)
{
	m_cpRequestQueue = new (std::nothrow) NAsyncWorkRequestQueue;
	if (m_cpRequestQueue == NULL)
		return false;
	if (!m_cpRequestQueue->isOK())
	{
		delete m_cpRequestQueue;
		m_cpRequestQueue = NULL;
		return false;
	}
	m_cpResponseQueue = new (std::nothrow) NAsyncWorkResponseQueue;
	if (m_cpResponseQueue == NULL)
		return false;
	if (!m_cpResponseQueue->isOK())
	{
		delete m_cpResponseQueue;
		m_cpResponseQueue = NULL;
		return false;
	}
	for (unsigned int i = 1; i <= in_ThreadCount; i++)
	{
		NAsyncWorkThread* thread = new (std::nothrow) NAsyncWorkThread(m_cpRequestQueue, m_cpResponseQueue);
		if (thread == NULL)
			return false;
		if (!thread->isOK())
		{
			delete thread;
			return false;
		}
		m_ThreadList.push_back(thread);
	}
	return true;
}

// OFFSET: 0x0075B685
// FUNCTION: fn_22127
void NAsyncWorkMgr::Stop()
{
	for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter)
		(*iter)->Stop();
}

// OFFSET: 0x0075B592
// FUNCTION: fn_22123
void NAsyncWorkMgr::Destroy()
{
	for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter)
		(*iter)->Stop();
	for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter)
		delete *iter;
	if (m_cpRequestQueue != NULL)
	{
		delete m_cpRequestQueue;
		m_cpRequestQueue = NULL;
	}
	if (m_cpResponseQueue != NULL)
	{
		delete m_cpResponseQueue;
		m_cpResponseQueue = NULL;
	}
}

// OFFSET: 0x0075B660
// FUNCTION: fn_22126
bool NAsyncWorkMgr::Start()
{
	for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter)
	{
		if (!(*iter)->Start())
			return false;
	}
	return true;
}

// OFFSET: 0x0075B5F2
// FUNCTION: fn_22124
void NAsyncWorkMgr::Process(const unsigned int in_Count)
{
	for (unsigned int i = 1; i <= in_Count; i++)
	{
		std::pair<bool, NAsyncWorkPtr> work = m_cpResponseQueue->Get();
		if (!work.first)
			return;
		if (work.second.Get() == NULL)
			continue;
		work.second.Get()->Answer();
	}
}

CAsyncWorkMgr* CAsyncWorkMgr::m_cpSelf = NULL;

CAsyncWorkMgr::~CAsyncWorkMgr()
{
}

// OFFSET: 0x006E112A
// FUNCTION: fn_18563
CAsyncWorkMgr::CAsyncWorkMgr(const unsigned int in_ThreadCount) : NAsyncWorkMgr(in_ThreadCount)
{
	m_bOK = false;
	if (Create())
		m_bOK = true;
}

// FOLDED: fn_00608
bool CAsyncWorkMgr::Create()
{
	return true;
}

// the base's, and the work's key and name for the crash report
// OFFSET: 0x006E1338
// FUNCTION: fn_18570
void CAsyncWorkMgr::Process(const unsigned int in_Count)
{
	for (unsigned int i = 1; i <= in_Count; i++)
	{
		std::pair<bool, NAsyncWorkPtr> work = m_cpResponseQueue->Get();
		if (!work.first)
			return;
		NAsyncWork* asyncWork = work.second.Get();
		if (asyncWork == NULL)
			continue;
		CDumpAnalysisHelper::GetObj()->SetAsyncWork((__int64)asyncWork->m_Key, asyncWork->GetName());
		asyncWork->Answer();
	}
}

// OFFSET: 0x006E12B1
// FUNCTION: fn_18568
bool CAsyncWorkMgr::CreateInstance(const unsigned int in_ThreadCount)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) CAsyncWorkMgr(in_ThreadCount);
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

// OFFSET: 0x006E131F
// FUNCTION: fn_18569
void CAsyncWorkMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
