// LTCG passes Destory's and isOK's `this` in eax, Start's and ThreadFunction_Message's in edi, Stop's in eax.
#include "NAsyncDBThread.h"
#include "NAsyncDBRequestCircularQueue.h"
#include "NAsyncDBResponseCircularQueue.h"
#include "NAsyncDBWork.h"
#include "NInterMessageSystem.h"
#include <stdlib.h>

// OFFSET: 0x006D23B9
// FUNCTION: fn_18154
NAsyncDBThread::NAsyncDBThread(const unsigned int in_hMotherInter, const std::string in_ODBCConnectionStr,
	NAsyncDBRequestCircularQueue* const in_cpRequestCircularQueue,
	NAsyncDBResponseCircularQueue* const in_cpResponseCircularQueue)
	: NObject("NAsyncDBThread"), NThread("NAsyncDBThread"), m_hMessageEvent(NULL),
	  m_ODBCConnectionStr(in_ODBCConnectionStr), m_hMotherInter(in_hMotherInter),
	  m_vcpRequestCircularQueue(in_cpRequestCircularQueue), m_vcpReponseCircularQueue(in_cpResponseCircularQueue),
	  m_State(STATE_DISCONNECT)
{
	m_bOK = false;
	NInterMessageSystem::GetObj()->Insert(GetMyID(), this);
	if (false == NThread::isOK())
		return;
	if (false == Create())
		return;
	m_bOK = true;
}

// OFFSET: 0x006D24D7
// FUNCTION: fn_18155
NAsyncDBThread::~NAsyncDBThread()
{
	Destory();
	NInterMessageSystem::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x006D25E0
// FUNCTION: fn_18160
void NAsyncDBThread::Destory()
{
	if (NULL != m_hMessageEvent)
	{
		::CloseHandle(m_hMessageEvent);
		m_hMessageEvent = NULL;
	}
}

// OFFSET: 0x006D25C5
// FUNCTION: fn_18159
bool NAsyncDBThread::Create()
{
	m_hMessageEvent = ::CreateWaitableTimerA(NULL, FALSE, NULL);
	if (NULL == m_hMessageEvent)
		return false;
	return true;
}

// OFFSET: 0x006D2701
// FUNCTION: fn_18164
bool NAsyncDBThread::Start()
{
	if (STATE_DISCONNECT == m_State)
	{
		if (true == m_ODBCCtrl.Connect(m_ODBCConnectionStr))
		{
			m_State = STATE_CONNECT;
		}
		else
		{
			MessageBoxA(NULL, "database connect error \n NAsyncDBThread", "NAsyncDBThread", MB_OK);
			return false;
		}
	}
	if (false == this->Begin())
		return false;
	return true;
}

// OFFSET: 0x006D277C
// FUNCTION: fn_18165
void NAsyncDBThread::Stop()
{
	this->End();
}

// OFFSET: 0x006D26E1
// FUNCTION: fn_18163
void NAsyncDBThread::PostThreadQuitMessage()
{
	PostInterMessage(GetMyID(), GetTickCount(), 0, 0, 0);
}

// OFFSET: 0x006D2953
// FUNCTION: fn_18168
const bool NAsyncDBThread::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D2882
// FUNCTION: fn_18167
const bool NAsyncDBThread::ThreadFunction_Message()
{
	unsigned int FromInter = 0;
	int Message = 0;
	int wParam = 0;
	int lParam = 0;
	if (false == PeekInterMessage(GetTickCount(), FromInter, Message, wParam, lParam, true))
		return true;

	switch (Message)
	{
	case 0:
		return false;
	case 1:
		if (STATE_DISCONNECT == m_State)
		{
			if (true == m_ODBCCtrl.Connect(m_ODBCConnectionStr))
			{
				m_State = STATE_CONNECT;
				NInterMessageSystem::GetObj()->PostInterMessage(m_hMotherInter, GetMyID(), GetTickCount(), 3, 0, 0);
			}
			else
			{
				m_State = STATE_DISCONNECT;
				NInterMessageSystem::GetObj()->PostInterMessage(m_hMotherInter, GetMyID(), GetTickCount(), 2, 0, 0);
			}
		}
		break;
	}
	return true;
}

// The lobby's N2DBLogThread shape: each wait handles its own message (the compiler merges the two message calls,
// so the single wait jumps into the multiple wait's message path).
// OFFSET: 0x006D2784
// FUNCTION: fn_18166
unsigned int NAsyncDBThread::ThreadFunction()
{
	while (true)
	{
		if (STATE_CONNECT != m_State)
		{
			::WaitForSingleObject(m_hMessageEvent, INFINITE);
			if (false == ThreadFunction_Message())
				return 0;
		}
		else
		{
			HANDLE hEvents[2] = { m_vcpRequestCircularQueue->GetEventObj(), m_hMessageEvent };
			DWORD ret = ::WaitForMultipleObjects(2, hEvents, FALSE, INFINITE);
			if (WAIT_OBJECT_0 + 1 == ret)
			{
				if (false == ThreadFunction_Message())
					return 0;
				continue;
			}
			else
			{
				NAsyncDBWork* cpWork = m_vcpRequestCircularQueue->Read3();
				if (NULL == cpWork)
					continue;
				if (false == cpWork->ExecQuery(m_ODBCCtrl))
				{
					m_ODBCCtrl.Disconnect();
					m_State = STATE_DISCONNECT;
					NInterMessageSystem::GetObj()->PostInterMessage(m_hMotherInter, GetMyID(), GetTickCount() + 1, 4,
						0, 0);
				}
				m_vcpRequestCircularQueue->Complete3(cpWork);
				CAsyncWorkNotifyCompleteMgr::GetObj()->Notify(m_vcpRequestCircularQueue);
				if (false == m_vcpReponseCircularQueue->Write(cpWork))
					NInterMessageSystem::GetObj()->PostInterMessage(m_hMotherInter, GetMyID(), GetTickCount(), 5,
						(int)cpWork, 0);
				continue;
			}
		}
	}
	return 0;
}

// OFFSET: 0x006D267B
// FUNCTION: fn_18162
void NAsyncDBThread::PostInterMessage(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS,
	const int in_Message, const int in_wParam, const int in_lParam)
{
	if (NULL == this)
		return;
	m_MessageQueue.Post(in_FromInter, in_ExecTimeMS, in_Message, in_wParam, in_lParam);
	LARGE_INTEGER DueTime;
	DueTime.QuadPart = -10000LL * abs((int)(GetTickCount() - m_MessageQueue.GetFirstExecTimeMS()));
	::SetWaitableTimer(m_hMessageEvent, &DueTime, 0, NULL, NULL, FALSE);
}

// OFFSET: 0x006D25FD
// FUNCTION: fn_18161
bool NAsyncDBThread::PeekInterMessage(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter,
	int& out_Message, int& out_wParam, int& out_lParam, const bool in_bRemove)
{
	bool bResult = m_MessageQueue.Peek(out_FromInter, out_Message, out_wParam, out_lParam, in_bRemove);
	if (true == bResult && true == in_bRemove && false == m_MessageQueue.isEmpty())
	{
		LARGE_INTEGER DueTime;
		DueTime.QuadPart = ((__int64)GetTickCount() - (__int64)m_MessageQueue.GetFirstExecTimeMS()) * 10000;
		::SetWaitableTimer(m_hMessageEvent, &DueTime, 0, NULL, NULL, FALSE);
	}
	return bResult;
}
