// LTCG passes `this` in ebx to the constructor, in esi to Begin and Resume, in eax to End. The base build's linker
// folded (ICF) Resume with N3Thread's (gravity/shared), under N3Thread's name.
#include "NThread.h"
#include <process.h>

// OFFSET: 0x006C164D
// FUNCTION: fn_17666
NThread::NThread(const std::string in_Name)
	: m_State(STATE_NONE), m_Name(in_Name)
{
	m_hThread = NULL;
	m_ThreadID = 0;
	m_bOK = true;
}

// OFFSET: 0x006C16A5
// FUNCTION: fn_17667
NThread::~NThread()
{
	this->End();
}

// OFFSET: 0x006C17BA
// FUNCTION: fn_17672
unsigned int __stdcall NThread::ThreadFunctionCaller(void* in_pParam)
{
	return static_cast<NThread*>(in_pParam)->ThreadFunction();
}

// OFFSET: 0x006C175B
// FUNCTION: fn_17670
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
		WaitForSingleObject(m_hThread, INFINITE);
		CloseHandle(m_hThread);
		m_hThread = NULL;
		m_State = STATE_NONE;
		break;
	}
}

// OFFSET: 0x006C1719
// FUNCTION: fn_17669
bool NThread::Begin()
{
	if (m_hThread != NULL || m_State != STATE_NONE)
		return false;

	m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
	if (m_hThread == NULL)
		return false;

	ResumeThread(m_hThread);
	m_State = STATE_RUN;
	return true;
}

// FOLDED: fn_17671
void NThread::Resume()
{
	if (m_State != STATE_SUSPEND)
		return;
	if (ResumeThread(m_hThread) != (DWORD)-1)
		m_State = STATE_RUN;
}
