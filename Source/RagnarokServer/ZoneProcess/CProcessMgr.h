// CProcessMgr: the zone's main thread object, a singleton (CProcessMgr.cpp, base build PDB). Its thread runs the zone's
// startup steps (Startup), then the main loop (each manager's Process, about 50 times a second) until
// PostThreadQuitMessage, then the cleanup steps (Cleanup). Its message queue takes the accepted sockets
// (CZSAcceptThread posts MSG_ACCEPT) and the quit message. Offsets from the base build (size 0x7c).
#pragma once
#include <string>
#include "N3Thread.h"
#include "N3Inter.h"
#include "N3Object.h"
#include "N3MessageQueue.h"
#include "AegisBuilds.h"
#include "N3Scheduler.h"

class CProcessMgr : public N3Thread, public N3Inter, public N3Object
{
public:
	enum
	{
		MSG_THREAD_QUIT = 0,
		MSG_ACCEPT = 1,
	};
private:
	static CProcessMgr* m_cpSelf;
	bool m_bOK;                    // 0x3c
	bool m_bReqExit;               // 0x3d: set by PostThreadQuitMessage, ends the main loop
	bool m_isStarted;              // 0x3e: the startup is over (0x5ffce5); no reader is known
	N3MessageQueue m_MessageQueue; // 0x40
	N3Scheduler<CProcessMgr> m_Scheduler;  // +0x7c, run once per main loop

public:
	void InsertSchedule(N3Scheduler<CProcessMgr>::TASKPTR in_Task);
	void DeleteSchedule(const unsigned long in_Identity);
public:
	bool isOK() const { return m_bOK; }
	bool Start();
	void Stop();
private:
	std::tr1::tuple<bool, std::string, std::string> Startup();
	void Cleanup();
	bool MessageProcess();
public:
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
private:
	virtual unsigned int ThreadFunction();
	virtual void PostThreadQuitMessage();
public:
	static bool CreateInstance();
	static void DestroyInstance();
private:
	CProcessMgr();
	virtual ~CProcessMgr();

	friend CProcessMgr* InstanceCProcessMgr();
};

// the instance: the PDB lists no GetObj member, and its callers read m_cpSelf
inline CProcessMgr* InstanceCProcessMgr() { return CProcessMgr::m_cpSelf; }
