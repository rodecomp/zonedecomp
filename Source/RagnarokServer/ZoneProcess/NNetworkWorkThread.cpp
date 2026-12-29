// LTCG passes MessageDispatch's `this` in esi. ThreadFunction's locals are declared before its loop and zeroed in it:
// declared in the loop, LTCG reads the IOCP handle before zeroing them, unlike the base build. Stop is identical to C2ClientWorkThread's: the base build's linker
// folded (ICF) them, keeping this unit's copy under C2ClientWorkThread's name.
#include "NNetworkWorkThread.h"
#include "N3MessageMgr.h"
#include "NNetworkMgr.h"
#include "../NetLib/AsyncStream.h"

// OFFSET: 0x0068DB6D
// FUNCTION: fn_16414
NNetworkWorkThread::NNetworkWorkThread(const std::string in_Name)
	: N3Thread(in_Name)
{
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
}

// OFFSET: 0x0068DC0D
// FUNCTION: fn_16415
NNetworkWorkThread::~NNetworkWorkThread()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0068DCD3
// FUNCTION: fn_16419
bool NNetworkWorkThread::MessageDispatch()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) == WAIT_OBJECT_0)
	{
		std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> mRet = m_MessageQueue.Get();
		if (std::tr1::get<0>(mRet) == true && std::tr1::get<1>(mRet) == N3MSGID(N3Object::NetworkWorkThread, MSG_THREAD_QUIT))
			return false;
	}
	return true;
}

// OFFSET: 0x0068DD25
// FUNCTION: fn_16422
unsigned int NNetworkWorkThread::ThreadFunction()
{
	DWORD transferSize;
	unsigned long compKey;
	CAsyncOperation* op;
	while (this->MessageDispatch())
	{
		transferSize = 0;
		compKey = 0;
		op = NULL;
		BOOL result = GetQueuedCompletionStatus(InstanceNNetworkMgr()->GetIOCPHandle(), &transferSize, &compKey,
			(LPOVERLAPPED*)&op, INFINITE);
		if (op == NULL || op->m_stream == NULL)
			continue;
		if (op->m_stream->m_completionKey == compKey)
			op->m_stream->OnComplete(result, transferSize, op);
	}
	return 0;
}

// OFFSET: 0x0068DD0C
// FUNCTION: fn_16420
void NNetworkWorkThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(N3MSGID(N3Object::NetworkWorkThread, MSG_THREAD_QUIT), 0, 0);
}

// FOLDED: fn_00889
void NNetworkWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0068DD1A
// FUNCTION: fn_16421
bool NNetworkWorkThread::Start()
{
	if (!this->Begin())
		return false;
	return true;
}

// FOLDED: fn_00414
void NNetworkWorkThread::Stop()
{
	this->End();
}
