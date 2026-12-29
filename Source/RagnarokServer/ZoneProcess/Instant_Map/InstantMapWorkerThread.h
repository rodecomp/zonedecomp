// CInstantMapWorkerThread: runs the instant maps' jobs (CIMWTWork) off the main thread, a singleton
// (InstantMapWorkerThread.cpp, base build PDB). Decompiled: no lobby copy.
#pragma once
#include "N3Object.h"
#include "N3Thread.h"
#include "N3Inter.h"
#include "N3MessageQueue.h"

class CInstantMapWorkerThread : public N3Object, public N3Thread, public N3Inter
{
public:
	enum
	{
		MSG_REQ_THREAD_QUIT2 = 0,
		MSG_REQUEST_WORK2 = 1,
		MSG_RESPONSE_WORK2 = 2,
	};

private:
	static CInstantMapWorkerThread* m_cpSelf;
	N3MessageQueue m_MessageQueue;
	bool m_bOK;

private:
	virtual unsigned int ThreadFunction();
	virtual void PostThreadQuitMessage();

public:
	bool Start();
	void Stop();
	const bool isOK() const { return m_bOK; }
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

public:
	static bool CreateInstance();
	static void DestoryInstance();

private:
	CInstantMapWorkerThread();
	virtual ~CInstantMapWorkerThread();

	friend CInstantMapWorkerThread* InstanceCInstantMapWorkerThread();
};

inline CInstantMapWorkerThread* InstanceCInstantMapWorkerThread() { return CInstantMapWorkerThread::m_cpSelf; }
