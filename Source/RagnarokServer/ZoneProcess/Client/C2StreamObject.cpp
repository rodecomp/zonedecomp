// The (int, int) sizes are the constant LTCG propagates from C2Client's constructor into CAsyncStream's.
#include "../MSGpar.h"
#include "C2StreamObject.h"
#include "NSystemAsb6.h"
#include "N3SyncObject.h"
#include "N3MessageMgr.h"
#include "N3Object.h"
#include "NCriticalErrorLog.h"

// OFFSET: 0x00747A48
// FUNCTION: fn_21341
C2StreamObject::C2StreamObject(const char* in_pName, const unsigned int in_hClient, int recvSize, int sendSize)
	: CAsyncStream(recvSize, sendSize), m_IOCPoperationCnt(0), m_hClient(in_hClient), m_pName(in_pName)
{
	InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x00747AA2
// FUNCTION: fn_21342
C2StreamObject::~C2StreamObject()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00747C16
// FUNCTION: fn_21348
bool C2StreamObject::Open(SOCKET socket)
{
	N3SyncObject sync(m_CS);
	InterlockedExchange(&m_IOCPoperationCnt, 0);
	bool bRet = false;
	if (this->CAsyncStream::Open(socket))
	{
		InterlockedIncrement(&m_IOCPoperationCnt);
		bRet = true;
	}
	return bRet;
}

// OFFSET: 0x00747BC4
// FUNCTION: fn_21345
void C2StreamObject::Init(CPacketHandler* handler)
{
	this->CAsyncStream::Init(handler);
	InterlockedExchange(&m_IOCPoperationCnt, 0);
}

// OFFSET: 0x00747C6B
// FUNCTION: fn_21349
BOOL C2StreamObject::SendDataInQueue(int size)
{
	if (this->CAsyncStream::SendDataInQueue(size))
	{
		InterlockedIncrement(&m_IOCPoperationCnt);
		return TRUE;
	}
	return FALSE;
}

// OFFSET: 0x00747BF1
// FUNCTION: fn_21347
BOOL C2StreamObject::OnRecvCompletion(long len)
{
	if (this->CAsyncStream::OnRecvCompletion(len))
	{
		InterlockedIncrement(&m_IOCPoperationCnt);
		return TRUE;
	}
	return FALSE;
}

// OFFSET: 0x00747BE1
// FUNCTION: fn_21346
void C2StreamObject::OnComplete(BOOL result, DWORD transferSize, CAsyncOperation* op)
{
	InterlockedDecrement(&m_IOCPoperationCnt);
	this->CAsyncStream::OnComplete(result, transferSize, op);
}

// OFFSET: 0x00747B20
// FUNCTION: fn_21344
BOOL C2StreamObject::Close(const char* in_File, const int in_Line, const bool in_bGraceful)
{
	N3SyncObject sync(m_CS);
	if (INVALID_SOCKET == m_socket)
	{
		return FALSE;
	}

	LINGER linger;
	linger.l_onoff = 1;
	linger.l_linger = 0;
	setsockopt(m_socket, SOL_SOCKET, SO_LINGER, (char*)&linger, sizeof(linger));
	int ret = closesocket(m_socket);
	m_socket = INVALID_SOCKET;

	N3MessageMgr::GetObj()->Post(m_hClient, N3MSGID(N3Object::SteamObject, MSG_DISCONNECT), MSGpar::PutStr(in_File), in_Line);
	return SOCKET_ERROR != ret;
}
