// ASB6 0x69f1ea-0x69f683 and 0x686844-0x686885 (see NSystemAsb6.h), included by N3MessageMgr.cpp.
#include "NSystemAsb6.h"
#include "N3SyncObject.h"
#include <process.h>

// OFFSET: 0x00755009
// FUNCTION: fn_21832
N2SyncObject::N2SyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS)
{
	EnterCriticalSection(&m_CS);
}

// OFFSET: 0x00755029
// FUNCTION: fn_21833
N2SyncObject::~N2SyncObject()
{
	LeaveCriticalSection(&m_CS);
}

namespace NSYSTEM
{
// OFFSET: 0x0075A81F
// FUNCTION: fn_22086
NSyncObject::NSyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS)
{
	EnterCriticalSection(&m_CS);
}

// OFFSET: 0x0075A83F
// FUNCTION: fn_22087
NSyncObject::~NSyncObject()
{
	LeaveCriticalSection(&m_CS);
}

// OFFSET: 0x0076EDF1
// FUNCTION: fn_22513
NMessageQueue::NMessageQueue()
: m_hSemaphore(NULL), m_bOK(false)
{
	InitializeCriticalSection(&m_CS);
	m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
	if (m_hSemaphore != NULL)
		m_bOK = true;
}

// OFFSET: 0x0076EE55
// FUNCTION: fn_22514
NMessageQueue::~NMessageQueue()
{
	if (m_hSemaphore != NULL)
	{
		CloseHandle(m_hSemaphore);
		m_hSemaphore = NULL;
	}
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076EF62
// FUNCTION: fn_22517
void NMessageQueue::Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam)
{
	N3SyncObject sync(m_CS);
	m_Queue.push_back(lcData(in_Message, in_wParam, in_lParam));
	ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x0076EEE1
// FUNCTION: fn_22516
std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> NMessageQueue::Get()
{
	N3SyncObject sync(m_CS);
	if (m_Queue.empty())
		return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(false, 0, 0, 0);

	lcData data = m_Queue.front();
	m_Queue.pop_front();
	return std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(true, data.m_Message,
		data.m_wParam, data.m_lParam);
}

// OFFSET: 0x0076EC0A
// FUNCTION: fn_22506
NThread::NThread(const std::string in_Name) : m_State(STATE_NONE), m_Name(in_Name)
{
	m_hThread = NULL;
	m_ThreadID = 0;
	m_bOK = true;
}

// OFFSET: 0x0076EC62
// FUNCTION: fn_22507
NThread::~NThread()
{
	this->End();
}

// OFFSET: 0x0076EDD7
// FUNCTION: fn_22512
unsigned int __stdcall NThread::ThreadFunctionCaller(void* in_pParam)
{
	NThread* thread = static_cast<NThread*>(in_pParam);
	unsigned int result = thread->ThreadFunction();
	thread->m_State = STATE_END;
	return result;
}

// FOLDED: fn_17671
void NThread::Resume()
{
	if (m_State != STATE_SUSPEND)
		return;
	if (ResumeThread(m_hThread) != (DWORD)-1)
		m_State = STATE_RUN;
}

// OFFSET: 0x0076ED2F
// FUNCTION: fn_22510
void NThread::End()
{
	switch (m_State)
	{
	case STATE_NONE:
		return;
	case STATE_SUSPEND:
		this->Resume();
	case STATE_RUN:
		this->PostThreadQuitMessage();
		WaitForSingleObject(m_hThread, 3000);
	case STATE_END:
		if (m_hThread != NULL)
		{
			CloseHandle(m_hThread);
			m_hThread = NULL;
		}
		m_State = STATE_NONE;
		break;
	}
}

// the thread's name for the debugger, as Microsoft's documentation shows it
// OFFSET: 0x0076ED7E
// FUNCTION: fn_22511
static void SetThreadName(DWORD in_ThreadID, const char* in_Name)
{
#pragma pack(push, 8)
	struct THREADNAME_INFO
	{
		DWORD dwType;
		LPCSTR szName;
		DWORD dwThreadID;
		DWORD dwFlags;
	};
#pragma pack(pop)
	THREADNAME_INFO info;
	info.dwType = 0x1000;
	info.szName = in_Name;
	info.dwThreadID = in_ThreadID;
	info.dwFlags = 0;
	__try
	{
		RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
	}
}

// OFFSET: 0x0076ECD6
// FUNCTION: fn_22509
bool NThread::Begin()
{
	if (m_hThread != NULL || m_State != STATE_NONE)
		return false;

	m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
	if (m_hThread == NULL)
		return false;

	ResumeThread(m_hThread);
	m_State = STATE_RUN;
	SetThreadName(m_ThreadID, m_Name.c_str());
	return true;
}

// GLOBAL: gl_03600
unsigned int NObject::m_LastID = 0;

// OFFSET: 0x0076EBCA
// FUNCTION: fn_22503
NObject::NObject()
{
	m_MyID = ++m_LastID;
}

// OFFSET: 0x0076EBE1
// FUNCTION: fn_22504
NObject::~NObject()
{
}
}
