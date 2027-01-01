// The mail system's packets (RODEX, ASB7; included by PCPacketHandler.cpp behind AEGIS_ASB7). Names are ours.
#include "Rodex/CRodexMgr.h"
#include "CInstantVar.h"

const int ZONE_ID_NO_TRADE = 0x10;  // name inferred: these accounts may not attach items or zeny

#pragma pack(push, 1)
struct PACKET_CZ_RODEX_MAIL  // 0x9ea read, 0x9f5 delete
{
	short PacketType;
	unsigned char type;  // RODEX_SYSTEM::enumMAILTYPE
	__int64 id;
};
struct PACKET_CZ_RODEX_TAKE  // 0x9f1 zeny, 0x9f3 items
{
	short PacketType;
	__int64 id;
	unsigned char type;
};
struct PACKET_CZ_RODEX_ITEM  // 0xa04 add, 0xa06 remove
{
	short PacketType;
	unsigned short index;
	unsigned short count;
};
struct PACKET_CZ_RODEX_NAME  // 0xa08 open the write window, 0xa13 look for the receiver
{
	short PacketType;
	char name[24];
};
struct PACKET_CZ_RODEX_LIST  // 0xac0, 0xac1: the last mails the client has, of a character, returned, of the account
{
	short PacketType;
	__int64 id;
	__int64 returnedID;
	__int64 accountID;
};
struct PACKET_CZ_RODEX_SEND  // 0xa6e (and 0x9ec, which the target reads the same way), then the title and the text
{
	short PacketType;
	short PacketLength;
	char receiver[24];
	char sender[24];
	__int64 zeny;
	short titleLength;
	short bodyLength;
	unsigned long receiverGID;
};
#pragma pack(pop)

// ours: the target has the packet in place
static __forceinline void SendRodexWriteResult(CPC* in_pPC, const char in_Result)
{
	RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
	packet.result = in_Result;
	packet.PacketType = 0x9ed;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

enum { MAIL_MAX_BODY = 0x3e9, MAIL_MAX_TITLE = 0x33, MAIL_ITEM_FEE = 2500 };

// whether the connection still counts; else an error at the target's line (written out in each packet's function there)
__forceinline bool CPCPacketHandler::CheckRodexValid(const int in_line)
{
	if (m_pc->m_isValid)
		return true;
	m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", in_line, 4, timeGetTime());
	return false;
}

// CZ 0xa04, 0x514e2d
// OFFSET: 0x00514E2D
// FUNCTION: fn_05962
void CPCPacketHandler::OnRodexAddItem(const PACKET_CZ_RODEX_ITEM& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6adc, 4, timeGetTime());
		return;
	}
	if (!m_pc->IsMailWriting() || !RODEX_SYSTEM::CRoDexMgr::GetObj()->IsAttachAllowed() || m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_NO_TRADE) != 0)
		return;
	RODEX_SYSTEM::CRoDexMgr::GetObj()->AddItem(m_pc, in_Packet.index, in_Packet.count);
}

// CZ 0xa06, 0x51786d
// OFFSET: 0x0051786D
// FUNCTION: fn_06002
void CPCPacketHandler::OnRodexRemoveItem(const PACKET_CZ_RODEX_ITEM& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6af5, 4, timeGetTime());
		return;
	}
	if (!m_pc->IsMailWriting())
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	if (0 < in_Packet.count)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->RemoveItem(m_pc, in_Packet.index, in_Packet.count);
}

// CZ 0xa08, 0x516aef
// OFFSET: 0x00516AEF
// FUNCTION: fn_05993
void CPCPacketHandler::OnRodexOpenWrite(const PACKET_CZ_RODEX_NAME& in_Packet)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6b16, 4, timeGetTime());
		return;
	}
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		char name[24];
		bool isOK;
	} packet = { 0 };
#pragma pack(pop)
	packet.PacketType = 0xa12;
	packet.isOK = true;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 || m_pc->GetEffective(EFST_NOACTION, 0) != 0 || m_pc->IsStoreOpen()
		|| m_pc->m_pcitemInventoryMgr.IsMCStoreOpen() || m_pc->m_pcitemInventoryMgr.IsBuyingStoreOpen()
		|| m_pc->m_isGuildStoreOpen || m_pc->m_isStylingShopOpen == true || m_pc->m_useIncubator > 0
		|| m_pc->m_exchangeItemInfo.AID > 0 || m_pc->IsMailWriting())
	{
		packet.isOK = false;
	}
	else
	{
		SYSTEMTIME now = { 0 };
		GetLocalTime(&now);
		const int today = (now.wYear * 100 + now.wMonth) * 100 + now.wDay;
		// more than 100 mails today; the target never counts so far (CPC::OnMailSent)
		if (today == m_pc->GetEffective(EFST_DAILYSENDMAILCNT, 0) && m_pc->GetEffective(EFST_DAILYSENDMAILCNT, 1) >= 100)
		{
			SendRodexWriteResult(m_pc, 2);
			return;
		}
		strcpy_s(packet.name, sizeof(packet.name), in_Packet.name);
		m_pc->SetMailWriteState(CPC::MAILWRITE_OPEN);
	}
	m_pc->Send(sizeof(packet), (const char*)&packet);
}

// CZ 0x9f1, 0x517cb3
// OFFSET: 0x00517CB3
// FUNCTION: fn_06005
void CPCPacketHandler::OnRodexGetZeny(const PACKET_CZ_RODEX_TAKE& in_Packet)
{
	if (m_pc->GetAsyncMonopolyProcessType() == 4)
		return;
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6ac5, 4, timeGetTime());
		return;
	}
	if (in_Packet.id < 0 || m_pc->IsMailWriting() || m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 || m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
		return;
	RODEX_SYSTEM::CRoDexMgr::GetObj()->GetZeny(m_pc, in_Packet.type, in_Packet.id);
}

// CZ 0x9f3, 0x51652e
// OFFSET: 0x0051652E
// FUNCTION: fn_05987
void CPCPacketHandler::OnRodexGetItem(const PACKET_CZ_RODEX_TAKE& in_Packet)
{
	if (!m_pc->m_isValid)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a8f, 4, timeGetTime());
		return;
	}
	if (m_pc->GetAsyncMonopolyProcessType() == 4 || m_pc->IsMailWriting() || in_Packet.id < 0)
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0 || m_pc->GetEffective(EFST_NOACTION, 0) != 0 || m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (m_pc->GetOpenWindows(0x127040) != 0)
	{
		m_pc->SendZCMsg(MSI_BUSY);
		return;
	}
	if (in_Packet.type == RODEX_SYSTEM::MAIL_ACCOUNT)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->GetAccountItem(m_pc, in_Packet.id);
	else
		RODEX_SYSTEM::CRoDexMgr::GetObj()->GetItem(m_pc, in_Packet.id, in_Packet.type);
}

// CZ 0xa6e and 0x9ec, 0x5178e4
// OFFSET: 0x005178E4
// FUNCTION: fn_06003
void CPCPacketHandler::OnRodexSend(PACKET_CZ_RODEX_SEND& io_Packet, const int in_Length)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x69d4, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEventNo() != 0)
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		m_pc->SendZCMsg(MSI_BUSY);
		return;
	}
	if (m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_NOACTION, 0) != 0)
		return;
	if (m_pc->m_exchangeItemInfo.AID > 0)
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (!m_pc->IsMailWriting())
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (m_pc->m_isLapineBoxOpen == true)
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (m_pc->m_isStylingShopOpen == true)
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 1;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (!m_pc->IsMailReceiverOK())
	{
		RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
		packet.PacketType = 0x9ed;
		packet.result = 4;
		m_pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	if (in_Length != (int)sizeof(io_Packet) + io_Packet.bodyLength + io_Packet.titleLength)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a39, 4, timeGetTime());
		return;
	}
	if (MAIL_MAX_BODY < io_Packet.bodyLength)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a40, 4, timeGetTime());
		return;
	}
	if (MAIL_MAX_TITLE < io_Packet.titleLength)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a46, 4, timeGetTime());
		return;
	}
	const int itemCnt = m_pc->m_pcitemInventoryMgr.m_writeMail.GetSize();
	__int64 total = (__int64)((double)(io_Packet.zeny * 2) / 100.0 + itemCnt * MAIL_ITEM_FEE);
	const __int64 fee = total;
	total += io_Packet.zeny;
	if (total > m_pc->m_characterInfo.money)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a56, 4, timeGetTime());
		return;
	}
	if (io_Packet.zeny > 0)
	{
		if (g_zoneScript.CheckAccount((m_pc)->GetAccountName(), (m_pc)->GetAccountID(), ZONE_ID_NO_TRADE)
			|| !RODEX_SYSTEM::CRoDexMgr::GetObj()->IsAttachAllowed())
		{
			RODEX_SYSTEM::PACKET_ZC_RODEX_WRITE_RESULT packet;
			packet.PacketType = 0x9ed;
			packet.result = 1;
			m_pc->Send(sizeof(packet), (const char*)&packet);
			return;
		}
	}
	io_Packet.receiver[23] = 0;
	io_Packet.sender[23] = 0;
	if (strlen(io_Packet.sender) < 2)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a72, 4, timeGetTime());
		return;
	}
	const char* const title_text = (const char*)(&io_Packet + 1);
	const char* const body_text = title_text + io_Packet.titleLength;
	const std::string title(title_text, title_text + io_Packet.titleLength);
	if (title.size() <= 4)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6a7c, 4, timeGetTime());
		return;
	}
	const std::string body(body_text, body_text + io_Packet.bodyLength);
	RODEX_SYSTEM::CRoDexMgr::GetObj()->Send(m_pc, io_Packet.receiver, io_Packet.zeny, io_Packet.sender, title.c_str(),
		body.c_str(), fee, io_Packet.receiverGID);
}

// CZ 0x9e9, 0x513327: the window closes; the mails are counted again
// OFFSET: 0x00513327
// FUNCTION: fn_05923
void CPCPacketHandler::OnRodexClose()
{
	m_pc->m_isMailOpen = 0;
	m_pc->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_CHARDB, 0);
	m_pc->ResetEffective(EFST_GET_CNT_UNREAD_RODEX_GLOBALDB, 0);
}

// CZ 0x9ea, 0x5176be
void CPCPacketHandler::OnRodexRead(const PACKET_CZ_RODEX_MAIL& in_Packet)
{
	if (in_Packet.id >= 0)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->Read(m_pc, in_Packet.type, in_Packet.id);
}

// CZ 0x9f5, 0x516118
// OFFSET: 0x00516118
// FUNCTION: fn_05981
void CPCPacketHandler::OnRodexDelete(const PACKET_CZ_RODEX_MAIL& in_Packet)
{
	if (in_Packet.id >= 0)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->Delete(m_pc, in_Packet.type, in_Packet.id);
}

// CZ 0xa03, 0x5156e5: the write window closes
// OFFSET: 0x005156E5
// FUNCTION: fn_05971
void CPCPacketHandler::OnRodexCancelWrite(const short& in_Packet)
{
	if (!CheckRodexValid(0x6b07))
		return;
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) <= 0)
		m_pc->ClearMail();
}

// CZ 0xa13, 0x513078
// OFFSET: 0x00513078
// FUNCTION: fn_05917
void CPCPacketHandler::OnRodexCheckReceiver(PACKET_CZ_RODEX_NAME& io_Packet)
{
	io_Packet.name[23] = 0;
	RODEX_SYSTEM::CRoDexMgr::GetObj()->CheckReceiver(m_pc, io_Packet.name);
}

// CZ 0xac0, 0x51421a; nothing while a list is on its way
void CPCPacketHandler::OnRodexOpen(const PACKET_CZ_RODEX_LIST& in_Packet)
{
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x7a) == 0)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->Open(m_pc, in_Packet.id, in_Packet.returnedID, in_Packet.accountID);
}

// CZ 0xac1, 0x518436
void CPCPacketHandler::OnRodexRequestList(const PACKET_CZ_RODEX_LIST& in_Packet)
{
	if (m_pc->GetInstantVar((CInstantVar::enumVAR)0x7a) == 0)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->RequestMailList(m_pc, in_Packet.id, in_Packet.returnedID, in_Packet.accountID);
}

// false: none of these packets
bool CPCPacketHandler::DispatchPacketRodex(short in_Header, int in_Length)
{
	switch (in_Header)
	{
	case 0x9e8:  // read and ignored
	case 0x9ee:
	case 0x9ef:
		{
			char packet[11];
			m_recvQueue->GetData(sizeof(packet), packet);
		}
		break;
	case 0x9e9:
		{
			short packet = 0;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexClose();
		}
		break;
	case 0x9ea:
		{
			PACKET_CZ_RODEX_MAIL packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexRead(packet);
		}
		break;
	case 0x9f5:
		{
			PACKET_CZ_RODEX_MAIL packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexDelete(packet);
		}
		break;
	case 0x9f1:
		{
			PACKET_CZ_RODEX_TAKE packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexGetZeny(packet);
		}
		break;
	case 0x9f3:
		{
			PACKET_CZ_RODEX_TAKE packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexGetItem(packet);
		}
		break;
	case 0xa03:
		{
			short packet = 0;
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexCancelWrite(packet);
		}
		break;
	case 0xa04:
		{
			PACKET_CZ_RODEX_ITEM packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexAddItem(packet);
		}
		break;
	case 0xa06:
		{
			PACKET_CZ_RODEX_ITEM packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexRemoveItem(packet);
		}
		break;
	case 0xa08:
		{
			PACKET_CZ_RODEX_NAME packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexOpenWrite(packet);
		}
		break;
	case 0xa13:
		{
			PACKET_CZ_RODEX_NAME packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			OnRodexCheckReceiver(packet);
		}
		break;
	case 0xac0:
	case 0xac1:
		{
			PACKET_CZ_RODEX_LIST packet = { 0 };
			m_recvQueue->GetData(sizeof(packet), (char*)&packet);
			if (in_Header == 0xac0)
				OnRodexOpen(packet);
			else
				OnRodexRequestList(packet);
		}
		break;
	case 0x9ec:
	case 0xa6e:
		{
			std::vector<char> buffer(max(in_Length, (int)sizeof(PACKET_CZ_RODEX_SEND)));
			m_recvQueue->GetData(in_Length, &buffer[0]);
			OnRodexSend(*(PACKET_CZ_RODEX_SEND*)&buffer[0], in_Length);
		}
		break;
	default:
		return false;
	}
	return true;
}
