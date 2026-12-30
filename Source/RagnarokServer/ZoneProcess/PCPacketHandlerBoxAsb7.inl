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
struct PACKET_ZC_ACK_LAPINE  // 0xa50 and 0xab7
{
	short PacketType;
	short result;  // 0: done, 1: another window is open, 2: no box, 3: no such item, 4: not identified, 5: not enough of it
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
__forceinline short Box_GetCount(const IVItItem* const in_pItem)
{
	return in_pItem->m_count;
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
}

// ASB7 0x5169bd: may the player have more places? The client then asks again with 0xb16 or closes with 0xb19
// OFFSET: 0x005169BD
// FUNCTION: fn_05992
void CPCPacketHandler::OnAskExtendBodyItemSize(const short&)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x72d1, 4, timeGetTime());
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
	const short extendSize = m_pc->m_pcitemInventoryMgr.GetBodyItemExtendSize();
	if (100 == extendSize)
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
// OFFSET: 0x00516322
// FUNCTION: fn_05986
void CPCPacketHandler::OnCZ_REQ_EXTEND_BODYITEM_SIZE(const short&)
{
	if (m_pc->IsValid() == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x7304, 4, timeGetTime());
		return;
	}
	if (m_pc->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_pc->GetOtherOpenWindows(CPC::OPENWINDOW_EXTEND_BODYITEM) != 0)
	{
		PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE packet = { 0xb17, 2 };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const short extendSize = m_pc->m_pcitemInventoryMgr.GetBodyItemExtendSize();
	if (100 == extendSize)
	{
		PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE packet = { 0xb17, 4 };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const std::vector<int> ticketList = GetExtendTicketList();
	for (std::vector<int>::const_iterator itr = ticketList.begin(); itr != ticketList.end(); ++itr)
	{
		IVItItem* const ticket = m_pc->m_pcitemInventoryMgr.SearchItemByID(BODY, *itr);
		if (ticket == NULL)
			continue;
		if (m_pc->ConsumeItem(*itr, 1, ticket, 0) == 0)
		{
			PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE packet = { 0xb17, 1 };
			m_pc->Send(sizeof(packet), (char*)&packet);
			return;
		}
		CAdvancedDBLogMgr::GetObj()->AddItemLog(ITEMLOG_USEITEM, m_pc, NULL, ticket, 0, 1, 0, 0, "", 0);
		break;
	}
	if (!m_pc->m_pcitemInventoryMgr.SetExtendBodyItemSize(m_pc->m_pcitemInventoryMgr.GetBodyItemExtendSize() + 10))
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x732e, 4, timeGetTime());
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x732f,
			"OnCZ_REQ_EXTEND_BODYITEM_SIZE::SetExtendBodyItemSize (GID=%d), %d", m_pc->GetCharacterID(),
			m_pc->m_pcitemInventoryMgr.GetBodyItemExtendSize() + 10);
		return;
	}
	m_pc->SaveExtendInfo();
	{
		PACKET_ZC_FINAL_EXTEND_BODYITEM_SIZE packet = { 0xb17, 0 };
		m_pc->Send(sizeof(packet), (char*)&packet);
	}
	{
		PACKET_ZC_EXTEND_BODYITEM_SIZE packet = { 0 };
		packet.PacketType = 0xb18;
		packet.size = m_pc->m_pcitemInventoryMgr.GetBodyItemExtendSize();
		m_pc->Send(sizeof(packet), (char*)&packet);
	}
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
	const RANDOM_COMBINE_ITEM* check = (const RANDOM_COMBINE_ITEM*)(in_pPacket + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	const RANDOM_COMBINE_ITEM* consume = check;
	const int count = itemsLength / (int)sizeof(RANDOM_COMBINE_ITEM);
	if (count == 0)
	{
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6d32, 4, timeGetTime());
		return;
	}
	const int boxITID = ((const PACKET_CZ_REQ_RANDOM_COMBINE_ITEM*)in_pPacket)->boxITID;
	PACKET_ZC_ACK_LAPINE result = { 0xa50, 0 };

	if (m_pc->GetOtherOpenWindows(CPC::OPENWINDOW_LAPINEBOX) != 0)
	{
		result.result = 1;
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	IVItItem* const box = m_pc->m_pcitemInventoryMgr.SearchItemByID(BODY, boxITID);
	if (box == NULL)
	{
		result.result = 2;
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	if (count != (int)CLapineDdukddakBoxMgr::GetObj()->GetNeedCount(boxITID))
	{
		result.result = 8;
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	for (int i = 0; i < count; ++i, ++check)
	{
		const unsigned short index = check->index;
		const unsigned short itemCount = check->count;
		IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(BODY, index);
		if (item == NULL || item->GetCount() <= 0)
		{
			result.result = 3;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
		const int error = CLapineDdukddakBoxMgr::GetObj()->CheckSourceItem(boxITID, item->m_ID, itemCount);
		if (error != 0)
		{
			result.result = (short)error;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
		if (!item->m_isIdentified)
		{
			result.result = 4;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
		if (item->GetCount() < itemCount)
		{
			result.result = 5;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
		const unsigned short needRefine = CLapineDdukddakBoxMgr::GetObj()->GetNeedRefine(boxITID);
		if (needRefine != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && needRefine > item->GetRefiningLevel())
		{
			result.result = 9;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
	}
	const int maxItemSize = m_pc->GetBodyMaxItemSize();
	if (maxItemSize <= m_pc->m_pcitemInventoryMgr.GetBodyItemSize())
	{
		PACKET_ZC_MSG_COLOR_ASB7 packet = { 0x9cd, 0x624, 0xff };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const int maxWeight = m_pc->GetBodyMaxItemWeight() > 1 ? m_pc->GetBodyMaxItemWeight() : 1;
	if (m_pc->m_pcitemInventoryMgr.GetBodyItemWeight() * 100 / maxWeight >= MAX_WEIGHT_PERCENT)
	{
		PACKET_ZC_MSG_COLOR_ASB7 packet = { 0x9cd, 0xb68, 0xff };
		m_pc->Send(sizeof(packet), (char*)&packet);
		return;
	}
	const std::tuple<int, short, unsigned short> pick = CLapineDdukddakBoxMgr::GetObj()->PickResult(boxITID);
	const int pickCount = std::get<1>(pick);
	const int pickITID = std::get<0>(pick);
	const unsigned short pickRefine = std::get<2>(pick);
	if (pickITID == 0)
	{
		result.result = 10;
		m_pc->Send(sizeof(result), (char*)&result);
		return;
	}
	{
		std::vector<CImitationInventory::lcItem> list;
		CImitationInventory::lcItem item = { 0 };
		item.ITID = pickITID;
		item.Count = pickCount;
		const int itemType = g_itpMgr.GetInventoryItemType(pickITID);
		if (itemType == 3 || itemType == 8)
			item.UniqueID = CUIDGenerator::GetObj()->Get();
		list.push_back(item);
		const int maxCount = m_pc->m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
		switch (CImitationInventory(m_pc->m_pcitemInventoryMgr, m_pc->GetBodyMaxItemWeight(), maxCount, list).GetResult())
		{
		case CImitationInventory::RESULT_OK:
			break;
		case CImitationInventory::RESULT_WEIGHT:
			Box_SendMsg(m_pc, 0xa4e);
		case CImitationInventory::RESULT_PLACE:
		case CImitationInventory::RESULT_RUNE_COUNT:
		case CImitationInventory::RESULT_COUNT:
			Box_SendMsg(m_pc, 0xa4d);
		default:
			return;
		}
	}

	for (int i = 0; i < count; ++i, ++consume)
	{
		const unsigned short index = consume->index;
		const unsigned short itemCount = consume->count;
		IVItItem* const item = m_pc->m_pcitemInventoryMgr.SearchItem(BODY, index);
		if (item == NULL)
		{
			result.result = 3;
			m_pc->Send(sizeof(result), (char*)&result);
			return;
		}
		m_pc->ConsumeItem(0, itemCount, item, 8);
	}
	m_pc->ConsumeItem(0, 1, box, 0);

	CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(pickITID, 1);
	if (newItem.get() == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e41,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM AllocInventoryItem error AID=%d GID=%d ITID=%d", m_pc->GetAccountID(),
			m_pc->GetCharacterID(), pickITID);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e42, 4, timeGetTime());
		return;
	}
	const int newType = newItem->GetType();
	if (newType == 3 || newType == 8)
		newItem->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	newItem->m_isIdentified = true;
	newItem->m_count = pickCount;
	IVItItem* const added = m_pc->m_pcitemInventoryMgr.Add(newItem, 0, 0, 0, 0);
	if (added == NULL)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e68,
			"OnCZ_REQ_RANDOM_COMBINE_ITEM m_pcitemInventoryMgr.Add error AID=%d GID=%d ITID=%d", m_pc->GetAccountID(),
			m_pc->GetCharacterID(), pickITID);
		m_pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pcpackethandler.cpp", 0x6e69, 4, timeGetTime());
		return;
	}
	if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		if (pickRefine != 0)
			((IVItEquipItem*)added)->m_refiningLevel = (unsigned char)pickRefine;
		const std::string group = CLapineDdukddakBoxMgr::GetObj()->GetOptionGroup(boxITID);
		if (group.size() > 0)
		{
			const CItemRandomOptMgr::lcItemOption option = CItemRandomOptMgr::GetObj()->MakeItemOption(group);
			if (option.m_bOK == true)
				added->SetRandomOption(option.m_Option);
		}
	}
	m_pc->m_pcitemInventoryMgr.NotifyAckAddItemToBody(PICKUP_SUCCEED, newItem);
	m_pc->m_pcitemInventoryMgr.RefreshItemWeight();
	CLogDBWorkPtr itemLogWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(itemLogWork.get());
	if (itemLogDB != NULL && itemLogDB->SetItemLog(0x3a, m_pc, NULL, added, 0, added->GetCount(), 0, 0, "", 0))
		CAdvancedDBLogMgr::GetObj()->Request(itemLogWork);
	m_pc->Send(sizeof(result), (char*)&result);
}

// 0x50c823, name ours: "rndcbn box item count item count ..." opens a lapine box without its window
// OFFSET: 0x0050C823
// FUNCTION: fn_05869
bool CPCPacketHandler::GM_RandomCombineItem(CPC* const in_pPC, const char* const in_command)
{
	if (!g_zoneScript.CheckAccount(in_pPC->GetAccountName(), in_pPC->GetAccountID(), 4))
		return false;
	const std::string command = in_command;
	std::istringstream stream(command);
	std::vector<std::string> words;
	std::copy(std::istream_iterator<std::string>(stream), std::istream_iterator<std::string>(), std::back_inserter(words));
	std::vector<std::string>::const_iterator word = words.begin();
	if (words.end() == word || strstr(word->c_str(), "rndcbn") == NULL)
		return false;
	++word;
	if (words.end() == word)
		return false;
	const int boxITID = g_itpMgr.GetITID(word->c_str());
	if (boxITID == 0)
		return false;
	++word;
	if (words.end() == word)
		return false;
	char buffer[1024];
	PACKET_CZ_REQ_RANDOM_COMBINE_ITEM* const packet = (PACKET_CZ_REQ_RANDOM_COMBINE_ITEM*)buffer;
	memset(buffer + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM), 0, sizeof(buffer) - sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	packet->boxITID = boxITID;
	packet->PacketType = 0xa4f;
	packet->PacketLength = sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM);
	RANDOM_COMBINE_ITEM* item = (RANDOM_COMBINE_ITEM*)(buffer + sizeof(PACKET_CZ_REQ_RANDOM_COMBINE_ITEM));
	do
	{
		{
			const std::string name = *word;
			const int itemID = g_itpMgr.GetITID(word->c_str());
			if (itemID == 0)
				return false;
			++word;
			size_t index;
			const unsigned short count = (unsigned short)std::stoi(word->c_str(), &index);
			if (1 > count)
				return false;
			const RANDOM_COMBINE_ITEM source = { (unsigned short)itemID, count };
			memcpy_s(item, sizeof(*item), &source, sizeof(source));
		}
		++word;
		++item;
		packet->PacketLength += sizeof(RANDOM_COMBINE_ITEM);
	} while (word != words.end());
	OnReqRandomCombineItem(packet->PacketLength, buffer);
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
				m_pc->OnCZ_REQ_RANDOM_COMBINE_ITEM(in_Length, &buffer[0]);
			else
				m_pc->OnLapineUpgrade(in_Length, &buffer[0]);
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
