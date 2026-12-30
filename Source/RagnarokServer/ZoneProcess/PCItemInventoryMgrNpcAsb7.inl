// ASB7 only (AEGIS_ASB7): buying from a script NPC's market, and the script commands separateCard and mergeCard. Read
// from the ASB7 exe; the address is in front of each function, the names are ours. Included in PCItemInventoryMgr.cpp.

#pragma pack(push, 1)
struct PACKET_ZC_MARKET_RESULT_ITEM  // of packet 0x9d7
{
	int ITID;
	short count;
	int price;
};

struct PACKET_ZC_MARKET_RESULT  // 0x9d7, then the items
{
	short PacketType;
	short PacketLength;
	bool result;
};

struct PACKET_ZC_CHANGE_CARD  // 0xa3f
{
	short PacketType;
	short wearState;  // where the item is worn (GetWearState)
	short slot;
	int ITID;
	unsigned char kind;  // 1: put in, 2: taken out
};
#pragma pack(pop)

// ASB7 0x4f9296: the market's number is the value of state 0x30e. What can't be bought is left out; the result is 1 only
// when all of it was bought
// OFFSET: 0x004F9296
// FUNCTION: fn_05626
void CPCItemInventoryMgr::PurchaseMarketItem(const std::vector<CZ_MARKET_ITEM>& in_items)
{
	CNpcEvt* npc = (CNpcEvt*)CCharacterMgr::GetObj()->FindCharacter(m_owner->m_lastNPCAID, NPC_TYPE);
	if (npc == NULL)
		return;
	int number = m_owner->GetEffective(EFST_OPEN_NPC_MARKET, 0);
	int total = 0;
	std::vector<PACKET_ZC_MARKET_RESULT_ITEM> list;
	for (std::vector<CZ_MARKET_ITEM>::const_iterator it = in_items.begin(); it != in_items.end(); ++it)
	{
		if (g_itpMgr.GetITP(it->ITID) == NULL)
			continue;
		const std::pair<bool, int> result = npc->GetMarketPrice(it->ITID, it->count, number);
		if (result.first == false)
			continue;
		const int price = result.second;
		PACKET_ZC_MARKET_RESULT_ITEM item;
		item.ITID = it->ITID;
		item.count = (short)it->count;
		item.price = price;
		total += item.count * price;
		list.push_back(item);
	}

	if (!list.empty())
	{
		if (total > 0 && total <= INT_MAX && m_owner->m_characterInfo.money >= total)
		{
			for (std::vector<PACKET_ZC_MARKET_RESULT_ITEM>::iterator it = list.begin(); it != list.end(); )
			{
				if (IsAddableMoreItemToBody(it->ITID, it->count, NULL) != 0)
				{
					it = list.erase(it);
					continue;
				}
				CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(it->ITID, it->count);
				if (item.get() == NULL)
					continue;
				item->m_isIdentified = true;
				IVItItem* added = Add(item, 0, 0, 1, 0);
				if (added != NULL)
				{
					npc->TakeMarketStock(it->ITID, it->count, number);
					m_owner->DeleteMoney(it->count * it->price);
					RefreshItemWeight();
					AEGIS_ADDITEMLOG(5, m_owner, npc, added, it->price, it->count, 0, "", 0);
					++it;
					continue;
				}
				it = list.erase(it);
			}

			CVarLenPacketPtr<PACKET_ZC_MARKET_RESULT, sizeof(PACKET_ZC_MARKET_RESULT)> packet;
			packet->PacketType = 0x9d7;
			const int count = (int)list.size();
			if (count != 0)
			{
				for (std::vector<PACKET_ZC_MARKET_RESULT_ITEM>::iterator it = list.begin(); it != list.end(); ++it)
					packet.add((unsigned char*)&*it, sizeof(PACKET_ZC_MARKET_RESULT_ITEM));
				m_owner->NotifyParameter(VAR_MONEY, 0);
			}
			packet->result = in_items.size() == count;
			packet->PacketLength = (short)packet.size();
			m_owner->Send(packet->PacketLength, packet);
		}
		else
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x48a5, 4, timeGetTime());
		}
	}
	else
	{
		PACKET_ZC_MARKET_RESULT packet;
		packet.PacketType = 0x9d7;
		packet.PacketLength = sizeof(packet);
		packet.result = false;
		m_owner->Send(sizeof(packet), (char*)&packet);
	}
}

// ASB7 0x4fc153: the equipment item is taken off, and the card goes into the inventory
// OFFSET: 0x004FC153
// FUNCTION: fn_05650
bool CPCItemInventoryMgr::SeparateCard(unsigned long in_location, int in_slot)
{
	IVItEquipItem* equip = m_equipedItem.GetEquipedItem(in_location);
	if (equip == NULL)
		return false;
	const EQUIPSLOTINFO* slotInfo = &equip->m_slotInfo;
	if (slotInfo == NULL || (unsigned int)in_slot > 3)
		return false;
	const int card = slotInfo->info[in_slot];
	if (card == 0)
		return false;
	PACKET_ZC_CHANGE_CARD packet;
	packet.PacketType = 0xa3f;
	packet.wearState = (short)equip->GetWearState();
	packet.slot = (short)in_slot;
	packet.ITID = card;
	packet.kind = 2;
	m_owner->Send(sizeof(packet), (char*)&packet);
	const short index = equip->GetIndex();
	TakeOffEquip(in_location);
	m_owner->CheckWeaponState();
	IVItItem* bodyItem = m_bodyItem.SearchItemByIndex(index);
	if (bodyItem == NULL)
		return false;
	EQUIPSLOTINFO* bodySlotInfo = &bodyItem->m_slotInfo;
	if (bodySlotInfo == NULL || bodySlotInfo->info[in_slot] == 0)
		return false;
	bodySlotInfo->info[in_slot] = 0;
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(card, 1);
	if (item.get() == NULL)
		return false;
	item->m_isIdentified = true;
	IVItItem* added = Add(item, 0, 0, 1, 0);
	if (added == NULL)
		return false;
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL && itemLogDB->SetItemLog(0x2a, m_owner, NULL, added, 0, added->GetCount(), 0, 0, "", 0))
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	return true;
}

// ASB7 0x4fa4c0: the card goes into the first empty slot, whatever slot the script named; the item is taken off
// OFFSET: 0x004FA4C0
// FUNCTION: fn_05638
bool CPCItemInventoryMgr::MergeCard(unsigned long in_location, int in_slot, int in_ITID)
{
	IVItEquipItem* equip = m_equipedItem.GetEquipedItem(in_location);
	if (equip == NULL)
		return false;
	CITP* card = g_itpMgr.GetITP(in_ITID);
	if (card == NULL)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4a51, 4, timeGetTime());
		return false;
	}
	if (card->GetType() != TYPE_CARD)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4a54, 4, timeGetTime());
		return false;
	}
	CITP* itp = g_itpMgr.GetITP(equip->m_ID);
	if (itp == NULL)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4a5c, 4, timeGetTime());
		return false;
	}
	if (!equip->m_isIdentified || equip->IsSlotAvailable() == 0 || ((CITPCard*)card)->IsCompositionable(itp) == 0)
		return false;
	const int slot = equip->AddCardToSlot(in_ITID);
	if (slot < 0)
		return false;
	PACKET_ZC_CHANGE_CARD packet;
	packet.PacketType = 0xa3f;
	packet.wearState = (short)equip->GetWearState();
	packet.slot = (short)slot;
	packet.ITID = in_ITID;
	packet.kind = 1;
	m_owner->Send(sizeof(packet), (char*)&packet);
	TakeOffEquip(in_location);
	m_owner->CheckWeaponState();
	return true;
}

// 0x504977: only the exchange window (3) is known to it
// OFFSET: 0x00504977
// FUNCTION: fn_05723
void CPCItemInventoryMgr::ForEachItem(const int in_inventoryType, std::function<void(CARItemPtr)> in_Func)
{
	if (in_inventoryType == 3)
		std::for_each(m_exchangeItem.GetDataBeginIterator(), m_exchangeItem.GetDataEndIterator(), in_Func);
}

// 0x4f5440: the items that carry in_GID's name (0: the owner's). What isn't worn is looked for by the owner's own name all the same
// OFFSET: 0x004F5440
// FUNCTION: fn_05561
int CPCItemInventoryMgr::GetCountItemOfMyGID(unsigned long in_ITID, unsigned long in_GID)
{
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return 0;
	if (in_GID == 0)
		in_GID = m_owner->GetCharacterID();
	if (!itp->IsApparel())
	{
		IVItItem* item = m_bodyItem.SearchItemByID_GID(in_ITID, m_owner->GetCharacterID());
		return item != NULL ? item->GetCount() : 0;
	}
	int count = 0;
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	for (std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator(); it != end; ++it)
	{
		IVItItem* item = *it;
		if (in_ITID == item->GetID() && (item->m_slotInfo.info[0] == 0xfe || item->m_slotInfo.info[0] == 0xff) && item->GetMakerGID() == in_GID)
			count++;
	}
	return count;
}
