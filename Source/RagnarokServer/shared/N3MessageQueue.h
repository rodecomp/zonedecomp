// N3MessageQueue: a thread's message queue (message, wParam, lParam) with a semaphore counting the queued messages.
// Decompiled (no lobby copy); names and layout from the base build's PDB.
#pragma once
#include <windows.h>
#include <deque>
#include <tuple>

class N3MessageQueue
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

public:
	N3MessageQueue();
	virtual ~N3MessageQueue();
};
