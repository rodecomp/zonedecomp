// C2CharacterServerClient (Client\CharacterServerClient\C2CharacterServerClient.cpp, base build PDB; line numbers
// from the base build's log calls). The twin of C2InterServerClient (its scheduler's tasks are local to the unit; the
// anonymous namespace's hash is the build's); the base build's linker folded the two schedulers' functions (ICF) under
// this class's names.
#include "stdafx.h"
#include "AegisBuilds.h"
#include "C2CharacterServerClient.h"
#include "Client/C2ClientMgr.h"
#include "CZsvrSchedulerIdentity.h"
#include "ExpParameter.h"
#include "HSvrIOPacketHandlerPackets.h"
#include "NCriticalErrorLog.h"
#include "NOutputTextMgr.h"
#include "N3MessageMgr.h"
#include "N3IPAddr.h"
#include <mmsystem.h>
#include <new>

C2CharacterServerClient* C2CharacterServerClient::m_cpSelf = NULL;

namespace
{
	// the keep-alive: the connection is cut when nothing came for 18 s, else a ping goes out after 3 s of silence
	class lcC2CharacterServerClientLivePing : public N3SchedulerTask<C2CharacterServerClient>
	{
public:
		// OFFSET: 0x00749C6F
		// FUNCTION: fn_21412
		virtual bool operator()(C2CharacterServerClient* in_cpOwner)
		{
			unsigned long now = timeGetTime();
			if (in_cpOwner->m_PacketHandler.m_dwLastRecvPacketTM + 18000 < now)
			{
				in_cpOwner->AddDisconnectReqCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclient.cpp", 107);
			}
			else if (in_cpOwner->m_dwLastSendTM + 3000 < now)
			{
				PACKET_ZH_PING_LIVE packet;
				packet.PacketType = HEADER_ZH_PING_LIVE;
				in_cpOwner->Send(sizeof(packet), (const char*)&packet);
			}
			else if (in_cpOwner->m_PacketHandler.m_dwLastRecvPacketTM + 3000 < now)
			{
				PACKET_ZH_PING_LIVE packet;
				packet.PacketType = HEADER_ZH_PING_LIVE;
				in_cpOwner->Send(sizeof(packet), (const char*)&packet);
			}
			m_Time += 5000;
			return false;
		}
		lcC2CharacterServerClientLivePing(const unsigned long in_Identity, const unsigned long in_Time)
			: N3SchedulerTask<C2CharacterServerClient>(in_Identity, in_Time)
		{
		}
		virtual ~lcC2CharacterServerClientLivePing() {}
	};

	class lcC2CharacterServerClientAuthTimeOut : public N3SchedulerTask<C2CharacterServerClient>
	{
public:
		// OFFSET: 0x00749C39
		// FUNCTION: fn_21411
		virtual bool operator()(C2CharacterServerClient* in_cpOwner)
		{
			if (!in_cpOwner->m_bAuthenticated)
			{
				in_cpOwner->AddDisconnectReqCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclient.cpp", 144);
				NOutputTextMgr::GetObj()->InsertFmt("[HSVR] auth time out");
			}
			return true;
		}
		lcC2CharacterServerClientAuthTimeOut(const unsigned long in_Identity, const unsigned long in_Time)
			: N3SchedulerTask<C2CharacterServerClient>(in_Identity, in_Time)
		{
		}
		virtual ~lcC2CharacterServerClientAuthTimeOut() {}
	};
}

// OFFSET: 0x00749A4C
// FUNCTION: fn_21405
C2CharacterServerClient::C2CharacterServerClient(N3IPAddr in_ServerIPAddr, int in_ServerPortNum)
	: C2Client("CharacterServerClient", in_ServerIPAddr, in_ServerPortNum), m_dwLastSendTM(timeGetTime())
{
	m_bOK = false;
	N3MessageMgr::GetObj()->Insert(GetMyID(), this);
	m_bAuthenticated = false;
	m_asyncStream.Init(&m_PacketHandler);
	m_asyncStream.SetRecvQueueSize(8192000);
	m_bOK = true;
}

// OFFSET: 0x00749BA1
// FUNCTION: fn_21409
C2CharacterServerClient::~C2CharacterServerClient()
{
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x00749E22
// FUNCTION: fn_21420
bool C2CharacterServerClient::CreateInstance(N3IPAddr in_ServerIPAddr, int in_ServerPortNum)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) C2CharacterServerClient(in_ServerIPAddr, in_ServerPortNum);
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

// OFFSET: 0x00749EBF
// FUNCTION: fn_21421
void C2CharacterServerClient::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00749ED9
// FUNCTION: fn_21422
bool C2CharacterServerClient::Init(const unsigned int in_hSocket)
{
	if (!C2Client::Init(in_hSocket, &m_PacketHandler))
		return false;

	m_ProcessStep(1);
	m_Scheduler.Init();
	m_bAuthenticated = false;
	m_dwLastSendTM = timeGetTime();
	m_PacketHandler.m_dwLastRecvPacketTM = timeGetTime();

	{
		N3Scheduler<C2CharacterServerClient>::TASKPTR task(
			new (std::nothrow) lcC2CharacterServerClientLivePing(1, timeGetTime() + 5000));
		m_Scheduler.Insert(task);
	}
	{
		N3Scheduler<C2CharacterServerClient>::TASKPTR task(new (std::nothrow) lcC2CharacterServerClientAuthTimeOut(
			InstanceCZsvrSchedulerIdentity()->Get(), timeGetTime() + 5000));
		m_Scheduler.Insert(task);
	}

	PACKET_XX_CONNECT packet;
	packet.PacketType = HEADER_XX_CONNECT;
	m_asyncStream.m_recvQueue.resetANDinsert(sizeof(packet), (const char*)&packet);
	return true;
}

// OFFSET: 0x0074A24C
// FUNCTION: fn_21426
void C2CharacterServerClient::Send(int in_Length, const char* in_pBuffer)
{
	if (m_ProcessStep() == 1)
	{
		m_asyncStream.Send(in_Length, in_pBuffer);
		m_dwLastSendTM = timeGetTime();
	}
}

// OFFSET: 0x0074A27A
// FUNCTION: fn_21427
void C2CharacterServerClient::SetAuth(const bool in_bAuthenticated)
{
	m_bAuthenticated = in_bAuthenticated;
	if (in_bAuthenticated)
		NOutputTextMgr::GetObj()->InsertFmt("[HSVR] auth success");
}

// the steps of a closing connection: 2 stop the ping and close the stream, 3 wait for its operations, 4 let the
// client manager know (10 s)
// OFFSET: 0x0074A11A
// FUNCTION: fn_21425
void C2CharacterServerClient::ProcessCleanUp()
{
	switch (m_ProcessStep())
	{
	case 2:
		m_bAuthenticated = false;
		m_Scheduler.Delete(1);
		m_asyncStream.Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclient.cpp", 0x181, true);
		m_ProcessStep(3);
		break;
	case 3:
		if (m_asyncStream.GetIOCPoperationCnt() <= 0)
		{
			m_ProcessStep(4);
		}
		else
		{
			if (m_ProcessStep.m_Time + 10000 >= timeGetTime())
				break;
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclient.cpp", 0x195,
				"IOCP\xBF\xA1 \xC0\xA7\xC0\xD3\xB5\xC8 \xC0\xDB\xBE\xF7\xC0\xCC \xB8\xB6\xB9\xAB\xB8\xAE \xB5\xC7\xC1\xF6 "
				"\xBE\xCA\xBE\xD2\xB4\xD9(%d)",
				m_asyncStream.GetIOCPoperationCnt());
			m_ProcessStep(4);
		}
		{
			PACKET_XX_DISCONNECT packet;
			packet.PacketType = HEADER_XX_DISCONNECT;
			m_asyncStream.m_recvQueue.resetANDinsert(sizeof(packet), (const char*)&packet);
		}
		m_PacketHandler.OnProcess();
		break;
	case 4:
		if (timeGetTime() - m_ProcessStep.m_Time > 10000)  // ASB7 0x74a157; the 2013 build has it the other way round
		{
			m_ProcessStep(0);
			InstanceC2ClientMgr()->OnDisconnect(GetMyID());
		}
		break;
	}
}

// OFFSET: 0x0074A06B
// FUNCTION: fn_21423
void C2CharacterServerClient::MessageProcess()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
		return;
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) == true &&
		std::tr1::get<1>(message) == N3MSGID(N3Object::SteamObject, C2StreamObject::MSG_DISCONNECT))
	{
		if (m_ProcessStep() == 1)
			this->AddDisconnectReqCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\characterserverclient\\c2characterserverclient.cpp", 272);
	}
}

// OFFSET: 0x0074A0C1
// FUNCTION: fn_21424
void C2CharacterServerClient::Process()
{
	MessageProcess();
	m_Scheduler.Process(this);
	if (m_ProcessStep() == 1)
	{
		if (this->GetDisconnectReqCnt() == 0)
		{
			m_PacketHandler.OnProcess();
			return;
		}
		m_ProcessStep(2);
	}
	else if (m_ProcessStep() != 0)
	{
		ProcessCleanUp();
	}
}
