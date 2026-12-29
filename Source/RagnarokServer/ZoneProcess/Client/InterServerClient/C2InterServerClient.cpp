// C2InterServerClient (Client\InterServerClient\C2InterServerClient.cpp, base build PDB; line numbers from the base
// build's log calls). Its scheduler's three tasks are local to the unit (the anonymous namespace's hash is the
// build's). The character server client is its twin: the base build's linker folded their scheduler instances (ICF).
#include "AegisChanges.h"
#include "stdafx.h"
#include "C2InterServerClient.h"
#include "Client/C2ClientMgr.h"
#include "CZsvrSchedulerIdentity.h"
#include "CharacterMgr.h"
#include "ExpParameter.h"
#include "GVar.h"
#include "HSvrIOPacketHandlerPackets.h"
#include "NCriticalErrorLog.h"
#include "NOutputTextMgr.h"
#include "N3MessageMgr.h"
#include "N3IPAddr.h"
#include <mmsystem.h>
#include <new>

C2InterServerClient* C2InterServerClient::m_cpSelf = NULL;

namespace
{
	// the keep-alive: the connection is cut when nothing came for 18 s, else a ping goes out after 3 s of silence
	class lcC2InterServerClientLivePing : public N3SchedulerTask<C2InterServerClient>
	{
public:
		// OFFSET: 0x0074802C
		// FUNCTION: fn_21361
		virtual bool operator()(C2InterServerClient* in_cpOwner)
		{
			unsigned long now = timeGetTime();
			if (in_cpOwner->m_PacketHandler.m_dwLastRecvPacketTM + 18000 < now)
			{
				in_cpOwner->AddDisconnectReqCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclient.cpp", 0xe9);
			}
			else if (in_cpOwner->m_dwLastSendTM + 3000 < now)
			{
				PACKET_ZI_PING_LIVE packet;
				packet.PacketType = HEADER_ZI_PING_LIVE;
				in_cpOwner->Send(sizeof(packet), (const char*)&packet);
			}
			m_Time += 3000;
			return false;
		}
		lcC2InterServerClientLivePing(const unsigned long in_Identity, const unsigned long in_Time)
			: N3SchedulerTask<C2InterServerClient>(in_Identity, in_Time)
		{
		}
		virtual ~lcC2InterServerClientLivePing() {}
	};

	// the zone's state: its memory (in KB) and NPC count
	class lcC2InterServerClientState : public N3SchedulerTask<C2InterServerClient>
	{
public:
		// OFFSET: 0x00748091
		// FUNCTION: fn_21362
		virtual bool operator()(C2InterServerClient* in_cpOwner)
		{
#pragma pack(push, 1)
			struct
			{
				short header;
				unsigned long memoryKB;
				int npcCount;
			} packet = { 0 };
#pragma pack(pop)
			packet.header = 0x2a90;
			packet.memoryKB = CGVar::GetObj()->GetUsedMemoryBytes() >> 10;
			packet.npcCount = CCharacterMgr::GetObj()->GetNPCCount();
			in_cpOwner->Send(sizeof(packet), (const char*)&packet);
			m_Time += 60000;
			return false;
		}
		lcC2InterServerClientState(const unsigned long in_Identity, const unsigned long in_Time)
			: N3SchedulerTask<C2InterServerClient>(in_Identity, in_Time)
		{
		}
		virtual ~lcC2InterServerClientState() {}
	};

	class lcC2InterServerClientAuthTimeOut : public N3SchedulerTask<C2InterServerClient>
	{
public:
		// OFFSET: 0x00747FF6
		// FUNCTION: fn_21360
		virtual bool operator()(C2InterServerClient* in_cpOwner)
		{
			if (!in_cpOwner->m_bAuthenticated)
			{
				in_cpOwner->AddDisconnectReqCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclient.cpp", 0x156);
				NOutputTextMgr::GetObj()->InsertFmt("[ISVR] auth time out");
			}
			return true;
		}
		lcC2InterServerClientAuthTimeOut(const unsigned long in_Identity, const unsigned long in_Time)
			: N3SchedulerTask<C2InterServerClient>(in_Identity, in_Time)
		{
		}
		virtual ~lcC2InterServerClientAuthTimeOut() {}
	};
}

// OFFSET: 0x00747E02
// FUNCTION: fn_21354
C2InterServerClient::C2InterServerClient(N3IPAddr in_ServerIPAddr, int in_ServerPortNum)
	: C2Client("InterServerClient", in_ServerIPAddr, in_ServerPortNum), m_bOK(false), m_dwLastSendTM(timeGetTime())
{
	m_bOK = false;
	m_bAuthenticated = false;
	N3MessageMgr::GetObj()->Insert(GetMyID(), this);
	m_asyncStream.Init(&m_PacketHandler);
	m_asyncStream.SetRecvQueueSize(8192000);
	m_bOK = true;
}

// OFFSET: 0x00747F5E
// FUNCTION: fn_21358
C2InterServerClient::~C2InterServerClient()
{
	N3MessageMgr::GetObj()->Remove(GetMyID(), this);
}

// OFFSET: 0x00748298
// FUNCTION: fn_21371
bool C2InterServerClient::CreateInstance(N3IPAddr in_ServerIPAddr, int in_ServerPortNum)
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new (std::nothrow) C2InterServerClient(in_ServerIPAddr, in_ServerPortNum);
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

// OFFSET: 0x00748335
// FUNCTION: fn_21372
void C2InterServerClient::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0074834E
// FUNCTION: fn_21373
bool C2InterServerClient::Init(const unsigned int in_hSocket)
{
	if (!C2Client::Init(in_hSocket, &m_PacketHandler))
		return false;

	m_ProcessStep(1);
	m_bAuthenticated = false;
	m_Scheduler.Init();
	m_dwLastSendTM = timeGetTime();
	m_PacketHandler.m_dwLastRecvPacketTM = timeGetTime();

	{
		N3Scheduler<C2InterServerClient>::TASKPTR task(
			new (std::nothrow) lcC2InterServerClientLivePing(1, timeGetTime() + 3000));
		m_Scheduler.Insert(task);
	}
	{
		N3Scheduler<C2InterServerClient>::TASKPTR task(
			new (std::nothrow) lcC2InterServerClientState(2, timeGetTime() + 60000));
		m_Scheduler.Insert(task);
	}
	{
		N3Scheduler<C2InterServerClient>::TASKPTR task(new (std::nothrow) lcC2InterServerClientAuthTimeOut(
			InstanceCZsvrSchedulerIdentity()->Get(), timeGetTime() + 5000));
		m_Scheduler.Insert(task);
	}

	PACKET_XX_CONNECT packet;
	packet.PacketType = HEADER_XX_CONNECT;
	m_asyncStream.m_recvQueue.resetANDinsert(sizeof(packet), (const char*)&packet);
	return true;
}

// OFFSET: 0x007487A0
// FUNCTION: fn_21377
void C2InterServerClient::Send(int in_Length, const char* in_pBuffer)
{
	if (m_ProcessStep() == 1)
	{
		m_asyncStream.Send(in_Length, in_pBuffer);
		m_dwLastSendTM = timeGetTime();
	}
}

// the steps of a closing connection: 2 stop the tasks and close the stream, 3 wait for its operations, 4 let the
// client manager know (10 s)
// OFFSET: 0x00748663
// FUNCTION: fn_21376
void C2InterServerClient::ProcessCleanup()
{
	switch (m_ProcessStep())
	{
	case 2:
		m_Scheduler.Delete(1);
		m_Scheduler.Delete(2);
		m_bAuthenticated = false;
		m_asyncStream.Close("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclient.cpp", 0x1ca, true);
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
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclient.cpp", 0x1dd,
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
		if (timeGetTime() - m_ProcessStep.m_Time >= 10000)  // ASB7 0x7486a0; the 2013 build has it the other way round
		{
			m_ProcessStep(0);
			InstanceC2ClientMgr()->OnDisconnect(GetMyID());
		}
		break;
	}
}

// OFFSET: 0x00748565
// FUNCTION: fn_21374
void C2InterServerClient::MessageProcess()
{
	if (WaitForSingleObject(m_MessageQueue.GetSemaphoreHandle(), 0) != WAIT_OBJECT_0)
		return;
	std::tr1::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
	if (std::tr1::get<0>(message) == true)
	{
		const unsigned int messageID = std::tr1::get<1>(message);
		const unsigned int fileName = std::tr1::get<2>(message);
		const unsigned int lineNumber = std::tr1::get<3>(message);
		if (messageID == N3MSGID(N3Object::SteamObject, C2StreamObject::MSG_DISCONNECT))
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\client\\interserverclient\\c2interserverclient.cpp", 0x213,
				"[ISVR] receive disconnect process step(%d)", m_ProcessStep());
			if (m_ProcessStep() == 1)
				this->AddDisconnectReqCnt(MSGpar::GetStr(fileName).c_str(), lineNumber);
		}
	}
}

// OFFSET: 0x0074860A
// FUNCTION: fn_21375
void C2InterServerClient::Process()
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
		ProcessCleanup();
	}
}
