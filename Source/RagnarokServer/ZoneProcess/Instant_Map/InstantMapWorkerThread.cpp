// The log names this file as Gravity's build saw it ("Instant map\InstantMapWorkerThread.cpp"), which __FILE__ can't
// give here. LTCG passes Start's and Stop's `this` in eax.
#include <new>
#include "InstantMapWorkerThread.h"
#include "IMWTWork.h"
#include "N3MessageMgr.h"
#include "NCriticalErrorLog.h"

CInstantMapWorkerThread* CInstantMapWorkerThread::m_cpSelf = NULL;

// OFFSET: 0x0073AD59
// FUNCTION: fn_20848
CInstantMapWorkerThread::CInstantMapWorkerThread()
	: N3Thread("InstantMapWorkerThread")
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(this->GetMyID(), this);
	if (this->N3Thread::isOK())
		m_bOK = true;
}

// OFFSET: 0x0073ADEE
// FUNCTION: fn_20849
CInstantMapWorkerThread::~CInstantMapWorkerThread()
{
	N3MessageMgr::GetObj()->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0073AF64
// FUNCTION: fn_20859
unsigned int CInstantMapWorkerThread::ThreadFunction()
{
	while (true)
	{
		if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), INFINITE) != WAIT_OBJECT_0)
			continue;

		std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> mRet = m_MessageQueue.Get();
		if (std::tr1::get<0>(mRet) != true)
			continue;

		const unsigned int message = std::tr1::get<1>(mRet);
		const unsigned int par1 = std::tr1::get<2>(mRet);
		const unsigned int par2 = std::tr1::get<3>(mRet);
		switch (message)
		{
		case N3MSGID(N3Object::CInstantMapWorkerThread, MSG_REQ_THREAD_QUIT2):
			return 0;
		case N3MSGID(N3Object::CInstantMapWorkerThread, MSG_REQUEST_WORK2):
			{
				CIMWTWork* work = reinterpret_cast<CIMWTWork*>(par1);
				work->Run();
				N3MessageMgr::GetObj()->Post(par2,
					N3MSGID(N3Object::CInstantMapWorkerThread, MSG_RESPONSE_WORK2), par1, 0);
			}
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\instant map\\instantmapworkerthread.cpp", 65,
				"unknown message receive(Msg:0x%X)", message);
			break;
		}
	}
	return 0;
}

// OFFSET: 0x0073AF36
// FUNCTION: fn_20855
void CInstantMapWorkerThread::PostThreadQuitMessage()
{
	m_MessageQueue.Put(N3MSGID(N3Object::CInstantMapWorkerThread, MSG_REQ_THREAD_QUIT2), 0, 0);
}

// OFFSET: 0x0073AF54
// FUNCTION: fn_20857
bool CInstantMapWorkerThread::Start()
{
	return this->Begin();
}

void CInstantMapWorkerThread::Stop()
{
	this->End();
}

// OFFSET: 0x0073AEB4
// FUNCTION: fn_20853
bool CInstantMapWorkerThread::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;

	m_cpSelf = new(std::nothrow) CInstantMapWorkerThread();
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

// OFFSET: 0x0073AF1E
// FUNCTION: fn_20854
void CInstantMapWorkerThread::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0073AF48
// FUNCTION: fn_20856
void CInstantMapWorkerThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam)
{
	m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
