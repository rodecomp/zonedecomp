// LTCG passes `this` in ebx to the constructor, in esi to Begin, in eax to End and SetThreadAffinityMask. The base
// build's linker folded (ICF) Resume with the zone's NThread's, which keeps it under this name.
#include "N3Thread.h"
#include <process.h>

// OFFSET: 0x00755B17
// FUNCTION: fn_21866
N3Thread::N3Thread(const std::string in_Name)
	: m_State(STATE_NONE), m_Name(in_Name)
{
	m_hThread = NULL;
	m_ThreadID = 0;
	m_bOK = true;
}

// OFFSET: 0x00755B6F
// FUNCTION: fn_21867
N3Thread::~N3Thread()
{
	this->End();
}

// OFFSET: 0x00755C7A
// FUNCTION: fn_21872
unsigned int __stdcall N3Thread::ThreadFunctionCaller(void* in_pParam)
{
	return static_cast<N3Thread*>(in_pParam)->ThreadFunction();
}

// OFFSET: 0x00755C25
// FUNCTION: fn_21870
void N3Thread::End()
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
		CloseHandle(m_hThread);
		m_hThread = NULL;
		m_State = STATE_NONE;
		break;
	}
}

// OFFSET: 0x00755BE3
// FUNCTION: fn_21869
bool N3Thread::Begin()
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

// OFFSET: 0x006C179A
// FUNCTION: fn_17671
void N3Thread::Resume()
{
	if (m_State != STATE_SUSPEND)
		return;
	if (ResumeThread(m_hThread) != (DWORD)-1)
		m_State = STATE_RUN;
}

// OFFSET: 0x00755C67
// FUNCTION: fn_21871
DWORD N3Thread::SetThreadAffinityMask(const DWORD in_Mask)
{
	return ::SetThreadAffinityMask(m_hThread, in_Mask);
}
