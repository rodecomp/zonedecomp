// NAsyncDBThread: a DB thread running the request queue's works on its own ODBC connection
// (AsyncDBWork/NAsyncDBThread.cpp, base build PDB). An NInter: its messages (connect, quit) come through its
// NTPMessageQueue, a waitable timer waking the thread when the first is due; it reports to its mother NAsyncDBMgr.
#pragma once
#include "NObject.h"
#include "../NThread.h"
#include "NInter.h"
#include "NTPMessageQueue.h"
#include "NODBCCtrl.h"
#include <string>

class NAsyncDBRequestCircularQueue;
class NAsyncDBResponseCircularQueue;

class NAsyncDBThread : public NObject, public NThread, public NInter
{
public:
	enum enumState
	{
		STATE_DISCONNECT = 0,  // names guessed: the PDB has the values only
		STATE_CONNECT = 1,
	};
private:
	bool m_bOK;
	NTPMessageQueue m_MessageQueue;
	HANDLE m_hMessageEvent;
	const std::string m_ODBCConnectionStr;
	NODBCCtrl m_ODBCCtrl;
	const unsigned int m_hMotherInter;
	NAsyncDBRequestCircularQueue* m_vcpRequestCircularQueue;
	NAsyncDBResponseCircularQueue* m_vcpReponseCircularQueue;
	enumState m_State;
	bool Create();
	void Destory();
public:
	const bool isOK() const;
	bool Start();
	void Stop();
	virtual void PostInterMessage(const unsigned int in_FromInter, const unsigned long in_ExecTimeMS,
		const int in_Message, const int in_wParam, const int in_lParam);
private:
	virtual bool PeekInterMessage(const unsigned long in_ExecTimeMS, unsigned int& out_FromInter, int& out_Message,
		int& out_wParam, int& out_lParam, const bool in_bRemove);
	virtual unsigned int ThreadFunction();
	const bool ThreadFunction_Message();
	virtual void PostThreadQuitMessage();
public:
	NAsyncDBThread(const unsigned int in_hMotherInter, const std::string in_ODBCConnectionStr,
		NAsyncDBRequestCircularQueue* const in_cpRequestCircularQueue,
		NAsyncDBResponseCircularQueue* const in_cpResponseCircularQueue);
	virtual ~NAsyncDBThread();
};
