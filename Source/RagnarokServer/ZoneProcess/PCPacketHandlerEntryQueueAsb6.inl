// The client's packets for the battlefield's entry queues and lobbies (ASB6 only, see CEntryQueueMgr.h), ASB6 0x4cd31e-0x4cd57d.
// Included by PCPacketHandler.cpp. The names of the methods are ours. The queue's name may fill all of its 24 bytes.
#pragma pack(push, 1)
struct PACKET_CZ_REQ_ENTRY_QUEUE_APPLY { short PacketType; short ApplyType; char EntryQueueName[24]; };  // 0x8d7
struct PACKET_CZ_ENTRY_QUEUE { short PacketType; char EntryQueueName[24]; };  // 0x8da cancel, 0x90a ranking
struct PACKET_CZ_REPLY_ENTRY_QUEUE_ADMISSION { short PacketType; unsigned char Reply; char EntryQueueName[24]; };  // 0x8dd
struct PACKET_CZ_REPLY_LOBBY_ADMISSION { short PacketType; unsigned char Reply; char EntryQueueName[24]; char LobbyName[24]; };  // 0x8e0
#pragma pack(pop)

// OFFSET: 0x005161A4
// FUNCTION: fn_05983
void CPCPacketHandler::OnReqEntryQueueApply(const PACKET_CZ_REQ_ENTRY_QUEUE_APPLY& in_packet)
{
	if (in_packet.EntryQueueName[0] == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x63eb, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid != 1 || m_pc->m_mapRes == NULL)
		return;
	if (m_pc->IsItPossible(0x13) != 0)
		return;
	m_pc->ReqEntryQueueApply(std::string(in_packet.EntryQueueName, in_packet.EntryQueueName + 24), in_packet.ApplyType);
}

// OFFSET: 0x00516230
// FUNCTION: fn_05984
void CPCPacketHandler::OnReqEntryQueueCancel(const PACKET_CZ_ENTRY_QUEUE& in_packet)
{
	if (in_packet.EntryQueueName[0] == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x63ff, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid != 1 || m_pc->m_mapRes == NULL)
		return;
	m_pc->ReqEntryQueueCancel(std::string(in_packet.EntryQueueName, in_packet.EntryQueueName + 24));
}

// OFFSET: 0x00514999
// FUNCTION: fn_05957
void CPCPacketHandler::OnReplyEntryQueueAdmission(const PACKET_CZ_REPLY_ENTRY_QUEUE_ADMISSION& in_packet)
{
	if (in_packet.EntryQueueName[0] == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6412, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid != 1 || m_pc->m_mapRes == NULL)
		return;
	m_pc->ReplyEntryQueueAdmission(in_packet.Reply, std::string(in_packet.EntryQueueName, in_packet.EntryQueueName + 24));
}

// OFFSET: 0x00514A17
// FUNCTION: fn_05958
void CPCPacketHandler::OnReplyLobbyAdmission(const PACKET_CZ_REPLY_LOBBY_ADMISSION& in_packet)
{
	if (in_packet.EntryQueueName[0] != 0 && in_packet.LobbyName[0] != 0)
	{
		if (m_pc->m_isValid != 1 || m_pc->m_mapRes == NULL)
			return;
		m_pc->ReplyLobbyAdmission(in_packet.Reply, std::string(in_packet.EntryQueueName, in_packet.EntryQueueName + 24),
			std::string(in_packet.LobbyName, in_packet.LobbyName + 24));
	}
	else
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6425, 4, timeGetTime());
}

// OFFSET: 0x005162A9
// FUNCTION: fn_05985
void CPCPacketHandler::OnReqEntryQueueRanking(const PACKET_CZ_ENTRY_QUEUE& in_packet)
{
	if (in_packet.EntryQueueName[0] == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x643a, 4, timeGetTime());
		return;
	}
	if (m_pc->m_isValid != 1 || m_pc->m_mapRes == NULL)
		return;
	m_pc->ReqEntryQueueRanking(std::string(in_packet.EntryQueueName, in_packet.EntryQueueName + 24));
}

