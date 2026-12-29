// C2ClientWorkThread: connects C2ClientMgr's clients to their servers off the main thread, a singleton
// (client\C2ClientWorkThread.cpp, base build PDB). Decompiled: no lobby copy.
#pragma once
#include "N3Thread.h"
#include "N3Inter.h"
#include "N3Object.h"
#include "N3MessageQueue.h"
#include "N3IPAddr.h"

class C2ClientWorkThread : public N3Thread, public N3Inter, public N3Object
{
public:
	enum
	{
		MSG_THREAD_QUIT = 0,
		MSG_REQUEST_CONNECT = 1,
	};

private:
	static C2ClientWorkThread* m_cpSelf;
	bool m_bOK;
	N3MessageQueue m_MessageQueue;

public:
	bool isOK() const { return m_bOK; }
	bool Start();
	void Stop();

private:
	void OnMSG_REQUEST_CONNECT(unsigned int in_hClient, N3IPAddr in_ServerIPaddr, int in_ServerPortNum);
	virtual unsigned int ThreadFunction();
	virtual void PostThreadQuitMessage();

public:
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

public:
	static bool CreateInstance();
	static void DestroyInstance();

private:
	C2ClientWorkThread();
	virtual ~C2ClientWorkThread();

	friend C2ClientWorkThread* InstanceC2ClientWorkThread();
};

inline C2ClientWorkThread* InstanceC2ClientWorkThread() { return C2ClientWorkThread::m_cpSelf; }
