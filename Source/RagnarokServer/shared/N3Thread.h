// N3Thread: the shared library's twin of the zone's NThread (shared/N3Thread.cpp, base build PDB; no lobby copy), with
// SetThreadAffinityMask, which CProcessMgr calls.
#pragma once
#include "stdafx.h"
#include <string>

class N3Thread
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
	unsigned long GetThreadID() const { return m_ThreadID; }
	DWORD SetThreadAffinityMask(const DWORD in_Mask);
	N3Thread(const std::string in_Name);
	virtual ~N3Thread();  // first in the vftable, unlike NThread's
private:
	static unsigned int __stdcall ThreadFunctionCaller(void* in_pParam);
	virtual unsigned int ThreadFunction() = 0;
public:
	virtual void PostThreadQuitMessage() = 0;
};
