// CZSAcceptThread: the zone's listening socket, accepting clients for CProcessMgr, a singleton (CZSAcceptThread.cpp,
// base build PDB). Decompiled: no lobby copy.
#pragma once
#include <string>
#include <utility>
#include "N3Thread.h"
#include "N3Object.h"

class CZSAcceptHandler;

class CZSAcceptThread : public N3Thread, public N3Object
{
private:
	static CZSAcceptThread* m_cpSelf;
	bool m_bOK;
	CZSAcceptHandler* m_cpAcceptHandler;
	SOCKET m_listenSocket;
	bool m_ReqExit;

public:
	bool isOK() const { return m_bOK; }
	std::pair<bool, std::string> Start(const unsigned long in_IPaddr, const int in_Port,
		CZSAcceptHandler* in_cpAcceptHandler);
	void Stop();

private:
	virtual unsigned int ThreadFunction();
	virtual void PostThreadQuitMessage();

public:
	static bool CreateInstance();
	static void DestroyInstance();

private:
	CZSAcceptThread();
	virtual ~CZSAcceptThread();

	friend CZSAcceptThread* InstanceCZSAcceptThread();
};

inline CZSAcceptThread* InstanceCZSAcceptThread() { return CZSAcceptThread::m_cpSelf; }
