// CReassemblyPacketMgr (ASB7, see the header).
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PC.h"
#include "CReassemblyPacketMgr.h"

#include "NCriticalErrorLog.h"
#include "ZoneEnums.h"
#include <memory>
#include <new>
#include <time.h>
#include <utility>
#include <vector>

CReassemblyPacketMgr* CReassemblyPacketMgr::m_cpSelf = NULL;

namespace
{
const unsigned long TASK_REASSEMBLYPACKET_AUTH = 82;

// 0x70e80e: the packets that can be sent, each with the answer to it
// OFFSET: 0x0070E80E
// FUNCTION: fn_19676
std::vector<std::pair<int, int> > GetPacketList()
{
	std::vector<std::pair<int, int> > packets;
	packets.push_back(std::make_pair(0x85a, 0x884));
	packets.push_back(std::make_pair(0x85b, 0x885));
	packets.push_back(std::make_pair(0x85c, 0x886));
	packets.push_back(std::make_pair(0x85d, 0x887));
	packets.push_back(std::make_pair(0x85e, 0x888));
	packets.push_back(std::make_pair(0x85f, 0x889));
	packets.push_back(std::make_pair(0x860, 0x88a));
	packets.push_back(std::make_pair(0x861, 0x88b));
	packets.push_back(std::make_pair(0x862, 0x88c));
	packets.push_back(std::make_pair(0x863, 0x88d));
	packets.push_back(std::make_pair(0x864, 0x88e));
	packets.push_back(std::make_pair(0x865, 0x88f));
	packets.push_back(std::make_pair(0x866, 0x890));
	packets.push_back(std::make_pair(0x867, 0x891));
	packets.push_back(std::make_pair(0x868, 0x892));
	packets.push_back(std::make_pair(0x869, 0x893));
	packets.push_back(std::make_pair(0x86a, 0x894));
	packets.push_back(std::make_pair(0x86b, 0x895));
	packets.push_back(std::make_pair(0x86c, 0x896));
	packets.push_back(std::make_pair(0x86d, 0x897));
	packets.push_back(std::make_pair(0x86e, 0x898));
	packets.push_back(std::make_pair(0x86f, 0x899));
	packets.push_back(std::make_pair(0x870, 0x89a));
	packets.push_back(std::make_pair(0x871, 0x89b));
	packets.push_back(std::make_pair(0x872, 0x89c));
	packets.push_back(std::make_pair(0x873, 0x89d));
	packets.push_back(std::make_pair(0x874, 0x89e));
	packets.push_back(std::make_pair(0x875, 0x89f));
	packets.push_back(std::make_pair(0x876, 0x8a0));
	packets.push_back(std::make_pair(0x877, 0x8a1));
	packets.push_back(std::make_pair(0x878, 0x8a2));
	packets.push_back(std::make_pair(0x879, 0x8a3));
	packets.push_back(std::make_pair(0x87a, 0x8a4));
	packets.push_back(std::make_pair(0x87b, 0x8a5));
	packets.push_back(std::make_pair(0x87c, 0x8a6));
	packets.push_back(std::make_pair(0x87d, 0x8a7));
	packets.push_back(std::make_pair(0x87e, 0x8a8));
	packets.push_back(std::make_pair(0x87f, 0x8a9));
	packets.push_back(std::make_pair(0x880, 0x8aa));
	packets.push_back(std::make_pair(0x881, 0x8ab));
	packets.push_back(std::make_pair(0x882, 0x8ac));
	packets.push_back(std::make_pair(0x883, 0x8ad));
	packets.push_back(std::make_pair(0x917, 0x941));
	packets.push_back(std::make_pair(0x918, 0x942));
	packets.push_back(std::make_pair(0x919, 0x943));
	packets.push_back(std::make_pair(0x91a, 0x944));
	packets.push_back(std::make_pair(0x91b, 0x945));
	packets.push_back(std::make_pair(0x91c, 0x946));
	packets.push_back(std::make_pair(0x91d, 0x947));
	packets.push_back(std::make_pair(0x91e, 0x948));
	packets.push_back(std::make_pair(0x91f, 0x949));
	packets.push_back(std::make_pair(0x920, 0x94a));
	packets.push_back(std::make_pair(0x921, 0x94b));
	packets.push_back(std::make_pair(0x922, 0x94c));
	packets.push_back(std::make_pair(0x923, 0x94d));
	packets.push_back(std::make_pair(0x924, 0x94e));
	packets.push_back(std::make_pair(0x925, 0x94f));
	packets.push_back(std::make_pair(0x926, 0x950));
	packets.push_back(std::make_pair(0x927, 0x951));
	packets.push_back(std::make_pair(0x928, 0x952));
	packets.push_back(std::make_pair(0x929, 0x953));
	packets.push_back(std::make_pair(0x92a, 0x954));
	packets.push_back(std::make_pair(0x92b, 0x955));
	packets.push_back(std::make_pair(0x92c, 0x956));
	packets.push_back(std::make_pair(0x92d, 0x957));
	packets.push_back(std::make_pair(0x92e, 0x958));
	packets.push_back(std::make_pair(0x92f, 0x959));
	packets.push_back(std::make_pair(0x930, 0x95a));
	packets.push_back(std::make_pair(0x931, 0x95b));
	packets.push_back(std::make_pair(0x932, 0x95c));
	packets.push_back(std::make_pair(0x933, 0x95d));
	packets.push_back(std::make_pair(0x934, 0x95e));
	packets.push_back(std::make_pair(0x935, 0x95f));
	packets.push_back(std::make_pair(0x936, 0x960));
	packets.push_back(std::make_pair(0x937, 0x961));
	packets.push_back(std::make_pair(0x938, 0x962));
	packets.push_back(std::make_pair(0x939, 0x963));
	packets.push_back(std::make_pair(0x93a, 0x964));
	packets.push_back(std::make_pair(0x93b, 0x965));
	packets.push_back(std::make_pair(0x93c, 0x966));
	packets.push_back(std::make_pair(0x93d, 0x967));
	packets.push_back(std::make_pair(0x93e, 0x968));
	packets.push_back(std::make_pair(0x93f, 0x969));
	packets.push_back(std::make_pair(0x940, 0x96a));
	return packets;
}

struct PACKET_HEADER
{
	/* 0000 */ short PacketType;
};

class CTask_ReassemblyPacket_AUTH : public ActorScheduler::CTask
{
public:
	explicit CTask_ReassemblyPacket_AUTH(const unsigned long in_Time) : CTask(TASK_REASSEMBLYPACKET_AUTH, in_Time) {}
	virtual ~CTask_ReassemblyPacket_AUTH() {}

	virtual bool operator()(CActor* in_cpActor);  // 0x70e5f7
};

// OFFSET: 0x0070E5F7
// FUNCTION: fn_19674
bool CTask_ReassemblyPacket_AUTH::operator()(CActor* in_cpActor)
{
	if (in_cpActor->GetErrorCount() >= MAX_ERROR_TOLERANCE)
		return true;
	if (in_cpActor->GetType() != PC_TYPE)
		return true;

	CPC* const pc = static_cast<CPC*>(in_cpActor);
	CReassemblyPacketAuth& auth = pc->m_ReassemblyPacketAuth;
	PACKET_HEADER resendPacket;
	if (auth.m_SendCount <= 0)
	{
		const DWORD now = timeGetTime();
		const DWORD period = CReassemblyPacketMgr::GetObj()->GetPeriod();
		if (now - auth.m_LastTime < period)
		{
			m_Time = auth.m_LastTime + period;
			return false;
		}
		// every player gets the same packet, another one every two hours
		static const std::vector<std::pair<int, int> > packets = GetPacketList();
		const int index = time(NULL) / 7200;
		const std::pair<int, int> ids = packets[index % packets.size()];
		PACKET_HEADER packet;
		packet.PacketType = static_cast<short>(ids.first);
		if (pc->Send2((const unsigned char*)&packet, sizeof(packet)))
		{
			auth.m_LastTime = now;
			auth.m_SentPacketID = ids.first;
			auth.m_AnswerPacketID = ids.second;
			auth.m_SendCount = 1;
		}
	}
	else if (auth.m_SendCount >= 3)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\protect\\reassemblypacket\\creassemblypacketauth.cpp", 0xf4,
			"[ReassemblyPacket] Resend Cnt Over  AID(%d) GID(%d) Name(%s)", pc->GetAccountID(), pc->GetCharacterID(), pc->GetNamePtr());
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\protect\\reassemblypacket\\creassemblypacketauth.cpp", 0xf8, 4, timeGetTime());
		return true;
	}
	else
	{
		resendPacket.PacketType = static_cast<short>(auth.m_SentPacketID);
		pc->ForceSend(sizeof(resendPacket), (char*)&resendPacket);
		++auth.m_SendCount;
	}
	m_Time = timeGetTime() + CReassemblyPacketMgr::GetObj()->GetResendTime();
	return false;
}
}

// OFFSET: 0x0070F11E
// FUNCTION: fn_19679
CReassemblyPacketMgr::CReassemblyPacketMgr()
	: m_Period(600 * 1000), m_ResendTime(30 * 1000)
{
	m_bOK = false;
	if (LoadConfig())
		m_bOK = true;
}

// OFFSET: 0x0070F142
// FUNCTION: fn_19680
bool CReassemblyPacketMgr::LoadConfig()
{
	const int period = max(600, GetPrivateProfileIntA("ReassemblyPacket", "Auth Period Second", 600, ".\\RO.inf"));
	const int resendTime = min(30, period / 10);
	m_Period = period * 1000;
	m_ResendTime = resendTime * 1000;
	return true;
}

// OFFSET: 0x0070F1A4
// FUNCTION: fn_19681
bool CReassemblyPacketMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CReassemblyPacketMgr;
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

void CReassemblyPacketMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x0070E5DD
// FUNCTION: fn_19673
CReassemblyPacketAuth::CReassemblyPacketAuth()
	: m_AnswerPacketID(0), m_SentPacketID(0), m_SendCount(0), m_LastTime(timeGetTime())
{
}

// FOLDED: fn_00591
CReassemblyPacketAuth::~CReassemblyPacketAuth()
{
}

// OFFSET: 0x0070F073
// FUNCTION: fn_19677
bool CReassemblyPacketAuth::Start(CPC* in_pPC)
{
	m_AnswerPacketID = 0;
	m_SentPacketID = 0;
	m_SendCount = 0;
	m_LastTime = 0;
	in_pPC->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(new(std::nothrow) CTask_ReassemblyPacket_AUTH(
		timeGetTime() + CReassemblyPacketMgr::GetObj()->GetPeriod())));
	return true;
}

// OFFSET: 0x0070F10D
// FUNCTION: fn_19678
void CReassemblyPacketAuth::Stop(CPC* in_pPC)
{
	in_pPC->DeleteSchedule(TASK_REASSEMBLYPACKET_AUTH);
}

CPacketHeaderKey::CPacketHeaderKey() : m_Value(0), m_Multiply(0), m_Add(0) {}

CPacketHeaderKey::~CPacketHeaderKey() {}

unsigned short CPacketHeaderKey::Get() const
{
	return (unsigned short)(((m_Multiply * m_Value + m_Add) >> 16) & 0x7fff);
}

// OFFSET: 0x0070E54C
// FUNCTION: fn_19670
void CPacketHeaderKey::Init(const unsigned int in_Value, const unsigned int in_Multiply, const unsigned int in_Add)
{
	m_Value = in_Value;
	m_Multiply = in_Multiply;
	m_Add = in_Add;
}

// OFFSET: 0x0070E564
// FUNCTION: fn_19671
void CPacketHeaderKey::Next()
{
	m_Value = m_Multiply * m_Value + m_Add;
}
