// C2ClientMgr: the zone's outgoing connections, a singleton (client\C2ClientMgr.cpp, base build PDB). It makes the
// connections to the inter server and the character server (C2InterServerClient, C2CharacterServerClient), asks
// C2ClientWorkThread to connect them (a task of its scheduler, repeated every 10 s while it fails) and starts them
// when they have a socket; Process runs from the main loop.
#pragma once
#include <string>
#include "N3Inter.h"
#include "N3Object.h"
#include "N3MessageQueue.h"
#include "N3Scheduler.h"

class C2ClientMgr : public N3Inter, public N3Object
{
public:
	enum
	{
		MSG_CONNECT_FAIL = 0,
		MSG_CONNECT_SUCCESS = 1,
	};
private:
	static C2ClientMgr* m_cpSelf;
	bool m_bOK;  // +0xc
	N3MessageQueue m_MessageQueue;  // +0x10
	N3Scheduler<C2ClientMgr> m_Scheduler;  // +0x4c
public:
	void Process();
	void OnDisconnect(const unsigned int in_hClient);
	virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
private:
	void MessageProcess();
	void OnMSG_CONNECT_FAIL(const unsigned int in_hClient, const std::string in_Msg);
	void OnMSG_CONNECT_SUCCESS(const unsigned int in_hClient, const unsigned int in_hSocket);
	bool Create();
	void Destroy();
public:
	static bool CreateInstance();
	static void DestroyInstance();
private:
	C2ClientMgr();
	virtual ~C2ClientMgr();
public:

	friend C2ClientMgr* InstanceC2ClientMgr();
};

// the instance: the PDB lists no GetObj member, and its callers read m_cpSelf
inline C2ClientMgr* InstanceC2ClientMgr() { return C2ClientMgr::m_cpSelf; }
