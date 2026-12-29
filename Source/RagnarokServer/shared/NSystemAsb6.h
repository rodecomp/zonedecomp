// ASB6's own thread, object, message queue and lock classes (0x69f1ea-0x69f683) for the asynchronous work threads and the
// time event thread. Their global names in the exe's RTTI are NThread, NObject, NMessageQueue and NSyncObject; the
// 2013 classes of those names are called NX... there. Here 2013's keep their names, so these are in a namespace (ours).
// N2SyncObject (0x686844) is a third copy of the lock, for the database log.
#pragma once
#include <windows.h>
#include <deque>
#include <string>
#include <tuple>

class N2SyncObject
{
private:
	CRITICAL_SECTION& m_CS;

public:
	N2SyncObject(CRITICAL_SECTION& in_CS);
	virtual ~N2SyncObject();
};

namespace NSYSTEM
{
	class NSyncObject
	{
	private:
		CRITICAL_SECTION& m_CS;

	public:
		NSyncObject(CRITICAL_SECTION& in_CS);
		virtual ~NSyncObject();
	};

	class NObject
	{
	private:
		unsigned int m_MyID;
		static unsigned int m_LastID;  // name ours

	public:
		const unsigned int GetMyID() const { return m_MyID; }

		NObject();
		virtual ~NObject();
	};

	class NInter
	{
	public:
		virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) = 0;

		// INLINED
		NInter() {}
		// OFFSET: 0x007227DE
		// FUNCTION: fn_20157
		virtual ~NInter() {}
	};

	class NMessageQueue
	{
	private:
		class lcData
		{
		public:
			unsigned int m_Message;
			unsigned int m_wParam;
			unsigned int m_lParam;

			lcData(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam)
				: m_Message(in_Message), m_wParam(in_wParam), m_lParam(in_lParam) {}
		};

		CRITICAL_SECTION m_CS;
		std::deque<lcData> m_Queue;
		HANDLE m_hSemaphore;
		bool m_bOK;

	public:
		bool isOK() const { return m_bOK; }
		HANDLE GetSemaphoreHandle() const { return m_hSemaphore; }
		void Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam);
		std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> Get();

		NMessageQueue();
		virtual ~NMessageQueue();
	};

	class NThread
	{
	public:
		enum enumState  // names ours
		{
			STATE_NONE = 0,
			STATE_RUN = 1,
			STATE_SUSPEND = 2,
			STATE_END = 3,  // ThreadFunction has returned
		};

	private:
		unsigned long m_ThreadID;
		bool m_bOK;
		enumState m_State;
		HANDLE m_hThread;
		const std::string m_Name;

	public:
		bool isOK() const { return m_bOK; }
		bool Begin();
		void End();
		void Resume();
		NThread(const std::string in_Name);
		virtual ~NThread();

	private:
		static unsigned int __stdcall ThreadFunctionCaller(void* in_pParam);
		virtual unsigned int ThreadFunction() = 0;

	public:
		virtual void PostThreadQuitMessage() = 0;
	};
}
