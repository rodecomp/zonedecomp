// CPartyBookingSearchWork (decompiled from the base build).
#include "PartyBookingSearchWork.h"
#include "PartyBookingSystemMgr.h"
#include "PartyBookingPacket.h"
#include "CVarLenPacketPtr.h"
#include "PC.h"

// OFFSET: 0x006BFB1A
// FUNCTION: fn_17601
CPartyBookingSearchWork::CPartyBookingSearchWork()
{
	Init(-1, -1, -1);
}

// OFFSET: 0x006BFB53
// FUNCTION: fn_17602
CPartyBookingSearchWork::~CPartyBookingSearchWork()
{
	Init(-1, -1, -1);
}

// OFFSET: 0x006BFBB6
// FUNCTION: fn_17604
void CPartyBookingSearchWork::Init(short in_MapID, short in_Level, short in_Job)
{
	m_MapID = in_MapID;
	m_Level = in_Level;
	m_Job = in_Job;
	m_SearchResultList.clear();
}

// OFFSET: 0x006BFBDA
// FUNCTION: fn_17605
bool CPartyBookingSearchWork::IsExistSearchResult(short in_MapID, short in_Level, short in_Job)
{
	if (m_MapID == in_MapID && m_Level == in_Level && m_Job == in_Job && m_SearchResultList.size() != 0)
		return true;

	return false;
}

// OFFSET: 0x006BFBA4
// FUNCTION: fn_17603
void CPartyBookingSearchWork::AddIndex(unsigned long in_Index)
{
	m_SearchResultList.push_back(in_Index);
}

// OFFSET: 0x006BFC0B
// FUNCTION: fn_17606
void CPartyBookingSearchWork::SendZC_PARTY_BOOKING_ACK_SEARCH(CPC* const in_cpPlayer, unsigned long in_LastIndex,
	short in_ResultCount)
{
	CVarLenPacketPtr<PACKET_ZC_PARTY_BOOKING_ACK_SEARCH, 480> Packet;
	Packet->PacketType = HEADER_ZC_PARTY_BOOKING_ACK_SEARCH;

	int Count = 0;
	while (Count != in_ResultCount && m_SearchResultList.size() != 0)
	{
		unsigned long Index = m_SearchResultList.front();
		m_SearchResultList.pop_front();
		if (Index < in_LastIndex)
			continue;

		PARTY_BOOKING_AD_INFO Info;
		if (CPartyBookingSystemMgr::GetObj()->GetPartyBookingADInfo(Index, Info))
		{
			Packet.add(reinterpret_cast<unsigned char*>(&Info), sizeof(Info));
			++Count;
		}
	}

	Packet->IsExistMoreResult = m_SearchResultList.size() != 0;
	Packet->PacketLength = Packet.size();
	in_cpPlayer->Send(Packet->PacketLength, Packet);
}
