// TIME_EVENT_NOTIFY (TimeEventNotify.h), included by PCItemInventoryMgr.cpp behind AEGIS_ASB6. Target: 0x6528bf-0x65389e.
#include "TimeEventNotify.h"
#include "MacroDetector/CMacroDetectorMgr.h"  // ASB7
#include "Rodex/CRodexMgr.h"  // ASB7
#include "N3MessageMgr.h"
#include "NMessageMgr.h"
typedef NMessageMgr WORKMESSAGEMGR;
#include "N3SyncObject.h"

namespace TIME_EVENT_NOTIFY
{
// OFFSET: 0x0072227D
// FUNCTION: fn_20146
CTimeEventRequestQueue::CTimeEventRequestQueue()
{
	InitializeCriticalSection(&m_CS);
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7fffffff, "");
}

// OFFSET: 0x007222CD
// FUNCTION: fn_20147
CTimeEventRequestQueue::~CTimeEventRequestQueue()
{
	DeleteCriticalSection(&m_CS);
	CloseHandle(m_hSemaphore);
	m_hSemaphore = NULL;
}

bool CTimeEventRequestQueue::WriteCheckArrow(unsigned int in_Time, unsigned int in_AID)
{
	N3SyncObject sync(m_CS);
	TimeEvent event(EVENT_CHECK_ARROW, in_AID, 0, 0, 0, 0);
	m_List.insert(std::pair<const unsigned int, TimeEvent>(in_Time, event));
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
	return true;
}

// OFFSET: 0x00722460
// FUNCTION: fn_20150
bool CTimeEventRequestQueue::Write(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
	unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5)
{
	N3SyncObject sync(m_CS);
	TimeEvent event(in_EventID, in_Param1, in_Param2, in_Param3, in_Param4, in_Param5);
	m_List.insert(std::pair<const unsigned int, TimeEvent>(in_Time, event));
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
	return true;
}

// OFFSET: 0x0072235A
// FUNCTION: fn_20149
TimeEventResult CTimeEventRequestQueue::Read()
{
	N3SyncObject sync(m_CS);
	static const TimeEvent nullEvent;
	if (m_List.empty())
		return std::tr1::make_tuple(false, 0, nullEvent);
	TIMEEVENTLIST::iterator iter = m_List.begin();
	const unsigned int time = iter->first;
	const TimeEvent event = iter->second;
	m_List.erase(iter);
	return std::tr1::make_tuple(true, time, event);
}

// OFFSET: 0x007224ED
// FUNCTION: fn_20151
CTimeEventResponseQueue::CTimeEventResponseQueue()
{
	InitializeCriticalSection(&m_CS);
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7fffffff, "");
}

// the target leaves the semaphore open
// OFFSET: 0x0072253D
// FUNCTION: fn_20152
CTimeEventResponseQueue::~CTimeEventResponseQueue()
{
	DeleteCriticalSection(&m_CS);
}

// FOLDED: fn_20150
bool CTimeEventResponseQueue::Write(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
	unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5)
{
	N3SyncObject sync(m_CS);
	TimeEvent event(in_EventID, in_Param1, in_Param2, in_Param3, in_Param4, in_Param5);
	m_List.insert(std::pair<const unsigned int, TimeEvent>(in_Time, event));
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
	return true;
}

// OFFSET: 0x007225BD
// FUNCTION: fn_20154
TimeEventResult CTimeEventResponseQueue::Read()
{
	N3SyncObject sync(m_CS);
	static const TimeEvent nullEvent;
	if (m_List.empty())
		return std::tr1::make_tuple(false, 0, nullEvent);
	TIMEEVENTLIST::iterator iter = m_List.begin();
	const unsigned int time = iter->first;
	const TimeEvent event = iter->second;
	m_List.erase(iter);
	return std::tr1::make_tuple(true, time, event);
}

// OFFSET: 0x007226C3
// FUNCTION: fn_20155
CTimeEventThread::CTimeEventThread() : EVENTTHREAD("TimeEventThread")
{
	WORKMESSAGEMGR::GetObj()->Insert(GetMyID(), this);
}

// OFFSET: 0x0072274A
// FUNCTION: fn_20156
CTimeEventThread::~CTimeEventThread()
{
	WORKMESSAGEMGR::GetObj()->Remove(GetMyID(), this);
}

// 0x653775
// OFFSET: 0x00722858
// FUNCTION: fn_20164
bool CTimeEventThread::Start()
{
	return Begin() ? true : false;
}

void CTimeEventThread::Stop()
{
	End();
}

// OFFSET: 0x0072284C
// FUNCTION: fn_20163
void CTimeEventThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0072283A
// FUNCTION: fn_20162
void CTimeEventThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(MSG_QUIT, 0, 0);
}

// a turn takes 10 ms: a message, or else a request, or else the events that are due
// OFFSET: 0x0072286E
// FUNCTION: fn_20166
unsigned int CTimeEventThread::ThreadFunction()
{
	bool isQuit = false;
	do
	{
		DWORD startTime = timeGetTime();
		HANDLE handles[2];
		handles[0] = m_MessageQueue.GetSemaphoreHandle();
		handles[1] = CTimeEventNotifyMgr::GetObj()->m_RequestQueue.GetSemaphoreHandle();
		DWORD ret = WaitForMultipleObjects(2, handles, FALSE, 0);
		if (ret == WAIT_OBJECT_0)
		{
			std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> msg = m_MessageQueue.Get();
			if (std::tr1::get<1>(msg) == MSG_QUIT)
				isQuit = true;
		}
		else if (ret == WAIT_OBJECT_0 + 1)
		{
			const TimeEventResult request = CTimeEventNotifyMgr::GetObj()->ReadRequest();
			if (std::tr1::get<0>(request) == true)
				CTimeEventNotifyMgr::GetObj()->InsertEvent(std::tr1::get<1>(request), std::tr1::get<2>(request));
		}
		else
			CTimeEventNotifyMgr::GetObj()->ProcessDueEvent();

		timeGetTime();
		DWORD elapsed = timeGetTime() - startTime;
		if (elapsed < 10)
			Sleep(10 - elapsed);
	} while (!isQuit);
	return 0;
}

CTimeEventNotifyMgr* CTimeEventNotifyMgr::m_pSelf = NULL;

// OFFSET: 0x00721A3F
// FUNCTION: fn_20117
CTimeEventNotifyMgr::CTimeEventNotifyMgr()
{
	m_isOK = true;
}

// OFFSET: 0x00721AA6
// FUNCTION: fn_20118
CTimeEventNotifyMgr::~CTimeEventNotifyMgr()
{
}

// OFFSET: 0x00721B93
// FUNCTION: fn_20121
bool CTimeEventNotifyMgr::CreateInstance()
{
	if (m_pSelf != NULL)
		return false;
	m_pSelf = new (std::nothrow) CTimeEventNotifyMgr;
	if (m_pSelf == NULL)
		return false;
	if (!m_pSelf->m_isOK)
	{
		delete m_pSelf;
		m_pSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00721C01
// FUNCTION: fn_20122
void CTimeEventNotifyMgr::DestroyInstance()
{
	if (m_pSelf != NULL)
	{
		delete m_pSelf;
		m_pSelf = NULL;
	}
}

void CTimeEventNotifyMgr::AddCheckArrow(unsigned int in_AID)
{
	m_RequestQueue.WriteCheckArrow(timeGetTime() + 100, in_AID);
}

// OFFSET: 0x00721C4D
// FUNCTION: fn_20124
TimeEventResult CTimeEventNotifyMgr::ReadRequest()
{
	return m_RequestQueue.Read();
}

// the answer's time is now plus the event's time in the target too; it only orders the queue
// OFFSET: 0x00721CA9
// FUNCTION: fn_20127
bool CTimeEventNotifyMgr::WriteResponse(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
	unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5)
{
	return m_ResponseQueue.Write(timeGetTime() + in_Time, in_EventID, in_Param1, in_Param2, in_Param3, in_Param4, in_Param5);
}

// OFFSET: 0x00721C62
// FUNCTION: fn_20125
TimeEventResult CTimeEventNotifyMgr::ReadResponse()
{
	return m_ResponseQueue.Read();
}

// OFFSET: 0x00721C7A
// FUNCTION: fn_20126
void CTimeEventNotifyMgr::AddEvent(unsigned int in_Delay, unsigned short in_EventID, unsigned int in_Param0,
	unsigned int in_Param1, unsigned int in_Param2, unsigned int in_Param3, unsigned int in_Param4)
{
	m_RequestQueue.Write(timeGetTime() + in_Delay, in_EventID, in_Param0, in_Param1, in_Param2, in_Param3, in_Param4);
}

void CTimeEventNotifyMgr::AddLevelUpRecovery(unsigned int in_AID)
{
	static const unsigned int s_wearPlaces[] = {
		0x1, 0x10, 0x20, 0x2, 0x4, 0x40, 0x8, 0x80, 0x100, 0x200, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000
	};
	for (int i = 0; i < sizeof(s_wearPlaces) / sizeof(s_wearPlaces[0]); ++i)
		AddEvent(100, EVENT_LEVELUP_ITEM, in_AID, s_wearPlaces[i]);
	m_RequestQueue.Write(timeGetTime() + 200, EVENT_LEVELUP_RECOVERY, in_AID, 0, 0, 0, 0);
}

// OFFSET: 0x00721D66
// FUNCTION: fn_20129
bool CTimeEventNotifyMgr::IsUniqueEvent(unsigned short in_EventID)
{
	switch (in_EventID)
	{
	case EVENT_UNIQUE_1:
	case EVENT_UNIQUE_3:
	case EVENT_UNIQUE_8:
	case EVENT_SWAP_EQUIP:
		return true;
	}
	return false;
}

// OFFSET: 0x00721CDB
// FUNCTION: fn_20128
bool CTimeEventNotifyMgr::InsertEvent(unsigned int in_Time, const TimeEvent in_Event)
{
	if (IsUniqueEvent(in_Event.EventID) == true)
	{
		for (TIMEEVENTLIST::const_iterator iter = m_EventList.begin(); iter != m_EventList.end(); ++iter)
		{
			const TimeEvent event = iter->second;
			if (event == in_Event)
				return false;
		}
	}
	m_EventList.insert(std::pair<const unsigned int, TimeEvent>(in_Time, in_Event));
	return true;
}

// at most 1000 in a turn
// OFFSET: 0x00721D90
// FUNCTION: fn_20130
void CTimeEventNotifyMgr::ProcessDueEvent()
{
	if (m_EventList.empty())
		return;
	for (int i = 0; i < 1000; i++)
	{
		const DWORD now = timeGetTime();
		TIMEEVENTLIST::iterator iter = m_EventList.begin();
		if (m_EventList.end() == iter)
			break;
		const unsigned int time = iter->first;
		if (now < time)
			break;
		WriteResponse(time, iter->second.EventID, iter->second.param1, iter->second.param2, iter->second.param3,
			iter->second.param4, iter->second.param5);
		m_EventList.erase(iter);
	}
}

// OFFSET: 0x00721DFA
// FUNCTION: fn_20131
bool CTimeEventNotifyMgr::Start()
{
	return m_Thread.Start();
}

void CTimeEventNotifyMgr::Stop()
{
	m_Thread.Stop();
}

// OFFSET: 0x00721E87
// FUNCTION: fn_20135
void CTimeEventNotifyMgr::ProcessRefining(const unsigned int in_AID, const unsigned int in_ITID, const unsigned int in_IsSuccess,
	const unsigned int in_Level)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		char name[24];
		int ITID;
		unsigned char refiningLevel;
		bool isSuccess;
	} packet;
#pragma pack(pop)
	packet.PacketType = 0x2f09;  // the inter server tells every zone (0x2f0a) what came out of a refining (packet 0xada)
	strncpy_s(packet.name, sizeof(packet.name), pc->m_characterInfo.characterName, _TRUNCATE);
	packet.ITID = in_ITID;
	packet.refiningLevel = (unsigned char)in_Level;
	packet.isSuccess = in_IsSuccess > 0;
	CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x00721EFE
// FUNCTION: fn_20136
void CTimeEventNotifyMgr::ProcessMacroDetector(const unsigned int in_AID, const unsigned int in_LimitTime)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL && pc->m_macroDetector.m_isWaiting && in_LimitTime == pc->m_macroDetector.m_LimitTime)
		CMacroDetectorMgr::GetObj()->OnTimeout(pc);
}

// OFFSET: 0x00721F39
// FUNCTION: fn_20137
void CTimeEventNotifyMgr::ProcessCheckArrow(const unsigned int in_AID)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL)
		pc->m_pcitemInventoryMgr.CheckArrow();
}

// the effects of the item worn there start again
// OFFSET: 0x00721F5F
// FUNCTION: fn_20138
void CTimeEventNotifyMgr::ProcessLevelUpItem(const unsigned int in_AID, const WEARLOCATION in_Location)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL)
	{
		pc->m_pcitemInventoryMgr.EndItemEffectAt(in_Location);
		pc->m_pcitemInventoryMgr.StartItemEffectAt(in_Location);
	}
}

// OFFSET: 0x00721F98
// FUNCTION: fn_20139
void CTimeEventNotifyMgr::ProcessUnreadMail(const unsigned int in_AID)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->RequestUnread(in_AID, pc->GetCharacterID());
}

// OFFSET: 0x00721FCD
// FUNCTION: fn_20140
void CTimeEventNotifyMgr::ProcessUnreadAccountMail(const unsigned int in_AID)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->RequestUnreadGlobal(in_AID);
}

// OFFSET: 0x00721FF4
// FUNCTION: fn_20141
void CTimeEventNotifyMgr::ProcessLevelUpRecovery(const unsigned int in_AID)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL)
	{
		pc->UpdateParameterValue(VAR_HP, pc->GetMaxHP());
		pc->UpdateParameterValue(VAR_SP, pc->GetMaxSP());
	}
}

// OFFSET: 0x0072203C
// FUNCTION: fn_20142
void CTimeEventNotifyMgr::ProcessFallingStar(const unsigned int in_AID, const unsigned int in_TargetAID, const unsigned int in_Level)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc != NULL && pc->m_pcClientUpdater.IsSendable())
		g_skillTypeInfoMgr.SendMsg(pc, SKID_SJ_FALLINGSTAR_ATK2, SM_USE_SKILL, in_Level, in_TargetAID, 0, MSGpar::CVar());
}

// OFFSET: 0x00722086
// FUNCTION: fn_20143
void CTimeEventNotifyMgr::ProcessSwapEquip(const unsigned int in_AID, const unsigned int in_Location, const unsigned short in_Index)
{
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL || !pc->m_pcClientUpdater.IsSendable() || pc->m_pcitemInventoryMgr.SearchItem(0, in_Index) == NULL)
		return;
	const std::vector<std::pair<unsigned long, unsigned short> > worn = pc->m_pcitemInventoryMgr.GetEquipedItems(in_Location);
	if (worn.begin() != worn.end())
	{
		// what was worn goes into the set
		// OFFSET: 0x00721E33
		// FUNCTION: fn_20134
		std::for_each(worn.begin(), worn.end(), [&pc](const std::pair<unsigned long, unsigned short>& in_item)
		{
			pc->m_pcitemInventoryMgr.TakeOffEquip(in_item.first);
			pc->m_pcitemInventoryMgr.AddSwapEquip(in_item.first, in_item.second, true, true);
		});
	}
	pc->WearEquip(in_Index, in_Location);
}

// OFFSET: 0x00722126
// FUNCTION: fn_20144
void CTimeEventNotifyMgr::Process()
{
	TimeEventResult response = ReadResponse();
	if (!std::tr1::get<0>(response))
		return;
	const TimeEvent& event = std::tr1::get<2>(response);
	if (EVENT_NONE == event.EventID)
		return;
	switch (event.EventID)
	{
	case EVENT_LEVELUP_ITEM: ProcessLevelUpItem(event.param1, event.param2); break;
	case EVENT_LEVELUP_RECOVERY: ProcessLevelUpRecovery(event.param1); break;
	case EVENT_UNREAD_MAIL: ProcessUnreadMail(event.param1); break;
	case EVENT_UNREAD_ACCOUNT_MAIL: ProcessUnreadAccountMail(event.param1); break;
	case EVENT_CHECK_ARROW: ProcessCheckArrow(event.param1); break;
	case EVENT_MACRO_DETECTOR: ProcessMacroDetector(event.param1, event.param2); break;
	case EVENT_SWAP_EQUIP: ProcessSwapEquip(event.param1, event.param2, event.param3); break;
	case EVENT_FALLING_STAR: ProcessFallingStar(event.param1, event.param2, event.param3); break;
	case EVENT_REFINING: ProcessRefining(event.param1, event.param2, event.param3, event.param4); break;
	case EVENT_UNKNOWN_13: break;
	default:
		NCriticalErrorLog::GetObj()->WriteFmt("TimeEventNotify\\CTimeEventProcess.cpp", 110, "unknown event id. [event_id: %d]", event.EventID);
		break;
	}
}
}
