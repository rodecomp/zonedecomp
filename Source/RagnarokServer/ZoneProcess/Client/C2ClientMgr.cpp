// C2ClientMgr (client\C2ClientMgr.cpp, base build PDB; log line numbers from the base build). A client that isn't
// connected (or lost its connection) gets a task that asks C2ClientWorkThread to connect it in 10 s; the task is local
// to the unit (the anonymous namespace's hash is the build's). Receive is the base build's folded one (ICF).
#include "stdafx.h"
#include "C2ClientMgr.h"
#include "C2ClientWorkThread.h"
#include "C2InterServerClient.h"
#include "C2CharacterServerClient.h"
#include "CZsvrSchedulerIdentity.h"
#include "GVar.h"
#include "ServerInfo.h"
#include "NCriticalErrorLog.h"
#include "NOutputTextMgr.h"
#include "N3MessageMgr.h"
#include "N3DataTransferMgr.h"
#include "N3IPAddr.h"
#include <mmsystem.h>
#include <new>
#include <vector>

C2ClientMgr* C2ClientMgr::m_cpSelf = NULL;

namespace
{
	// asks C2ClientWorkThread to connect a client to its server: the server's address and port go in a data block
	class lcC2ClientConnect : public N3SchedulerTask<C2ClientMgr>
	{
		C2Client* m_cpClient;
public:
		// OFFSET: 0x00746B4A
		// FUNCTION: fn_21315
		virtual bool operator()(C2ClientMgr* in_cpOwner)
		{
			std::vector<unsigned char> buffer;
			unsigned long ip = m_cpClient->GetServerIPAddr().m_IPAddr;
			int port = m_cpClient->GetServerPortNum();
			buffer.insert(buffer.end(), reinterpret_cast<unsigned char*>(&ip),
				reinterpret_cast<unsigned char*>(&ip) + sizeof(ip));
			buffer.insert(buffer.end(), reinterpret_cast<unsigned char*>(&port),
				reinterpret_cast<unsigned char*>(&port) + sizeof(port));
			N3MessageMgr::GetObj()->Post(InstanceC2ClientWorkThread()->GetMyID(),
				N3MSGID(N3Object::ClientWorkThread, C2ClientWorkThread::MSG_REQUEST_CONNECT), m_cpClient->GetMyID(),
				N3DataTransferMgr::GetObj()->Put(buffer));
			return true;
		}
		// OFFSET: 0x00746A06
		// FUNCTION: fn_21311
		lcC2ClientConnect(C2Client* in_cpClient, const int in_DelayTime)
			: N3SchedulerTask<C2ClientMgr>(InstanceCZsvrSchedulerIdentity()->Get(), timeGetTime() + in_DelayTime),
			  m_cpClient(in_cpClient)
		{
		}
		virtual ~lcC2ClientConnect() {}
	};
}

// OFFSET: 0x0074698C
// FUNCTION: fn_21310
C2ClientMgr::C2ClientMgr()
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(GetMyID(), this);
	if (Create())
		m_bOK = true;
}

// OFFSET: 0x00746ABB
// FUNCTION: fn_21314
C2ClientMgr::~C2ClientMgr()
{
	Destroy();
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x00408EBC
// FUNCTION: fn_00412
void C2ClientMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00746CDF
// FUNCTION: fn_21321
bool C2ClientMgr::Create()
{
	if (!C2ClientWorkThread::CreateInstance())
		return false;
	if (!InstanceC2ClientWorkThread()->Start())
		return false;

	unsigned long ip = g_serverInfo.GetServerPrivateIPAddr(g_serverInfo.GetDestinationSID(TARGET_TWO_SID));
	if (ip == 0)
		ip = g_serverInfo.GetServerIPAddr(g_serverInfo.GetDestinationSID(TARGET_TWO_SID));
	int port = g_serverInfo.GetServerPrivatePort(g_serverInfo.GetDestinationSID(TARGET_TWO_SID));
	if (port == 0)
		port = g_serverInfo.GetServerPort(g_serverInfo.GetDestinationSID(TARGET_TWO_SID));
	if (!C2InterServerClient::CreateInstance(N3IPAddr(ip), port))
		return false;
	m_Scheduler.Insert(N3Scheduler<C2ClientMgr>::TASKPTR(
		new (std::nothrow) lcC2ClientConnect(C2InterServerClient::GetObj(), 10000)));

	ip = g_serverInfo.GetServerPrivateIPAddr(g_serverInfo.GetDestinationSID(TARGET_ONE_SID));
	if (ip == 0)
		ip = g_serverInfo.GetServerIPAddr(g_serverInfo.GetDestinationSID(TARGET_ONE_SID));
	short charPort = (short)g_serverInfo.GetServerPrivatePort(g_serverInfo.GetDestinationSID(TARGET_ONE_SID));
	if (0 == charPort)
		charPort = (short)g_serverInfo.GetServerPort(g_serverInfo.GetDestinationSID(TARGET_ONE_SID));
	CGVar::GetObj()->m_HSID = g_serverInfo.GetDestinationSID(TARGET_ONE_SID);
	if (!C2CharacterServerClient::CreateInstance(N3IPAddr(ip), charPort))
		return false;
	m_Scheduler.Insert(N3Scheduler<C2ClientMgr>::TASKPTR(
		new (std::nothrow) lcC2ClientConnect(C2CharacterServerClient::GetObj(), 10000)));
	return true;
}

// OFFSET: 0x00746F9E
// FUNCTION: fn_21323
void C2ClientMgr::Destroy()
{
	C2InterServerClient::DestroyInstance();
	C2CharacterServerClient::DestroyInstance();
	InstanceC2ClientWorkThread()->Stop();
	C2ClientWorkThread::DestroyInstance();
}

// OFFSET: 0x00746F33
// FUNCTION: fn_21322
bool C2ClientMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) C2ClientMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00746FB8
// FUNCTION: fn_21324
void C2ClientMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// a connection was lost: it is connected again in 10 s
// OFFSET: 0x0074707E
// FUNCTION: fn_21327
void C2ClientMgr::OnDisconnect(const unsigned int in_hClient)
{
	if (in_hClient == C2InterServerClient::GetObj()->GetMyID())
	{
		N3IPAddr ip(C2InterServerClient::GetObj()->GetServerIPAddr());
		int port = C2InterServerClient::GetObj()->GetServerPortNum();
		NOutputTextMgr::GetObj()->InsertFmt("[ISVR] disconnected. [%s, %d]", N3IPAddapter(ip), port);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 150, "[ISVR] disconnected. [%s, %d]",
			N3IPAddapter(ip), port);
		N3Scheduler<C2ClientMgr>::TASKPTR task(new (std::nothrow) lcC2ClientConnect(C2InterServerClient::GetObj(), 10000));
		m_Scheduler.Insert(task);
	}
	else if (in_hClient == C2CharacterServerClient::GetObj()->GetMyID())
	{
		N3IPAddr ip = C2CharacterServerClient::GetObj()->GetServerIPAddr();
		int port = C2CharacterServerClient::GetObj()->GetServerPortNum();
		NOutputTextMgr::GetObj()->InsertFmt("[HSVR] disconnected. [%s, %d]", N3IPAddapter(ip), port);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 163, "[HSVR] disconnected. [%s, %d]",
			N3IPAddapter(ip), port);
		N3Scheduler<C2ClientMgr>::TASKPTR task(new (std::nothrow) lcC2ClientConnect(C2CharacterServerClient::GetObj(), 10000));
		m_Scheduler.Insert(task);
	}
}

// OFFSET: 0x00747298
// FUNCTION: fn_21328
void C2ClientMgr::OnMSG_CONNECT_FAIL(const unsigned int in_hClient, const std::string in_Msg)
{
	if (in_hClient == C2InterServerClient::GetObj()->GetMyID())
	{
		N3IPAddr ip = C2InterServerClient::GetObj()->GetServerIPAddr();
		int port = C2InterServerClient::GetObj()->GetServerPortNum();
		NOutputTextMgr::GetObj()->InsertFmt("[ISVR] connect fail : %s", in_Msg.c_str());
		NOutputTextMgr::GetObj()->InsertFmt("[ISVR] %s:%d", N3IPAddapter(ip), port);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 210, "[ISVR] connect fail : %s",
			in_Msg.c_str());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 211, "[ISVR] %s:%d", N3IPAddapter(ip), port);
		m_Scheduler.Insert(N3Scheduler<C2ClientMgr>::TASKPTR(new (std::nothrow) lcC2ClientConnect(C2InterServerClient::GetObj(), 10000)));
	}
	else if (in_hClient == C2CharacterServerClient::GetObj()->GetMyID())
	{
		N3IPAddr ip = C2CharacterServerClient::GetObj()->GetServerIPAddr();
		int port = C2CharacterServerClient::GetObj()->GetServerPortNum();
		NOutputTextMgr::GetObj()->InsertFmt("[HSVR] connect fail : %s", in_Msg.c_str());
		NOutputTextMgr::GetObj()->InsertFmt("[HSVR] %s:%d", N3IPAddapter(ip), port);
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 225, "[HSVR] connect fail : %s",
			in_Msg.c_str());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\c2clientmgr.cpp", 226, "[HSVR] %s:%d", N3IPAddapter(ip), port);
		m_Scheduler.Insert(N3Scheduler<C2ClientMgr>::TASKPTR(new (std::nothrow) lcC2ClientConnect(C2CharacterServerClient::GetObj(), 10000)));
	}
}

// OFFSET: 0x00747589
// FUNCTION: fn_21329
void C2ClientMgr::OnMSG_CONNECT_SUCCESS(const unsigned int in_hClient, const unsigned int in_hSocket)
{
	if (in_hClient == C2InterServerClient::GetObj()->GetMyID())
	{
		if (C2InterServerClient::GetObj()->Init(in_hSocket))
		{
			NOutputTextMgr::GetObj()->InsertFmt("[ISVR] connect success");
			return;
		}
		else
		{
			N3Scheduler<C2ClientMgr>::TASKPTR task(
				new (std::nothrow) lcC2ClientConnect(C2InterServerClient::GetObj(), 10000));
			m_Scheduler.Insert(task);
		}
	}
	else if (in_hClient == C2CharacterServerClient::GetObj()->GetMyID())
	{
		if (C2CharacterServerClient::GetObj()->Init(in_hSocket))
		{
			NOutputTextMgr::GetObj()->InsertFmt("[HSVR] connect success");
			return;
		}
		else
		{
			N3Scheduler<C2ClientMgr>::TASKPTR task(
				new (std::nothrow) lcC2ClientConnect(C2CharacterServerClient::GetObj(), 10000));
			m_Scheduler.Insert(task);
		}
	}
}

// OFFSET: 0x00747003
// FUNCTION: fn_21326
void C2ClientMgr::MessageProcess()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
		return;
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) != true)
		return;

	std::tr1::tuple<bool, unsigned int, unsigned int, unsigned int> mRet = message;
	switch (std::tr1::get<1>(mRet))
	{
	case N3MSGID(N3Object::ClientMgr, MSG_CONNECT_FAIL):
		this->OnMSG_CONNECT_FAIL(std::tr1::get<2>(mRet), N3DataTransferMgr::GetObj()->GetStr(std::tr1::get<3>(mRet)));
		break;
	case N3MSGID(N3Object::ClientMgr, MSG_CONNECT_SUCCESS):
		this->OnMSG_CONNECT_SUCCESS(std::tr1::get<2>(mRet), std::tr1::get<3>(mRet));
		break;
	}
}

// OFFSET: 0x007476B2
// FUNCTION: fn_21330
void C2ClientMgr::Process()
{
	MessageProcess();
	m_Scheduler.Process(this);
	C2InterServerClient::GetObj()->Process();
	C2CharacterServerClient::GetObj()->Process();
}
