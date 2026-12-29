// The packets of the lapine boxes (0xa4f, 0xa70, 0xab5, 0xab6) and of the bought inventory places (0xb14-0xb19). ASB7;
// included by PCPacketHandler.cpp behind AEGIS_ASB7. Function names are ours but for the two that the log texts give. The
// lapine functions are CPC's in the exe (pc.cpp).
#include "CImitationInventory.h"
#include "ItemRandomOption/CItemRandomOptMgr.h"
#include "LapineBox/CLapineBoxMgr.h"
#include <iterator>
#include <sstream>

namespace
{
#pragma pack(push, 1)
struct PACKET_CZ_REQ_RANDOM_COMBINE_ITEM  // 0xa4f, the items follow
{
	short PacketType;
	short PacketLength;
	int boxITID;
};
struct RANDOM_COMBINE_ITEM
{
	unsigned short index;
	unsigned short count;
};
struct PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM  // 0xab6
{
	short PacketType;
	int boxITID;
	unsigned short index;
};
struct PACKET_ZC_ACK_LAPINE  // 0xa50 and 0xab7
{
	short PacketType;
	short result;  // 0: done, 1: another window is open, 2: no box, 3: no such item, 4: not identified, 5: not enough of it
};
struct PACKET_ZC_RANDOM_UPGRADE_ITEM  // 0xab9: the item after it, 47 bytes
{
	short PacketType;
	unsigned short index;
	short refiningLevel;
	EQUIPSLOTINFO slot;
	ITEM_RANDOM_OPTION randomOption[MAX_ITEM_RANDOM_OPTION];
};
struct PACKET_ZC_ACK_EXTEND_BODYITEM_SIZE  // 0xb15
{
	short PacketType;
	char result;  // 0: may, 2: another window is open, 3: no ticket, 4: no more places
	int ITID;
};
struct PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE  // 0xb17
{
	short PacketType;
	char result;  // 0: done, 1: failed, 2 and 4 as above
};
struct PACKET_ZC_EXTEND_BODYITEM_SIZE  // 0xb18
{
	short PacketType;
	short size;
};
#pragma pack(pop)

const int MAX_WEIGHT_PERCENT = 80;
std::vector<int> GetExtendTicketList()  // 0x511862, name ours
{
	std::vector<int> list;
	list.push_back(25791);
	list.push_back(25792);
	list.push_back(25793);
	return list;
}

// INLINED
__forceinline void Box_SendMsg(CPC* const in_pPC, const int in_MsgID)
{
	PACKET_ZC_MSG_COLOR_ASB7 packet = { 0x9cd, (short)in_MsgID, 0xff };
	in_pPC->Send(sizeof(packet), (char*)&packet);
}

// INLINED
__forceinline void Box_SendResult(CPC* const in_pPC, const short in_Header, const short in_Result)
{
	PACKET_ZC_ACK_LAPINE packet = { in_Header, in_Result };
	in_pPC->Send(sizeof(packet), (char*)&packet);
}

// INLINED
__forceinline bool Box_IsTooHeavy(CPC* const in_pPC)
{
	const int maxWeight = in_pPC->GetBodyMaxItemWeight() > 1 ? in_pPC->GetBodyMaxItemWeight() : 1;
	return in_pPC->GetBodyItemWeight() * 100 / maxWeight >= MAX_WEIGHT_PERCENT;
}

// INLINED
__forceinline bool Box_HasUniqueID(const int in_ITID)
{
	const int type = g_itpMgr.GetInventoryItemType(in_ITID);
	return type == 3 || type == 8;
}

// false: the item would not go into the inventory, the player was told

// INLINED
__forceinline bool Box_CanHave(CPC* const in_pPC, const int in_ITID, const int in_Count)
{
	const CImitationInventory::lcItem item = { in_ITID, in_Count, Box_HasUniqueID(in_ITID) ? CUIDGenerator::GetObj()->Get() : 0,
		0, 0 };
	std::vector<CImitationInventory::lcItem> items;
	items.push_back(item);
	switch (CImitationInventory(in_pPC->m_pcitemInventoryMgr, in_pPC->GetBodyMaxItemWeight(),
		in_pPC->m_pcitemInventoryMgr.m_BodyItemExtendSize + 100, items).GetResult())
	{
	case CImitationInventory::RESULT_OK:
		return true;
	case CImitationInventory::RESULT_WEIGHT:
		Box_SendMsg(in_pPC, 0xa4e);  // no break in the exe
	case CImitationInventory::RESULT_PLACE:
	case CImitationInventory::RESULT_RUNE_COUNT:
	case CImitationInventory::RESULT_COUNT:
		Box_SendMsg(in_pPC, 0xa4d);
	}
	return false;
}

// a new item for the player; NULL: it did not go into the inventory (in_line: the target's)
CARItemPtr Box_AddItem(CPC* const in_pPC, const int in_ITID, const int in_Count, const int in_IsForced,
	const int in_line, IVItItem*& out_pAdded)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, (short)in_Count);
	if (item.get() == NULL)
		return CARItemPtr(NULL);
	item->m_isIdentified = true;
	if (Box_HasUniqueID(in_ITID))
		item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	out_pAdded = in_pPC->m_pcitemInventoryMgr.Add(item, 0, 0, 0, in_IsForced);
	if (out_pAdded == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("PC.cpp", in_line,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM m_pcitemInventoryMgr.Add error AID=%d GID=%d ITID=%d", in_pPC->GetAccountID(),
			in_pPC->GetCharacterID(), in_ITID);
		in_pPC->AddErrorCnt("PC.cpp", in_line + 1, 4, timeGetTime());
	}
	return item;
}
}

// ASB7 0x492060
void CPCPacketHandler::OnCZ_REQ_RANDOM_COMBINE_ITEM(const char* const in_pPacket, const int in_Length)
{
	const int itemsLength = in_Length - (int)sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM);
	if (itemsLength % (int)sizeof(RANDOM_COMBINE_ITEM) != 0)
	{
		m_pc->AddErrorCnt("PC.cpp", 0x8d23, 4, timeGetTime());
		return;
	}
	const int count = itemsLength / (int)sizeof(RANDOM_COMBINE_ITEM);
	if (count <= 0)  // the exe asks for 0 only
	{
		m_pc->AddErrorCnt("PC.cpp", 0x8d2e, 4, timeGetTime());
		return;
	}
	const int boxITID = ((const PACKET_CZ_REQ_RANDOM_COMBINE_ITEM*)in_pPacket)->boxITID;
	const RANDOM_COMBINE_ITEM* const items = (const RANDOM_COMBINE_ITEM*)(in_pPacket + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	CPCItemInventoryMgr& inventory = m_pc->m_pcitemInventoryMgr;
	CLapineDdukddakBoxMgr* const boxMgr = CLapineDdukddakBoxMgr::GetObj();
	const short HEADER = 0xa50;

	if (m_pc->GetOtherOpenWindows(CPC::OPENWINDOW_LAPINEBOX) != 0)
		return Box_SendResult(m_pc, HEADER, 1);
	IVItItem* const box = inventory.SearchItemByID(BODY, boxITID);
	if (box == NULL)
		return Box_SendResult(m_pc, HEADER, 2);
	if (count != (int)boxMgr->GetNeedCount(boxITID))
		return Box_SendResult(m_pc, HEADER, 8);
	for (int i = 0; i < count; ++i)
	{
		IVItItem* const item = inventory.SearchItem(BODY, items[i].index);
		if (item == NULL || item->m_count <= 0)
			return Box_SendResult(m_pc, HEADER, 3);
		const int error = boxMgr->CheckSourceItem(boxITID, item->m_ID, items[i].count);
		if (error != 0)
			return Box_SendResult(m_pc, HEADER, (short)error);
		if (!item->m_isIdentified)
			return Box_SendResult(m_pc, HEADER, 4);
		if (item->m_count < items[i].count || inventory.IsSwapEquipItem(items[i].index, true))
			return Box_SendResult(m_pc, HEADER, 5);
		const unsigned short needRefine = boxMgr->GetNeedRefine(boxITID);
		if (needRefine != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && needRefine > item->GetRefiningLevel())
			return Box_SendResult(m_pc, HEADER, 9);
	}
	if (100 + inventory.m_BodyItemExtendSize
		<= inventory.m_equipedItem.GetSize() + inventory.m_exchangeItem.GetSize() + inventory.m_bodyItem.GetSize())
		return Box_SendMsg(m_pc, 0x624);
	if (Box_IsTooHeavy(m_pc))
		return Box_SendMsg(m_pc, 0xb68);
	const CLapineDdukddakBoxMgr::lcPick pick = boxMgr->PickResult(boxITID);
	if (pick.m_ITID == 0)
		return Box_SendResult(m_pc, HEADER, 10);
	if (!Box_CanHave(m_pc, pick.m_ITID, (short)pick.m_Count))
		return;

	for (int i = 0; i < count; ++i)
	{
		IVItItem* const item = inventory.SearchItem(BODY, items[i].index);
		if (item == NULL)
			return Box_SendResult(m_pc, HEADER, 3);
		m_pc->ConsumeItem(0, items[i].count, item, 8);
		AEGIS_ADDITEMLOG(0x3b, m_pc, NULL, item, 0, items[i].count, 0, "", 0);
	}
	m_pc->ConsumeItem(0, 1, box, 0);
	AEGIS_ADDITEMLOG(0x3b, m_pc, NULL, box, 0, 1, 0, "", 0);

	IVItItem* added = NULL;
	const CARItemPtr newItem = Box_AddItem(m_pc, pick.m_ITID, pick.m_Count, 0, 0x8e5a, added);
	if (added == NULL)
		return;
	if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		if (pick.m_Refine != 0)
			((IVItEquipItem*)added)->m_refiningLevel = (unsigned char)pick.m_Refine;
		const std::string group = boxMgr->GetOptionGroup(boxITID);
		if (!group.empty())
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(group);
			if (option.m_bOK)
				added->SetRandomOption(option.m_Option);
		}
	}
	inventory.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);  // an equipment item is added itself, a stack gets the count
	inventory.RefreshItemWeight();
	AEGIS_ADDITEMLOG(0x3a, m_pc, NULL, added, 0, added->m_count, 0, "", 0);
	Box_SendResult(m_pc, HEADER, 0);
}

// ASB7 0x49284e
void CPCPacketHandler::OnLapineUpgrade(const char* const in_pPacket)
{
	const PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM& in_Packet = *(const PACKET_CZ_REQ_RANDOM_UPGRADE_ITEM*)in_pPacket;
	const int boxITID = in_Packet.boxITID;
	CPCItemInventoryMgr& inventory = m_pc->m_pcitemInventoryMgr;
	CLapineUpgradeBoxMgr* const boxMgr = CLapineUpgradeBoxMgr::GetObj();
	const short HEADER = 0xab7;

	if (m_pc->GetOtherOpenWindows(0x80000) != 0)
		return Box_SendResult(m_pc, HEADER, 1);
	if (Box_IsTooHeavy(m_pc))
		return Box_SendMsg(m_pc, 0xb68);
	IVItItem* const box = inventory.SearchItemByID(BODY, boxITID);
	if (box == NULL)
		return Box_SendResult(m_pc, HEADER, 2);
	IVItItem* const item = inventory.SearchItem(BODY, in_Packet.index);
	if (item == NULL)
		return Box_SendResult(m_pc, HEADER, 3);
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return Box_SendResult(m_pc, HEADER, 5);
	if (item->GetRefiningLevel() < boxMgr->GetNeedRefine(boxITID))
		return Box_SendResult(m_pc, HEADER, 8);
	int optionCount = 0;
	for (int i = 0; i < MAX_ITEM_RANDOM_OPTION; ++i)
		if (item->m_randomOption[i].index != 0)
			++optionCount;
	if (optionCount < boxMgr->GetNeedOptionCount(boxITID))
		return Box_SendResult(m_pc, HEADER, 9);
	if (boxMgr->IsNoCard(boxITID))  // nothing in the places behind the item's own slots
	{
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL)
			return Box_SendResult(m_pc, HEADER, 12);
		for (int i = 3; i >= itp->GetMaxSlot() && i >= 0; --i)
			if (item->m_slotInfo.info[i] != 0)
				return Box_SendResult(m_pc, HEADER, 12);
	}

	const bool isSuccess = boxMgr->IsSuccess(boxITID);
	CLapineUpgradeBoxMgr::lcFailurePick failure = { 0, 0 };
	if (isSuccess)
	{
		PACKET_ZC_RANDOM_UPGRADE_ITEM packet = { 0xab9, in_Packet.index };
		static_assert(sizeof(packet) == 47, "0xab9");
		const std::pair<int, std::string> pick = boxMgr->PickSuccess(boxITID);
		if (pick.first > -1)
			((IVItEquipItem*)item)->m_refiningLevel = (unsigned char)pick.first;
		packet.refiningLevel = item->GetRefiningLevel();
		packet.slot = item->m_slotInfo;
		AEGIS_ADDITEMLOG(0x3f, m_pc, NULL, item, 0, 1, 0, "", 0);
		bool isOptionSent = true;
		if (!pick.second.empty())
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(pick.second);
			if (option.m_bOK)
				item->SetRandomOption(option.m_Option);
			else
				isOptionSent = false;  // the packet has none then, as in the exe; the item keeps its own
		}
		if (isOptionSent)
			memcpy(packet.randomOption, item->m_randomOption, sizeof(packet.randomOption));
		AEGIS_ADDITEMLOG(0x40, m_pc, NULL, item, 0, 1, 0, "", 0);
		m_pc->Send(sizeof(packet), (char*)&packet);
	}
	else
	{
		failure = boxMgr->PickFailure(boxITID);
		if (failure.m_ITID == 0)
			return Box_SendResult(m_pc, HEADER, 10);
		Box_CanHave(m_pc, failure.m_ITID, failure.m_Count);  // only told: the exe goes on
	}

	m_pc->ConsumeItem(0, 1, box, 0);
	AEGIS_ADDITEMLOG(2, m_pc, NULL, box, 0, 1, 0, "", 0);
	if (!isSuccess)
	{
		m_pc->ConsumeItem(0, 1, item, 10);
		AEGIS_ADDITEMLOG(0x3f, m_pc, NULL, item, 0, 1, 0, "", 0);
		IVItItem* added = NULL;
		const CARItemPtr newItem = Box_AddItem(m_pc, failure.m_ITID, failure.m_Count, 1, 0x8fd2, added);
		if (added == NULL)
			return;
		inventory.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);
	}
	Box_SendResult(m_pc, HEADER, 0);
	inventory.RefreshItemWeight();
}

// ASB7 0x5169bd: may the player have more places? The client then asks again with 0xb16 or closes with 0xb19
void CPCPacketHandler::OnAskExtendBodyItemSize(const short&)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("PCPacketHandler.cpp", 0x72d1, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetOtherOpenWindows(0) != 0)
	{
		PACKET_ZC_ACK_EXTEND_BODYITEM_SIZE packet = { 0xb15, 2, 0 };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (m_pc->m_pcitemInventoryMgr.m_BodyItemExtendSize == 100)
	{
		PACKET_ZC_ACK_EXTEND_BODYITEM_SIZE packet = { 0xb15, 4, 0 };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const std::vector<int> ticketList = GetExtendTicketList();
	const std::vector<int>::const_iterator ticket = std::find_if(ticketList.begin(), ticketList.end(), [this](const int in_ITID)
	{
		return m_pc->m_pcitemInventoryMgr.SearchItemByID(BODY, in_ITID) != NULL;
	});
	if (ticket != ticketList.end())
	{
		PACKET_ZC_ACK_EXTEND_BODYITEM_SIZE packet = { 0xb15, 0, *ticket };
		m_pc->Send(sizeof(packet), (char*)&packet);
		m_pc->m_openWindows |= CPC::OPENWINDOW_EXTEND_BODYITEM;
	}
	else
	{
		PACKET_ZC_ACK_EXTEND_BODYITEM_SIZE packet = { 0xb15, 3, 0 };
		m_pc->Send(sizeof(packet), (char*)&packet);
	}
}

// ASB7 0x516322
void CPCPacketHandler::OnCZ_REQ_EXTEND_BODYITEM_SIZE(const short&)
{
	if (m_pc->m_isValid == 0)
	{
		m_pc->AddErrorCnt("PCPacketHandler.cpp", 0x7304, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE packet = { 0xb17 };
	CPCItemInventoryMgr& inventory = m_pc->m_pcitemInventoryMgr;
	if (m_pc->GetOtherOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) != 0)
	{
		packet.result = 2;
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (inventory.m_BodyItemExtendSize == 100)
	{
		packet.result = 4;
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	// as in the exe, a player without a ticket gets the places as well: only 0x5169bd asks for one
	const std::vector<int> ticketList = GetExtendTicketList();
	for (std::vector<int>::const_iterator itr = ticketList.begin(); itr != ticketList.end(); ++itr)
	{
		IVItItem* const ticket = inventory.SearchItemByID(BODY, *itr);
		if (ticket == NULL)
			continue;
		if (m_pc->ConsumeItem(*itr, 1, ticket, 0) == 0)
		{
			packet.result = 1;
			m_pc->Send(sizeof(packet), (char*)&packet);
			return;
		}
		CAdvancedDBLogMgr::GetObj()->AddItemLog(ITEMLOG_USEITEM, m_pc, NULL, ticket, 0, 1, 0, 0, "", 0);
		break;
	}
	const int size = inventory.m_BodyItemExtendSize + 10;
	if (!inventory.SetExtendBodyItemSize((short)size))
	{
		m_pc->AddErrorCnt("PCPacketHandler.cpp", 0x732e, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("PCPacketHandler.cpp", 0x732f,
			"OnCZ_REQ_EXTEND_BODYITEM_SIZE::SetExtendBodyItemSize (GID=%d), %d", m_pc->GetCharacterID(), size);
		return;
	}
	m_pc->SaveExtendInfo();
	packet.result = 0;
	m_pc->Send(sizeof(packet), (char*)&packet);
	PACKET_ZC_EXTEND_BODYITEM_SIZE extend = { 0xb18, inventory.m_BodyItemExtendSize };
	m_pc->Send(sizeof(extend), (char*)&extend);
	m_pc->m_openWindows &= ~CPC::OPENWINDOW_EXTEND_BODYITEM;
}

// ASB7 0x516f8b: a second copy of the packet's function that only the GM command below calls (name ours). It does not look at
// the swap equipment and writes no item log for what it takes
// OFFSET: 0x00516F8B
// FUNCTION: fn_05997
void CPCPacketHandler::OnReqRandomCombineItem(const int in_Length, const char* const in_pPacket)
{
	const int itemsLength = in_Length - (int)sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM);
	if (itemsLength % (int)sizeof(RANDOM_COMBINE_ITEM) != 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6d27, 4, timeGetTime());
		return;
	}
	const int count = itemsLength / (int)sizeof(RANDOM_COMBINE_ITEM);
	if (count == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6d32, 4, timeGetTime());
		return;
	}
	const int boxITID = ((const PACKET_CZ_REQ_RANDOM_COMBINE_ITEM*)in_pPacket)->boxITID;
	const RANDOM_COMBINE_ITEM* const items = (const RANDOM_COMBINE_ITEM*)(in_pPacket + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	const short HEADER = 0xa50;

	if (m_pc->GetOtherOpenWindows(CPC::OPENWINDOW_LAPINEBOX) != 0)
		return Box_SendResult(m_pc, HEADER, 1);
	IVItItem* const box = m_pc->m_pcitemInventoryMgr.SearchItemByID(BODY, boxITID);
	if (box == NULL)
		return Box_SendResult(m_pc, HEADER, 2);
	if (count != (int)CLapineDdukddakBoxMgr::GetObj()->GetNeedCount(boxITID))
		return Box_SendResult(m_pc, HEADER, 8);
	for (int i = 0; i < count; ++i)
	{
		IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(BODY, items[i].index);
		if (item == NULL || item->m_count <= 0)
			return Box_SendResult(m_pc, HEADER, 3);
		const int error = CLapineDdukddakBoxMgr::GetObj()->CheckSourceItem(boxITID, item->m_ID, items[i].count);
		if (error != 0)
			return Box_SendResult(m_pc, HEADER, (short)error);
		if (!item->m_isIdentified)
			return Box_SendResult(m_pc, HEADER, 4);
		if (item->m_count < items[i].count)
			return Box_SendResult(m_pc, HEADER, 5);
		const unsigned short needRefine = CLapineDdukddakBoxMgr::GetObj()->GetNeedRefine(boxITID);
		if (needRefine != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && needRefine > item->GetRefiningLevel())
			return Box_SendResult(m_pc, HEADER, 9);
	}
	if ((short)(100 + m_pc->m_pcitemInventoryMgr.m_BodyItemExtendSize) <= m_pc->m_pcitemInventoryMgr.GetBodyItemSize())
		return Box_SendMsg(m_pc, 0x624);
	if (Box_IsTooHeavy(m_pc))
		return Box_SendMsg(m_pc, 0xb68);
	const CLapineDdukddakBoxMgr::lcPick pick = CLapineDdukddakBoxMgr::GetObj()->PickResult(boxITID);
	if (pick.m_ITID == 0)
		return Box_SendResult(m_pc, HEADER, 10);
	if (!Box_CanHave(m_pc, pick.m_ITID, (short)pick.m_Count))
		return;

	for (int i = 0; i < count; ++i)
	{
		IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(BODY, items[i].index);
		if (item == NULL)
			return Box_SendResult(m_pc, HEADER, 3);
		m_pc->ConsumeItem(0, items[i].count, item, 8);
	}
	m_pc->ConsumeItem(0, 1, box, 0);

	CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(pick.m_ITID, 1);
	if (newItem.get() == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e41,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM AllocInventoryItem error AID=%d GID=%d ITID=%d", m_pc->GetAccountID(),
			m_pc->GetCharacterID(), pick.m_ITID);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e42, 4, timeGetTime());
		return;
	}
	if (newItem->GetType() == 3 || newItem->GetType() == 8)
		newItem->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	newItem->m_isIdentified = true;
	newItem->m_count = (short)pick.m_Count;
	IVItItem* const added = m_pc->m_pcitemInventoryMgr.Add(newItem, 0, 0, 0, 0);
	if (added == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e68,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM m_pcitemInventoryMgr.Add error AID=%d GID=%d ITID=%d", m_pc->GetAccountID(),
			m_pc->GetCharacterID(), pick.m_ITID);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e69, 4, timeGetTime());
		return;
	}
	if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		if (pick.m_Refine != 0)
			((IVItEquipItem*)added)->m_refiningLevel = (unsigned char)pick.m_Refine;
		const std::string group = CLapineDdukddakBoxMgr::GetObj()->GetOptionGroup(boxITID);
		if (!group.empty())
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(group);
			if (option.m_bOK == true)
				added->SetRandomOption(option.m_Option);
		}
	}
	m_pc->m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);
	m_pc->m_pcitemInventoryMgr.RefreshItemWeight();
	AEGIS_ADDITEMLOG(0x3a, m_pc, NULL, added, 0, added->m_count, 0, "", 0);
	Box_SendResult(m_pc, HEADER, 0);
}

// 0x50c823, name ours: "rndcbn box item count item count ..." opens a lapine box without its window
// OFFSET: 0x0050C823
// FUNCTION: fn_05869
bool CPCPacketHandler::GM_RandomCombineItem(CPC* const in_pPC, const char* const in_command)
{
	if (!g_zoneScript.CheckAccount((in_pPC)->GetAccountName(), (in_pPC)->GetAccountID(), 4))
		return false;
	std::istringstream stream((std::string(in_command)));
	const std::vector<std::string> words((std::istream_iterator<std::string>(stream)), std::istream_iterator<std::string>());
	std::vector<std::string>::const_iterator word = words.begin();
	if (word == words.end() || strstr(word->c_str(), "rndcbn") == NULL)
		return false;
	if (++word == words.end())
		return false;
	const int boxITID = g_itpMgr.GetITID(word->c_str());
	if (boxITID == 0)
		return false;
	if (++word == words.end())
		return false;
	struct
	{
		PACKET_CZ_REQ_RANDOM_COMBINE_ITEM head;
		RANDOM_COMBINE_ITEM item[254];
	} packet;
	memset(packet.item, 0, sizeof(packet.item));
	packet.head.boxITID = boxITID;
	packet.head.PacketType = 0xa4f;
	packet.head.PacketLength = sizeof(packet.head);
	for (int i = 0; word != words.end(); ++i)
	{
		const std::string name = *word;
		const int itemID = g_itpMgr.GetITID(word->c_str());
		if (itemID == 0)
			return false;
		++word;
		const unsigned short count = (unsigned short)std::stoi(word->c_str());
		if (count < 1)
			return false;
		const RANDOM_COMBINE_ITEM item = { (unsigned short)itemID, count };
		memcpy_s(&packet.item[i], sizeof(packet.item[i]), &item, sizeof(item));
		packet.head.PacketLength += sizeof(RANDOM_COMBINE_ITEM);
		++word;
	}
	OnReqRandomCombineItem(packet.head.PacketLength, (const char*)&packet);
	return true;
}

// ours: the cases of the target's packet switch (0x50cd60) for these headers; false: another header
bool CPCPacketHandler::DispatchPacketBox(short in_Header, int in_Length)
{
	switch (in_Header)
	{
	case 0xa4f:  // 0x50fc4a
	case 0xab6:  // 0x5101e6
		{
			std::vector<char> buffer(in_Length < 8 ? 8 : in_Length);
			m_recvQueue->GetData(in_Length, &buffer[0]);
			if (in_Header == 0xa4f)
				OnCZ_REQ_RANDOM_COMBINE_ITEM(&buffer[0], in_Length);
			else
				OnLapineUpgrade(&buffer[0]);
		}
		return true;
	}
	if (in_Header != 0xa70 && in_Header != 0xab5 && in_Header != 0xb14 && in_Header != 0xb16 && in_Header != 0xb19)
		return false;
	short PacketType;
	m_recvQueue->GetData(sizeof(PacketType), (char*)&PacketType);
	switch (in_Header)
	{
	case 0xa70: m_pc->m_isLapineBoxOpen = false; break;  // 0x50fc75
	case 0xab5: m_pc->m_isLapineUpgradeOpen = false; break;  // 0x50fca2
	case 0xb14: OnAskExtendBodyItemSize(PacketType); break;
	case 0xb16: OnCZ_REQ_EXTEND_BODYITEM_SIZE(PacketType); break;
	case 0xb19: OnCloseExtendBodyItemSize(PacketType); break;
	}
	return true;
}
