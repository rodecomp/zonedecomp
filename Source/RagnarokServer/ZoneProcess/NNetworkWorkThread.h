// NNetworkWorkThread: one of NNetworkMgr's threads, completing the zone's IOCP operations (NNetworkWorkThread.cpp,
// base build PDB). Decompiled: no lobby copy.
#pragma once
#include <string>
#include "N3Thread.h"
#include "N3Inter.h"
#include "N3Object.h"
#include "N3MessageQueue.h"

class NNetworkWorkThread : public N3Thread, public N3Inter, public N3Object
{
public:
	enum
	{
		MSG_THREAD_QUIT = 0,
	};

private:
	N3MessageQueue m_MessageQueue;

public:
	bool Start();
	void Stop();

private:
	bool MessageDispatch();
	virtual unsigned int ThreadFunction();
	virtual void PostThreadQuitMessage();

public:
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

public:
	NNetworkWorkThread(const std::string in_Name);
	virtual ~NNetworkWorkThread();
};
