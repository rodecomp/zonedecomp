// LTCG passes Start's result in ebx and Stop's `this` in esi, and folds Start's only caller's handler
// (&g_zsAcceptHandler) in.
#include <new>
#include "CZSAcceptThread.h"
#include "CProcessMgr.h"
#include "N3MessageMgr.h"
#include "NIPAddr.h"
#include "NOutputTextMgr.h"
#include "NCriticalErrorLog.h"

CZSAcceptThread* CZSAcceptThread::m_cpSelf = NULL;

// OFFSET: 0x0068CF73
// FUNCTION: fn_16379
CZSAcceptThread::CZSAcceptThread()
	: N3Thread("ZSAcceptThread"), m_cpAcceptHandler(NULL), m_listenSocket(INVALID_SOCKET), m_ReqExit(false)
{
	m_bOK = true;
}

// OFFSET: 0x0068CFE1
// FUNCTION: fn_16380
CZSAcceptThread::~CZSAcceptThread()
{
	if (m_listenSocket != INVALID_SOCKET)
	{
		closesocket(m_listenSocket);
		m_listenSocket = INVALID_SOCKET;
	}
}

// OFFSET: 0x0068D120
// FUNCTION: fn_16385
std::pair<bool, std::string> CZSAcceptThread::Start(const unsigned long in_IPaddr, const int in_Port,
	CZSAcceptHandler* in_cpAcceptHandler)
{
	m_cpAcceptHandler = in_cpAcceptHandler;

	m_listenSocket = WSASocketA(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
	if (m_listenSocket == INVALID_SOCKET)
		return std::make_pair(false, "WSASocket() Error");

	sockaddr_in hostAddr = {0};
	hostAddr.sin_family = AF_INET;
	hostAddr.sin_addr.s_addr = in_IPaddr;
	hostAddr.sin_port = htons(in_Port);
	if (::bind(m_listenSocket, reinterpret_cast<sockaddr*>(&hostAddr), sizeof(hostAddr)) == SOCKET_ERROR)
		return std::make_pair(false, "bind() Error");

	if (listen(m_listenSocket, 20) == SOCKET_ERROR)
		return std::make_pair(false, "listen() Error");

	NOutputTextMgr::GetObj()->InsertFmt("[listen] client %s:%d", NIPAddapter(NIPAddr(in_IPaddr)), in_Port);
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\czsacceptthread.cpp", 63, "[listen] client %s:%d",
		NIPAddapter(NIPAddr(in_IPaddr)), in_Port);

	if (this->Begin())
		return std::make_pair(true, "good");

	return std::make_pair(false, "unknown");
}

// OFFSET: 0x0068D29C
// FUNCTION: fn_16386
void CZSAcceptThread::Stop()
{
	this->End();
	if (m_listenSocket != INVALID_SOCKET)
	{
		closesocket(m_listenSocket);
		m_listenSocket = INVALID_SOCKET;
	}
}

// OFFSET: 0x0068D082
// FUNCTION: fn_16383
bool CZSAcceptThread::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CZSAcceptThread();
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

// OFFSET: 0x0068D0EC
// FUNCTION: fn_24745
void CZSAcceptThread::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0068D2B9
// FUNCTION: fn_16387
unsigned int CZSAcceptThread::ThreadFunction()
{
	while (!m_ReqExit)
	{
		sockaddr_in remoteAddr = {0};
		int sockLen = sizeof(remoteAddr);
		SOCKET s = WSAAccept(m_listenSocket, reinterpret_cast<sockaddr*>(&remoteAddr), &sockLen, NULL, 0);
		if (s == INVALID_SOCKET)
			continue;

		N3MessageMgr::GetObj()->Post(InstanceCProcessMgr()->GetMyID(), N3MSGID(N3Object::ProcessMgr, CProcessMgr::MSG_ACCEPT),
			s, remoteAddr.sin_addr.s_addr);
	}
	return 0;
}

// OFFSET: 0x0068D104
// FUNCTION: fn_16384
void CZSAcceptThread::PostThreadQuitMessage()
{
	m_ReqExit = true;
	if (m_listenSocket != INVALID_SOCKET)
	{
		closesocket(m_listenSocket);
		m_listenSocket = INVALID_SOCKET;
	}
}
