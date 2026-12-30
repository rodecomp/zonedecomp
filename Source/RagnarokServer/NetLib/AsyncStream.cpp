// Gravity's NetLib/AsyncStream.cpp (lobby server) as the zone's NetLib has it (base build): the lobby's proactor
// (StartCompletionProactor, CompletionProactor) is NNetworkMgr's and NNetworkWorkThread's in the zone, so Open
// associates the socket with NNetworkMgr's IOCP and takes its completion key from NNetworkMgr; Open sets no
// TCP_NODELAY, Close tells the handler only when not graceful, OnComplete gives the handler the error first. The
// lobby's sAssert in Init is gone. LTCG passes Send's `this` in esi and its length in edi, and propagates its
// callers' constant sizes into the (int, int) constructor and SetRecvQueueSize.
#include	"../shared/AegisChanges.h"
#include	"StdAfx.h"
#include	"AsyncStream.h"
#include	"PacketHandler.h"
#include	"NNetworkMgr.h"


// OFFSET: 0x0074C975
// FUNCTION: fn_21521
CAsyncStream :: CAsyncStream()
{
	::InitializeCriticalSection(&m_csLock);
	m_socket                        = INVALID_SOCKET;
	m_packetHandler					= NULL;
	m_lastError						= CAsyncStream::ERR_NONE;
	m_recvQueue.Init(ASYNCSTREAM_RECV_DEFAULTSIZE);
	m_sendQueue.Init(ASYNCSTREAM_SEND_DEFAULTSIZE);

	ZeroMemory(&m_recvOperation, sizeof(CAsyncOperation));
	m_recvOperation.m_dataBuf.len	= OPERATION_SIZE;
	m_recvOperation.m_dataBuf.buf	= m_recvOperation.m_buffer;
	m_recvOperation.m_type			= CAsyncOperation::RECV;
	m_recvOperation.m_stream		= this;
	ZeroMemory(&m_sendOperation, sizeof(CAsyncOperation));
    m_sendOperation.m_dataBuf.buf	= m_sendOperation.m_buffer;
	m_sendOperation.m_type			= CAsyncOperation::SEND;
	m_sendOperation.m_stream		= this;
}



// OFFSET: 0x0074C8A5
// FUNCTION: fn_21520
CAsyncStream :: CAsyncStream(int recvSize, int sendSize)
{
	::InitializeCriticalSection(&m_csLock);
	m_socket                        = INVALID_SOCKET;
	m_packetHandler					= NULL;
	m_lastError						= CAsyncStream::ERR_NONE;
	m_recvQueue.Init(recvSize);
	m_sendQueue.Init(sendSize);
	ZeroMemory(&m_recvOperation, sizeof(CAsyncOperation));
	m_recvOperation.m_dataBuf.len	= OPERATION_SIZE;
	m_recvOperation.m_dataBuf.buf	= m_recvOperation.m_buffer;
	m_recvOperation.m_type			= CAsyncOperation::RECV;
	m_recvOperation.m_stream		= this;
	ZeroMemory(&m_sendOperation, sizeof(CAsyncOperation));
    m_sendOperation.m_dataBuf.buf	= m_sendOperation.m_buffer;
	m_sendOperation.m_type			= CAsyncOperation::SEND;
	m_sendOperation.m_stream		= this;
}




// OFFSET: 0x0074CA47
// FUNCTION: fn_21522
CAsyncStream :: ~CAsyncStream()
{
	::DeleteCriticalSection(&m_csLock);
}





// OFFSET: 0x0074CB36
// FUNCTION: fn_21525
void	CAsyncStream :: Init(CPacketHandler * handler)
{
	m_socket        = INVALID_SOCKET;
	m_lastError		= CAsyncStream::ERR_NONE;
	this->m_recvQueue.Reset();
	this->m_sendQueue.Reset();
	m_packetHandler = handler;
	m_packetHandler->SetQueue(&m_recvQueue);
}






// OFFSET: 0x0074CE17
// FUNCTION: fn_21533
void	CAsyncStream :: SetRecvQueueSize(int size)
{
	m_recvQueue.Init(size);
}


// OFFSET: 0x0074CB2B
// FUNCTION: fn_21524
DWORD	CAsyncStream :: GenerateCompletionKey()
{
	return InstanceNNetworkMgr()->GenerateCompletionKey();
}


// OFFSET: 0x0074CC6B
// FUNCTION: fn_21529
bool	CAsyncStream :: Open(SOCKET socket)
{
	m_completionKey = GenerateCompletionKey();
	m_socket = socket;

	if (NULL == CreateIoCompletionPort((HANDLE)socket, InstanceNNetworkMgr()->GetIOCPHandle(), m_completionKey, 0))
		return false;
	m_lastError = CAsyncStream::ERR_NONE;
    DWORD   read, flag = 0;
	CAsyncOperation *   op = &m_recvOperation;
	if (SOCKET_ERROR == WSARecv(m_socket,&(op->m_dataBuf),1,&read,&flag,op,0)) {
		DWORD err = WSAGetLastError();
		if (ERROR_IO_PENDING != err) {
			m_lastError = err;
			return false;
		}
	}

	return true;
}


// 0x74cce7
// OFFSET: 0x0074CCE7
// FUNCTION: fn_21530
bool	CAsyncStream :: Send2(const unsigned char* in_pData, const int in_Len)
{
	if (in_Len <= 0)
		return false;

	int size = m_sendQueue.InsertData(in_Len, (const char*)in_pData);
	if (size < 0)
	{
		m_lastError = CAsyncStream::ERR_SENDQUEUEOVERFLOW;
		Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 0xd4, false);
		return false;
	}
	if (size <= in_Len)
	{
		if (FALSE == SendDataInQueue(in_Len))
			Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 0xda, false);
	}
	return true;
}

// OFFSET: 0x0074CD53
// FUNCTION: fn_21531
void	CAsyncStream :: Send(int len, const char *buf)
{
	if (len <= 0)
		return;

	int     size = m_sendQueue.InsertData(len, buf);
	if (size < 0)
    {
		m_lastError = CAsyncStream::ERR_SENDQUEUEOVERFLOW;
        Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 0xe7, false);
        return;
	}

	if (size > len)
    {
		return;
    }
    else
    {
	    if (FALSE == SendDataInQueue(len))
            Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 0xf0, false);
    }
}



// OFFSET: 0x0074CAAD
// FUNCTION: fn_21523
BOOL	CAsyncStream :: Close(const char* in_File, const int in_Line, const bool in_bGraceful)
{
	BOOL    ret = TRUE;
	if (INVALID_SOCKET == m_socket)
		return FALSE;

	::EnterCriticalSection(&m_csLock);

    LINGER  linger;
    linger.l_onoff	= 1;
    linger.l_linger	= 0;
    setsockopt(m_socket, SOL_SOCKET, SO_LINGER, (char *)&linger, sizeof(linger));
	if (SOCKET_ERROR == closesocket(m_socket))
		ret = FALSE;
	m_socket = INVALID_SOCKET;

	if (in_bGraceful == false)
		m_packetHandler->OnCloseByReason(m_lastError);

	::LeaveCriticalSection(&m_csLock);

	return	ret;

}







// OFFSET: 0x0074CDAC
// FUNCTION: fn_21532
BOOL    CAsyncStream :: SendDataInQueue(int size)
{
	CAsyncOperation *   op = &m_sendOperation;

    size = min(size, OPERATION_SIZE);
	m_sendQueue.PeekData(size, op->m_buffer);
	op->m_dataBuf.len  = size;

    DWORD sent, flag = 0;
	if (SOCKET_ERROR == WSASend(m_socket, &(op->m_dataBuf),1, &sent, flag, op, 0))
    {
        if (ERROR_IO_PENDING != WSAGetLastError())
        {
			m_lastError = WSAGetLastError();
            return FALSE;
        }
	}

	return TRUE;
}



// OFFSET: 0x0074CC44
// FUNCTION: fn_21528
BOOL    CAsyncStream :: OnSendCompletion(long len)
{
	long slen = m_sendQueue.RemoveData(len);
	if (slen > 0)
		return SendDataInQueue(slen);
    else
	    return TRUE;
}





// OFFSET: 0x0074CBD2
// FUNCTION: fn_21527
BOOL    CAsyncStream :: OnRecvCompletion(long len)
{
	CAsyncOperation *   op = &m_recvOperation;

    if (-1 == m_recvQueue.InsertData(len, op->m_buffer)) {
		m_lastError = CAsyncStream::ERR_RECVQUEUEOVERFLOW;
        return FALSE;
	}

    DWORD   read, flag = 0;
	if (SOCKET_ERROR == WSARecv(m_socket,&(op->m_dataBuf),1,&read,&flag,op,0)) {
        if (ERROR_IO_PENDING != WSAGetLastError()) {
			m_lastError = WSAGetLastError();
			return FALSE;
		}
	}
	return TRUE;
}


// OFFSET: 0x0074CB6F
// FUNCTION: fn_21526
void    CAsyncStream :: OnComplete(BOOL result, DWORD transferSize, CAsyncOperation * op)
{
	if (INVALID_SOCKET == m_socket)
		return;
    if (result && transferSize > 0)
    {
        if (CAsyncOperation::SEND == op->m_type)
        {
			result = OnSendCompletion(transferSize);
		}
        else
        {
			result = OnRecvCompletion(transferSize);
		}
    }
    else
    {
		result = FALSE;
	}

    if (FALSE == result)
    {
		m_packetHandler->SetLastError(m_lastError);
        Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\netlib\\asyncstream.cpp", 0x17a, false);
	}
}
