// NThread: a named thread run by a derived class's ThreadFunction (NThread.cpp, base build PDB). Begin starts it
// suspended and resumes it, End has it quit (PostThreadQuitMessage) and waits for it. The PDB also names Suspend,
// SetThreadAffinityMask and GetName, which the base build has nowhere: left out until a caller shows them.
#pragma once
#include "stdafx.h"
#include <string>

class NThread
{
public:
	enum enumState
	{
		STATE_NONE = 0,  // names guessed: the PDB's enum is anonymous
		STATE_RUN = 1,
		STATE_SUSPEND = 2,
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
private:
	static unsigned int __stdcall ThreadFunctionCaller(void* in_pParam);
	virtual unsigned int ThreadFunction() = 0;
public:
	virtual void PostThreadQuitMessage() = 0;
	NThread(const std::string in_Name);
	virtual ~NThread();
};
