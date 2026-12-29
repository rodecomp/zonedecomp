// The base build's linker folded (ICF) Stop and Receive into identical functions of other units: Stop is kept in
// own/NNetworkWorkThread.obj under this class's name, Receive elsewhere.
#include <new>
#include <winsock2.h>
#include <vector>
#include "C2ClientWorkThread.h"
#include "C2ClientMgr.h"
#include "N3MessageMgr.h"
#include "N3DataTransferMgr.h"

C2ClientWorkThread* C2ClientWorkThread::m_cpSelf = NULL;

// MSG_REQUEST_CONNECT's data (N3DataTransferMgr): the server's address and port (name ours: the PDB has no type)
struct lcConnectInfo
{
	unsigned long m_IPAddr;
	int m_Port;
};

// OFFSET: 0x007476DA
// FUNCTION: fn_21331
C2ClientWorkThread::C2ClientWorkThread()
	: N3Thread("ClientWorkThread")
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	m_bOK = true;
}

// OFFSET: 0x0074776E
// FUNCTION: fn_21332
C2ClientWorkThread::~C2ClientWorkThread()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00408EC8
// FUNCTION: fn_00413
bool C2ClientWorkThread::Start()
{
	return this->Begin();
}

// OFFSET: 0x00408ECD
// FUNCTION: fn_00414
void C2ClientWorkThread::Stop()
{
	this->End();
}

// OFFSET: 0x00747834
// FUNCTION: fn_21336
bool C2ClientWorkThread::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) C2ClientWorkThread();
	if (m_cpSelf == NULL)
		return false;

	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}

	return true;
}

// OFFSET: 0x0074789E
// FUNCTION: fn_21337
void C2ClientWorkThread::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x007478B6
// FUNCTION: fn_21338
void C2ClientWorkThread::OnMSG_REQUEST_CONNECT(unsigned int in_hClient, N3IPAddr in_ServerIPaddr, int in_ServerPortNum)
{
	SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
	if (s == INVALID_SOCKET)
	{
		N3MessageMgr::GetObj()->Post(InstanceC2ClientMgr()->GetMyID(),
			N3MSGID(N3Object::ClientMgr, C2ClientMgr::MSG_CONNECT_FAIL), in_hClient,
			N3DataTransferMgr::GetObj()->Put(std::string("create socket error")));
		return;
	}

	sockaddr_in sockaddr;
	memset(&sockaddr, 0, sizeof(sockaddr));
	sockaddr.sin_family = AF_INET;
	sockaddr.sin_addr.s_addr = in_ServerIPaddr.m_IPAddr;
	sockaddr.sin_port = htons(in_ServerPortNum);
	if (connect(s, reinterpret_cast<struct sockaddr*>(&sockaddr), sizeof(sockaddr)) == SOCKET_ERROR)
	{
		N3MessageMgr::GetObj()->Post(InstanceC2ClientMgr()->GetMyID(),
			N3MSGID(N3Object::ClientMgr, C2ClientMgr::MSG_CONNECT_FAIL), in_hClient,
			N3DataTransferMgr::GetObj()->Put(std::string("conect error")));
		return;
	}

	N3MessageMgr::GetObj()->Post(InstanceC2ClientMgr()->GetMyID(),
		N3MSGID(N3Object::ClientMgr, C2ClientMgr::MSG_CONNECT_SUCCESS), in_hClient, s);
}

// OFFSET: 0x007479AA
// FUNCTION: fn_21340
unsigned int C2ClientWorkThread::ThreadFunction()
{
	while (true)
	{
		DWORD ret = WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE);
		if (ret != WAIT_OBJECT_0)
			continue;

		std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> mRet = m_MessageQueue.Get();
		if (std::tr1::get<0>(mRet) != true)
			continue;

		std::tr1::tuple<bool, unsigned int, unsigned int, unsigned int> message = mRet;
		switch (std::tr1::get<1>(message))
		{
		case N3MSGID(N3Object::ClientWorkThread, MSG_THREAD_QUIT):
			return 0;
		case N3MSGID(N3Object::ClientWorkThread, MSG_REQUEST_CONNECT):
			{
				std::vector<unsigned char> data = N3DataTransferMgr::GetObj()->Get(std::tr1::get<3>(message));
				if (data.size() >= sizeof(lcConnectInfo))
				{
					const lcConnectInfo* info = reinterpret_cast<const lcConnectInfo*>(&data[0]);
					const unsigned long ip = info->m_IPAddr;
					const int port = info->m_Port;
					this->OnMSG_REQUEST_CONNECT(std::tr1::get<2>(message), N3IPAddr(ip), port);
				}
			}
			break;
		}
	}
	return 0;
}

// OFFSET: 0x00747998
// FUNCTION: fn_21339
void C2ClientWorkThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(N3MSGID(N3Object::ClientWorkThread, MSG_THREAD_QUIT), 0, 0);
}

// FOLDED: fn_00412
void C2ClientWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
