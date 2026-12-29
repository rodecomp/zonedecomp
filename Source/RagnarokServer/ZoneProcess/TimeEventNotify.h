// TIME_EVENT_NOTIFY (ASB6 and ASB7): events that become due after a time. The zone asks for one (AddCheckArrow), the
// manager's own thread keeps it until its time and hands it back, and Process, called once a turn of the main loop,
// runs it. Class and namespace names are the target's (RTTI and its file name TimeEventNotify\CTimeEventProcess.cpp);
// member names are ours. The target builds the thread on NObject, NInter, NThread and NMessageQueue, new copies of the
// N3 classes (shared/NSystemAsb6.h). TimeEventNotifyAsb6.inc holds the
// functions.
#pragma once
#include "CRemainderProcess.h"

#include "stdafx.h"
#include <map>
#include <tuple>
#include "../shared/N3Inter.h"
#include "../shared/N3MessageQueue.h"
#include "../shared/N3Object.h"
#include "../shared/N3Thread.h"

namespace TIME_EVENT_NOTIFY
{
	typedef N3Object EVENTOBJECT;
	typedef N3Thread EVENTTHREAD;
	typedef N3MessageQueue EVENTMESSAGEQUEUE;

	enum enumEvent
	{
		EVENT_NONE = 0,
		EVENT_UNIQUE_1 = 1,     // 1 and 3 may wait once only with the same parameters; nothing in ASB6 asks for them
		EVENT_UNIQUE_3 = 3,
		EVENT_CHECK_ARROW = 5,  // param[0]: the player's AID
		EVENT_MACRO_DETECTOR = 7,  // param[0]: the player's AID, param[1]: the time its answer was due
		EVENT_SWAP_EQUIP = 9,  // param: the player's AID, the wear position, the item's index
		EVENT_LEVELUP_ITEM = 1,  // param: the player's AID, the wear position; name ours
		EVENT_REFINING = 11,  // param: the player's AID, the item's ID, whether it went well, the level; name ours
		EVENT_LEVELUP_RECOVERY = 2,  // param[0]: the player's AID; name ours
		EVENT_UNIQUE_8 = 8,
		EVENT_UNREAD_MAIL = EVENT_UNIQUE_3,  // param[0]: the player's AID; count its unread mails, names ours
		EVENT_UNREAD_ACCOUNT_MAIL = EVENT_UNIQUE_8,  // the same in the global database
		EVENT_FALLING_STAR = 10,  // param: the player's AID, the target's AID, the level
		EVENT_UNKNOWN_13 = 13,  // 0x7221f4: known, nothing is done
	};

	struct TimeEvent
	{
		TimeEvent() : EventID(EVENT_NONE), param1(0), param2(0), param3(0), param4(0), param5(0) {}
		TimeEvent(unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2, unsigned int in_Param3,
			unsigned int in_Param4, unsigned int in_Param5)
			: EventID(in_EventID), param1(in_Param1), param2(in_Param2), param3(in_Param3), param4(in_Param4), param5(in_Param5)
		{
		}
		~TimeEvent() {}
		// OFFSET: 0x00721B2E
		// FUNCTION: fn_20119
		bool operator==(const TimeEvent& in_Other) const  // 0x721b2e
		{
			return EventID == in_Other.EventID && param1 == in_Other.param1 && param2 == in_Other.param2
				&& param3 == in_Other.param3 && param4 == in_Other.param4 && param5 == in_Other.param5;
		}

		unsigned short EventID;
		unsigned int param1;
		unsigned int param2;
		unsigned int param3;
		unsigned int param4;
		unsigned int param5;
	};

	// true, the time and the event, or false when the queue was empty
	typedef std::tr1::tuple<bool, unsigned int, TimeEvent> TimeEventResult;

	typedef std::multimap<unsigned int, TimeEvent> TIMEEVENTLIST;  // by time

	class CTimeEventRequestQueue
	{
	public:
		CTimeEventRequestQueue();
		virtual ~CTimeEventRequestQueue();

		bool WriteCheckArrow(unsigned int in_Time, unsigned int in_AID);
		bool Write(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
			unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5);  // 0x722460
		TimeEventResult Read();
		HANDLE GetSemaphoreHandle() const { return m_hSemaphore; }

	private:
		HANDLE m_hSemaphore;      // +4
		CRITICAL_SECTION m_CS;    // +8
		TIMEEVENTLIST m_List;     // +0x20
	};

	class CTimeEventResponseQueue
	{
	public:
		CTimeEventResponseQueue();
		virtual ~CTimeEventResponseQueue();

		bool Write(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
			unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5);
		TimeEventResult Read();

	private:
		HANDLE m_hSemaphore;      // +4
		CRITICAL_SECTION m_CS;    // +8
		TIMEEVENTLIST m_List;     // +0x20
	};

	class CTimeEventThread : public EVENTOBJECT, public N3Inter, public EVENTTHREAD
	{
	public:
		enum
		{
			MSG_QUIT = 0x60000,
		};

		CTimeEventThread();
		virtual ~CTimeEventThread();

		bool Start();
		void Stop();

		virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
		virtual void PostThreadQuitMessage();

	private:
		virtual unsigned int ThreadFunction();

		EVENTMESSAGEQUEUE m_MessageQueue;
	};

	class CTimeEventNotifyMgr : public CRemainderProcess
	{
	public:
		static bool CreateInstance();
		static void DestroyInstance();
		static CTimeEventNotifyMgr* GetObj() { return m_pSelf; }

		bool Start();
		void Stop();
		virtual void Process();  // the main loop's part: one due event a turn
		// OFFSET: 0x00721C1A
		// FUNCTION: fn_20123
		virtual std::string GetName() const { return "CTimeEventNotifyMgr"; }  // 0x721c1a

		// the player's arrow is checked in 100 ms
		void AddCheckArrow(unsigned int in_AID);
		void AddEvent(unsigned int in_Delay, unsigned short in_EventID, unsigned int in_Param0 = 0, unsigned int in_Param1 = 0,
			unsigned int in_Param2 = 0, unsigned int in_Param3 = 0, unsigned int in_Param4 = 0);  // 0x721c7a
		// HP and SP are filled once more 200 ms after a level-up (0x4ee11e)
		void AddLevelUpRecovery(unsigned int in_AID);

	private:
		friend class CTimeEventThread;

		CTimeEventNotifyMgr();
		virtual ~CTimeEventNotifyMgr();

		static bool IsUniqueEvent(unsigned short in_EventID);
		TimeEventResult ReadRequest();                                       // the thread's
		bool WriteResponse(unsigned int in_Time, const unsigned short in_EventID, unsigned int in_Param1, unsigned int in_Param2,
			unsigned int in_Param3, unsigned int in_Param4, unsigned int in_Param5);  // the thread's
		TimeEventResult ReadResponse();
		bool InsertEvent(unsigned int in_Time, const TimeEvent in_Event);    // the thread's
		void ProcessDueEvent();                                              // the thread's

		bool m_isOK;                              // +4
		CTimeEventThread m_Thread;                // +8
		CTimeEventRequestQueue m_RequestQueue;    // +0x80
		CTimeEventResponseQueue m_ResponseQueue;  // +0xb0
		TIMEEVENTLIST m_EventList;                // +0xe0

		// one for each event (0x721e87-0x722086, names ours)
		void ProcessRefining(const unsigned int in_AID, const unsigned int in_ITID, const unsigned int in_IsSuccess, const unsigned int in_Level);
		void ProcessMacroDetector(const unsigned int in_AID, const unsigned int in_LimitTime);
		void ProcessCheckArrow(const unsigned int in_AID);
		void ProcessLevelUpItem(const unsigned int in_AID, const WEARLOCATION in_Location);
		void ProcessUnreadMail(const unsigned int in_AID);
		void ProcessUnreadAccountMail(const unsigned int in_AID);
		void ProcessLevelUpRecovery(const unsigned int in_AID);
		void ProcessFallingStar(const unsigned int in_AID, const unsigned int in_TargetAID, const unsigned int in_Level);
		void ProcessSwapEquip(const unsigned int in_AID, const unsigned int in_Location, const unsigned short in_Index);

		static CTimeEventNotifyMgr* m_pSelf;      // target 0x860bb4
	};
}
