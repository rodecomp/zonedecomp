// LTCG passes Start's `this` in ebx and Stop's and Destroy's in esi; the constructor takes it on the stack.
#include <new>
#include <string>
#include <stdio.h>
#include <winsock2.h>
#include "NNetworkMgr.h"
#include "NNetworkWorkThread.h"
#include "N3MessageMgr.h"

NNetworkMgr* NNetworkMgr::m_cpSelf = NULL;

namespace
{
	// the IOCP completion keys handed to the streams (CAsyncStream::GenerateCompletionKey)
	class CompletionKeyGenerator
	{
	private:
		unsigned int m_Key;

	public:
		int operator()() { return ++m_Key; }

	public:
		CompletionKeyGenerator() : m_Key(0) {}
		virtual ~CompletionKeyGenerator() {}
	};

	CompletionKeyGenerator InstanceCompletionKeyGenerator;
}

// OFFSET: 0x0068D851
// FUNCTION: fn_16404
NNetworkMgr::NNetworkMgr()
	: m_hIOCP(NULL), m_ThreadPool()
{
	m_bOK = false;
	if (this->Create())
		m_bOK = true;
}

// OFFSET: 0x0068D895
// FUNCTION: fn_16405
NNetworkMgr::~NNetworkMgr()
{
	this->Destroy();
}

// OFFSET: 0x0068DAEF
// FUNCTION: fn_16411
unsigned int NNetworkMgr::GenerateCompletionKey()
{
	return InstanceCompletionKeyGenerator();
}

// OFFSET: 0x0068D909
// FUNCTION: fn_16407
bool NNetworkMgr::Create()
{
	WSADATA wsaData = {0};
	int ret = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (ret != 0)
		return false;

	m_hIOCP = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
	if (m_hIOCP == NULL)
		return false;

	for (int i = 0; i < 32; ++i)
	{
		char name[260] = {0};
		_snprintf_s(name, sizeof(name), _TRUNCATE, "NetworkWorkThread%02d", i);
		NNetworkWorkThread* thread = new(std::nothrow) NNetworkWorkThread(std::string(name));
		if (thread == NULL)
			return false;
		if (!thread->isOK())
		{
			delete thread;
			return false;
		}
		m_ThreadPool.push_back(thread);
	}

	return true;
}

// OFFSET: 0x0068DA82
// FUNCTION: fn_16409
void NNetworkMgr::Destroy()
{
	if (m_hIOCP != NULL)
	{
		CloseHandle(m_hIOCP);
		m_hIOCP = NULL;
	}

	for (std::vector<NNetworkWorkThread*>::iterator iter = m_ThreadPool.begin(); iter != m_ThreadPool.end(); ++iter)
		(*iter)->Stop();

	for (std::vector<NNetworkWorkThread*>::iterator iter = m_ThreadPool.begin(); iter != m_ThreadPool.end(); ++iter)
		delete *iter;

	WSACleanup();
}

// OFFSET: 0x0068DAFB
// FUNCTION: fn_16412
bool NNetworkMgr::Start()
{
	for (std::vector<NNetworkWorkThread*>::iterator iter = m_ThreadPool.begin(); iter != m_ThreadPool.end(); ++iter)
	{
		if (!(*iter)->Start())
			return false;
	}
	return true;
}

// OFFSET: 0x0068DB20
// FUNCTION: fn_16413
void NNetworkMgr::Stop()
{
	for (std::vector<NNetworkWorkThread*>::iterator iter = m_ThreadPool.begin(); iter != m_ThreadPool.end(); ++iter)
		N3MessageMgr::GetObj()->Post((*iter)->GetMyID(), N3MSGID(N3Object::NetworkWorkThread, NNetworkWorkThread::MSG_THREAD_QUIT), 0, 0);

	for (std::vector<NNetworkWorkThread*>::iterator iter = m_ThreadPool.begin(); iter != m_ThreadPool.end(); ++iter)
		PostQueuedCompletionStatus(m_hIOCP, 0, 0, NULL);
}

// OFFSET: 0x0068DA18
// FUNCTION: fn_16408
bool NNetworkMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) NNetworkMgr();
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

// OFFSET: 0x0068DAD7
// FUNCTION: fn_16410
void NNetworkMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}
