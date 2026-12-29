// The bank's packets (ASB7; included by PCPacketHandler.cpp behind AEGIS_ASB7). Function names are ours.
#include "Banking/CBankingMgr.h"
#include "../shared/N3MessageMgr.h"

// 0x5151cd
// OFFSET: 0x005151CD
// FUNCTION: fn_05966
void CPCPacketHandler::OnBankingDeposit(const PACKET_CZ_REQ_BANKING& in_Packet)
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (m_pc->m_exchangeItemInfo.AID != 0 || m_pc->IsMCStoreOpen() != 0
		|| m_pc->m_pcitemInventoryMgr.IsBuyingStoreOpen() || m_pc->m_pcitemInventoryMgr.IsStoreOpen() != 0
		|| m_pc->IsMailWriting() || m_pc->m_isGuildStoreOpen || m_pc->m_isStylingShopOpen == true
		|| m_pc->GetOpenWindows(CPC::OPENWINDOW_REFINING) != 0 || m_pc->GetOpenWindows(CPC::OPENWINDOW_NPCEVENT) != 0
		|| m_pc->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0)
	{
		PACKET_ZC_ACK_BANKING packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_BANKING_DEPOSIT;
		packet.result = 4;
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_pc->GetAccountID() != in_Packet.AID)
		return;
	if (m_pc->m_lockCounter != 0)
		return;
	if (in_Packet.amount <= 0)
		return;
	int money = 0;
	m_pc->GetParameterValue(VAR_MONEY, money);
	if (money < in_Packet.amount)
	{
		PACKET_ZC_ACK_BANKING packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_BANKING_DEPOSIT;
		packet.result = 2;
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	if (!m_pc->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpBankingPermit(m_pc))))
	{
		PACKET_ZC_ACK_BANKING packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_BANKING_DEPOSIT;
		packet.result = 1;
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	N3MessageMgr::GetObj()->Post(CBankingMgr::GetObj()->GetMyID(), N3MSGID(CBankingMgr::OBJECT_KIND, CBankingMgr::MSG_DEPOSIT),
		m_pc->GetAccountID(), in_Packet.amount);
}

// 0x5153c9: unlike the deposit it also asks for the box
// OFFSET: 0x005153C9
// FUNCTION: fn_05967
void CPCPacketHandler::OnBankingWithdraw(const PACKET_CZ_REQ_BANKING& in_Packet)
{
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		return;
	if (m_pc->m_exchangeItemInfo.AID != 0 || m_pc->IsMCStoreOpen() != 0
		|| m_pc->m_pcitemInventoryMgr.IsBuyingStoreOpen() || m_pc->m_pcitemInventoryMgr.IsStoreOpen() != 0
		|| m_pc->m_isGuildStoreOpen || m_pc->IsMailWriting() || m_pc->m_isLapineBoxOpen || m_pc->m_isStylingShopOpen == true
		|| m_pc->GetOpenWindows(CPC::OPENWINDOW_REFINING) != 0 || m_pc->GetOpenWindows(CPC::OPENWINDOW_NPCEVENT) != 0
		|| m_pc->GetOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) > 0)
	{
		PACKET_ZC_ACK_BANKING packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_BANKING_WITHDRAW;
		packet.result = 3;
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_pc->GetAccountID() != in_Packet.AID)
		return;
	if (m_pc->m_lockCounter != 0)
		return;
	const int amount = in_Packet.amount;
	if (amount <= 0)
		return;
	int money = 0;
	m_pc->GetParameterValue(VAR_MONEY, money);
	if (0x7fffffff - money < in_Packet.amount)
		return;
	if (!m_pc->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpBankingPermit(m_pc))))
	{
		PACKET_ZC_ACK_BANKING packet = { 0 };
		packet.PacketType = HEADER_ZC_ACK_BANKING_WITHDRAW;
		packet.result = 2;
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	N3MessageMgr::GetObj()->Post(CBankingMgr::GetObj()->GetMyID(), N3MSGID(CBankingMgr::OBJECT_KIND, CBankingMgr::MSG_WITHDRAW),
		m_pc->GetAccountID(), amount);
}

// 0x5150d9
// OFFSET: 0x005150D9
// FUNCTION: fn_05965
void CPCPacketHandler::OnBankingCheck(const PACKET_CZ_REQ_BANKING_AID& in_Packet)
{
	if (m_pc->GetAccountID() != in_Packet.AID)
		return;
	const unsigned long eventNo = m_pc->m_eventNo;
	if (eventNo != 0)
	{
		PACKET_ZC_BANKING_CHECK packet = { HEADER_ZC_BANKING_CHECK, 0, 2 };
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	if (!m_pc->SetAsyncMonopolyProcess(std::tr1::shared_ptr<CAsyncMonopolyProcess>(new (std::nothrow) CAmpBankingPermit(m_pc))))
	{
		PACKET_ZC_BANKING_CHECK packet = { HEADER_ZC_BANKING_CHECK, 0, 1 };
		m_pc->ForceSend(sizeof(packet), (char*)&packet);
		return;
	}
	N3MessageMgr::GetObj()->Post(CBankingMgr::GetObj()->GetMyID(), N3MSGID(CBankingMgr::OBJECT_KIND, CBankingMgr::MSG_CHECK),
		m_pc->GetAccountID(), CGVar::GetObj()->GetHSID());
}

// ours: the cases of the target's packet switch (0x50cd60) for these headers; false: another header
bool CPCPacketHandler::DispatchPacketBanking(short in_Header, int in_Length)
{
	PACKET_CZ_REQ_BANKING packet = { 0 };
	switch (in_Header)
	{
	case HEADER_CZ_REQ_BANKING_DEPOSIT:
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnBankingDeposit(packet);
		return true;
	case HEADER_CZ_REQ_BANKING_WITHDRAW:
		m_recvQueue->GetData(sizeof(packet), (char*)&packet);
		OnBankingWithdraw(packet);
		return true;
	case HEADER_CZ_REQ_BANKING_CHECK:
		m_recvQueue->GetData(6, (char*)&packet);
		OnBankingCheck((const PACKET_CZ_REQ_BANKING_AID&)packet);
		return true;
	case HEADER_CZ_REQ_OPEN_BANKING:  // 0x51698c
		m_recvQueue->GetData(6, (char*)&packet);
		if (m_pc->GetAccountID() == packet.AID)
		{
			short reply[2] = { HEADER_ZC_ACK_OPEN_BANKING, 0 };
			m_pc->Send(sizeof(reply), (char*)reply);
		}
		return true;
	case HEADER_CZ_REQ_CLOSE_BANKING:
		m_recvQueue->GetData(6, (char*)&packet);
		OnCZ_REQ_CLOSE_BANKING((const PACKET_CZ_REQ_BANKING_AID&)packet);
		return true;
	}
	return false;
}
