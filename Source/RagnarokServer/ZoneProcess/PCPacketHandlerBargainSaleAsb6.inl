// The client's bargain sale packets (ASB6 only, see CCashBargainSaleMgr.h), ASB6 0x4cdc85-0x4ce1e1. The GM's tool sends the
// first five; its account must be in list 4 of idtable.txt. Included by PCPacketHandler.cpp. Names: Gravity's PDB of 2014-09-17,
// except the two shared structs and the fields.
#pragma pack(push, 1)
struct PACKET_CZ_REQ_CASH_BARGAIN_SALE_ITEM_INFO  // 0x9ac, the item's name follows
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
};
struct PACKET_ZC_ACK_CASH_BARGAIN_SALE_ITEM_INFO  // 0x9ad
{
	short PacketType;
	short result;  // 0 found, 1 not an item of tab 8
	ITEMID ITID;
	int price;
};
struct PACKET_CZ_REQ_APPLY_BARGAIN_SALE_ITEM  // 0x9ae
{
	short PacketType;
	unsigned long AID;
	ITEMID ITID;
	int count;
	int startTime;
	unsigned char hours;
};
struct PACKET_CZ_REQ_REMOVE_BARGAIN_SALE_ITEM  // 0x9b0
{
	short PacketType;
	unsigned long AID;
	ITEMID ITID;
};
struct PACKET_CZ_BARGAIN_SALE_TOOL  // 0x9b4 open, 0x9bc close
{
	short PacketType;
	unsigned long AID;
};
struct PACKET_ZC_ACK_BARGAIN_SALE_TOOL  // 0x9b5 open, 0x9bd close
{
	short PacketType;
};
struct PACKET_ZC_BARGAIN_SALE_RESULT  // 0x9af apply, 0x9b1 remove
{
	short PacketType;
	short result;  // 0 done
};
struct PACKET_CZ_REQ_COUNT_BARGAIN_SALE_ITEM  // 0x9c3
{
	short PacketType;
	unsigned long AID;
	ITEMID ITID;
};
struct PACKET_ZC_ACK_COUNT_BARGAIN_SALE_ITEM  // 0x9c4
{
	short PacketType;
	ITEMID ITID;
	int count;
};
#pragma pack(pop)

namespace
{
const int BARGAIN_SALE_TAB = 8;

}

// OFFSET: 0x00515732
// FUNCTION: fn_05972
void CPCPacketHandler::OnCZ_BARGAIN_SALE_ITEM_INFO(int in_Length, const char* in_pPacket)  // 0x515732
{
	const PACKET_CZ_REQ_CASH_BARGAIN_SALE_ITEM_INFO& in_packet = *reinterpret_cast<const PACKET_CZ_REQ_CASH_BARGAIN_SALE_ITEM_INFO*>(in_pPacket);
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 4) == false)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x671a, 4, timeGetTime());
		return;
	}
	PACKET_ZC_ACK_CASH_BARGAIN_SALE_ITEM_INFO packet = {0};
	packet.PacketType = 0x9ad;
	std::string name;
	name.append(in_pPacket + sizeof(in_packet), in_pPacket + in_packet.PacketLength);
	if (name.empty())
	{
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	const ITEMID ITID = g_itpMgr.GetITID(name.c_str());
	if (0 == ITID)
	{
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	const int price = CSimpleCashShopScript::GetObj()->GetPrice(BARGAIN_SALE_TAB, ITID);
	if (price == -1)
	{
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	packet.result = 0;
	packet.ITID = ITID;
	packet.price = price;
	pc->Send(sizeof(packet), (const char*)&packet);
}

// 0x4cdda0: the answer comes when the DB is done (0x6433c2)
// OFFSET: 0x00514F2C
// FUNCTION: fn_05964
void CPCPacketHandler::OnCZ_BARGAIN_SALE_APPLY(const PACKET_CZ_REQ_APPLY_BARGAIN_SALE_ITEM& in_packet)
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 4) == false)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 26543, 4, timeGetTime());
		return;
	}
	if (NULL == g_itpMgr.GetITP(in_packet.ITID))
		return;
	const int price = CSimpleCashShopScript::GetObj()->GetPrice(BARGAIN_SALE_TAB, in_packet.ITID);
	if (price == -1)
		return;
	const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(in_packet.ITID);
	if (item.first == true)
	{
		PACKET_ZC_BARGAIN_SALE_RESULT packet = {0};
		packet.PacketType = 0x9af;
		packet.result = 2;
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	CBargainSaleItemInsertADBWork* const work = CObjectRecycleMgr<CBargainSaleItemInsertADBWork>::Instance()->Get();
	if (work != NULL)
	{
		const int endTime = in_packet.hours * 3600 + in_packet.startTime;
		work->Init(pc->GetAccountID(), in_packet.ITID, price, in_packet.count, in_packet.startTime, endTime, BARGAIN_SALE_ITEM::STATE_WAIT);
		pc->SetEffective(EFST_NOACTION_WAIT, 9999, pc->GetAccountID(), pc->GetAccountID(), timeGetTime(), 0);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
		{
			pc->ResetEffective(EFST_NOACTION_WAIT, pc->GetAccountID());
			CObjectRecycleMgr<CBargainSaleItemInsertADBWork>::Instance()->Put(work);
		}
	}
}

// 0x4cdf3a. No work object in the pool: the answer is a success.
// OFFSET: 0x00517746
// FUNCTION: fn_06001
void CPCPacketHandler::OnCZ_BARGAIN_SALE_REMOVE(const PACKET_CZ_REQ_REMOVE_BARGAIN_SALE_ITEM& in_packet)
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 4) == false)
	{
		pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 26614, 4, timeGetTime());
		return;
	}
	PACKET_ZC_BARGAIN_SALE_RESULT packet = {0};
	packet.PacketType = 0x9b1;
	if (NULL == g_itpMgr.GetITP(in_packet.ITID))
	{
		packet.result = 1;
		pc->Send(sizeof(packet), (const char*)&packet);
		return;
	}
	CBargainSaleItemDeleteADBWork* const work = CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::Instance()->Get();
	if (work != NULL)
	{
		work->Init(in_packet.ITID);
		if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
		{
			CObjectRecycleMgr<CBargainSaleItemDeleteADBWork>::Instance()->Put(work);
			packet.result = 1;
			pc->Send(sizeof(packet), (const char*)&packet);
			return;
		}
	}
	packet.result = 0;
	pc->Send(sizeof(packet), (const char*)&packet);
	PACKET_ZI_BARGAIN_SALE_ITEM relay = {0};
	relay.PacketType = 0x2abe;
	relay.ITID = in_packet.ITID;
	CCharacterMgr::GetObj()->SendToIServer(sizeof(relay), (const char*)&relay);
}

// 0x4ce064
// OFFSET: 0x00514258
// FUNCTION: fn_05948
void CPCPacketHandler::OnCZ_OPEN_BARGAIN_SALE_TOOL(const PACKET_CZ_BARGAIN_SALE_TOOL& in_packet)
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 4) == false)
		return;
	pc->m_isOpenBargainSaleTool = true;
	PACKET_ZC_ACK_BARGAIN_SALE_TOOL packet;
	packet.PacketType = 0x9b5;
	pc->Send(sizeof(packet), (const char*)&packet);
}

// 0x4ce0db
// OFFSET: 0x00513288
// FUNCTION: fn_05920
void CPCPacketHandler::OnCZ_CLOSE_BARGAIN_SALE_TOOL(const PACKET_CZ_BARGAIN_SALE_TOOL& in_packet)
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (g_zoneScript.CheckAccount(pc->GetAccountName(), pc->GetAccountID(), 4) == false)
		return;
	pc->m_isOpenBargainSaleTool = false;
	PACKET_ZC_ACK_BARGAIN_SALE_TOOL packet;
	packet.PacketType = 0x9bd;
	pc->Send(sizeof(packet), (const char*)&packet);
}

namespace
{
// 0x4ce152: how many are left, for a player with the cash shop open
}

// OFFSET: 0x00515D25
// FUNCTION: fn_05978
void CPCPacketHandler::OnCZ_BARGAIN_SALE_ITEM_COUNT(const PACKET_CZ_REQ_COUNT_BARGAIN_SALE_ITEM& in_packet)
{
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_packet.AID, 0));
	if (pc == NULL)
		return;
	if (pc->m_Open_SeSimpleCashShop == false)
		return;
	if (NULL == g_itpMgr.GetITP(in_packet.ITID))
		return;
	if (CSimpleCashShopScript::GetObj()->GetPrice(BARGAIN_SALE_TAB, in_packet.ITID) == -1)
		return;
	const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(in_packet.ITID);
	if (item.first == false)
		return;
	const BARGAIN_SALE_ITEM saleItem = item.second;
	if (saleItem.state != BARGAIN_SALE_ITEM::STATE_SALE)
		return;
	PACKET_ZC_ACK_COUNT_BARGAIN_SALE_ITEM packet = {0};
	packet.PacketType = 0x9c4;
	packet.ITID = in_packet.ITID;
	packet.count = saleItem.count;
	pc->Send(sizeof(packet), (const char*)&packet);
}

namespace
{
}
