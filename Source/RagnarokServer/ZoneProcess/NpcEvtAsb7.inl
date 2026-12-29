// ASB7 only (AEGIS_ASB7): shops that any script NPC can hold, by number, the market with counted stock, and the parts of
// the card scripts that run on the zone's side. Read from the ASB7 exe; the address is in front of each function. The
// names that aren't in the base build are ours. Included in NpcEvt.cpp.

#pragma pack(push, 1)
struct AegisSellItemInfoAsb7  // of packet 0xc6
{
	int price;
	int discountPrice;
	unsigned char type;
	int ITID;
};

struct AegisPacketHead
{
	short PacketType;
	short PacketLength;
};
#pragma pack(pop)

// ASB7 0x548b7e: whether the shop with this number sells the item
// OFFSET: 0x00548B7E
// FUNCTION: fn_06961
int CNpcEvt::IsSellItem(int in_ITID, int in_number)
{
	std::pair<std::multimap<int, int>::iterator, std::multimap<int, int>::iterator> range = m_tradeList.equal_range(in_number);
	for (std::multimap<int, int>::iterator it = range.first; it != range.second; ++it)
	{
		if (in_ITID == it->second)
			return 1;
	}
	return 0;
}

// ASB7 0x548908
// OFFSET: 0x00548908
// FUNCTION: fn_06953
int CNpcEvt::GetTradeItemCount(int in_number)
{
	std::pair<std::multimap<int, int>::iterator, std::multimap<int, int>::iterator> range = m_tradeList.equal_range(in_number);
	int count = 0;
	for (std::multimap<int, int>::iterator it = range.first; it != range.second; ++it)
		++count;
	return count;
}

// ASB7 0x54a2a9
// OFFSET: 0x0054A2A9
// FUNCTION: fn_06996
void CNpcEvt::ClearTradeItem(int in_number)
{
	std::pair<std::multimap<int, int>::iterator, std::multimap<int, int>::iterator> range = m_tradeList.equal_range(in_number);
	for (std::multimap<int, int>::iterator it = range.first; it != range.second;)
		it = m_tradeList.erase(it);
}

// ASB7 0x548ea8
// OFFSET: 0x00548EA8
// FUNCTION: fn_06966
void CNpcEvt::AddTradeItem(int in_number, int in_ITID)
{
	if (g_itpMgr.GetITP(in_ITID) != NULL)
		m_tradeList.insert(std::multimap<int, int>::value_type(in_number, in_ITID));
}

// ASB7 0x548e37: stock -1 never ends
// OFFSET: 0x00548E37
// FUNCTION: fn_06965
void CNpcEvt::AddMarketItem(int in_number, int in_ITID, int in_price, int in_stock)
{
	CITP* itp = g_itpMgr.GetITP(in_ITID);
	if (itp == NULL)
		return;
	MARKET_ITEM item;
	item.ITID = in_ITID;
	item.price = in_price;
	item.stock = in_stock;
	item.type = (unsigned char)itp->GetType();
	item.weight = (short)itp->m_weight;
	m_marketList.insert(std::multimap<int, MARKET_ITEM>::value_type(in_number, item));
}

// ASB7 0x5489b6: the price, when this many are in stock
// OFFSET: 0x005489B6
// FUNCTION: fn_06956
std::pair<bool, int> CNpcEvt::GetMarketPrice(int in_ITID, int in_count, int in_number)
{
	std::pair<std::multimap<int, MARKET_ITEM>::iterator, std::multimap<int, MARKET_ITEM>::iterator> range = m_marketList.equal_range(in_number);
	for (std::multimap<int, MARKET_ITEM>::iterator it = range.first; it != range.second; ++it)
	{
		if (it->second.ITID == in_ITID)
		{
			if (it->second.stock == -1)
				return std::make_pair(true, (int)it->second.price);
			if (it->second.stock >= in_count)
				return std::make_pair(true, (int)it->second.price);
			return std::make_pair(false, 0);
		}
	}
	return std::make_pair(false, 0);
}

// ASB7 0x54b1fd
// OFFSET: 0x0054B1FD
// FUNCTION: fn_07032
void CNpcEvt::TakeMarketStock(int in_ITID, int in_count, int in_number)
{
	std::pair<std::multimap<int, MARKET_ITEM>::iterator, std::multimap<int, MARKET_ITEM>::iterator> range = m_marketList.equal_range(in_number);
	for (std::multimap<int, MARKET_ITEM>::iterator it = range.first; it != range.second; ++it)
	{
		if (it->second.ITID == in_ITID && it->second.stock != -1 && it->second.stock >= in_count)
			it->second.stock -= in_count;
	}
}

// ASB7 0x54a635: opens the shop with this number
// OFFSET: 0x0054A635
// FUNCTION: fn_07006
void CNpcEvt::OnPurchaseItem(CCharacter* pc, int in_number)
{
	int value = 0;
	CListPacket<AegisPacketHead> packet;
	packet.GetHeader()->PacketType = HEADER_ZC_PC_PURCHASE_ITEMLIST;
	pc->GetParameterValue(VAR_DISCOUNTPERCENT, value);
	const int percent = max(value, 0x4b);
	pc->SetInstantVar(CInstantVar::TRADE_NUMBER, in_number);
	std::pair<std::multimap<int, int>::iterator, std::multimap<int, int>::iterator> range = m_tradeList.equal_range(in_number);
	for (std::multimap<int, int>::iterator it = range.first; it != range.second; ++it)
	{
		CITP* itp = g_itpMgr.GetITP(it->second);
		AegisSellItemInfoAsb7 item;
		item.price = itp->m_price;
		const __int64 discount = (__int64)itp->m_price * (__int64)percent;
		item.discountPrice = discount >= 200 ? (int)(discount / 100) : 1;
		item.type = (unsigned char)itp->GetType();
		item.ITID = itp->m_ITID;
		packet.Add((const char*)&item, sizeof(item));
	}
	packet.GetHeader()->PacketLength = (short)packet.size();
	pc->Send(packet.GetHeader()->PacketLength, (const char*)packet.GetHeader());
}

// ASB7 0x54a2e2: tradebuy
// OFFSET: 0x0054A2E2
// FUNCTION: fn_06997
void CNpcEvt::OnTradeBuy(unsigned long in_AID, int in_number)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	pc->m_isTraderOpen = 1;
	OnPurchaseItem(pc, in_number);
}

// ASB7 0x54a312: tradesell. The overcharge percent is at most 125, and killers get 10 more
// OFFSET: 0x0054A312
// FUNCTION: fn_06998
void CNpcEvt::OnTradeSell(unsigned long in_AID)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	pc->m_isTraderOpen = 1;
	pc->m_pcitemInventoryMgr.NotifyMySellableItem();
}

// ASB7 0x54b06e: opens the market with this number
// OFFSET: 0x0054B06E
// FUNCTION: fn_07029
void CNpcEvt::OnMarketOpen(CCharacter* pc, int in_number)
{
	if (pc->GetType() != PC_TYPE || pc->GetEffective(EFST_NOACTION, 0) != 0 || ((CPC*)pc)->m_isTraderOpen == 1)
		return;
	((CPC*)pc)->m_isTraderOpen = 1;
	pc->SetEffective(EFST_OPEN_NPC_MARKET, 180000, in_number, 0, 0, 0);
	CListPacket<AegisPacketHead> packet;
	packet.GetHeader()->PacketType = 0x9d5;
	std::pair<std::multimap<int, MARKET_ITEM>::iterator, std::multimap<int, MARKET_ITEM>::iterator> range = m_marketList.equal_range(in_number);
	for (std::multimap<int, MARKET_ITEM>::iterator it = range.first; it != range.second; ++it)
		packet.Add((const char*)&it->second, sizeof(MARKET_ITEM));
	packet.GetHeader()->PacketLength = (short)packet.size();
	pc->Send(packet.GetHeader()->PacketLength, (const char*)packet.GetHeader());
}

// ASB7 0x54a7c3: takes a card out of an equipment item; the waiting script gets 3 when it worked, else 2
// OFFSET: 0x0054A7C3
// FUNCTION: fn_07010
void CNpcEvt::OnSeparateCard(unsigned long in_AID, CMsg* in_pMsg, int in_key)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	const bool result = pc->m_pcitemInventoryMgr.SeparateCard((unsigned long)in_pMsg->par1, (int)in_pMsg->par2);
	AegisNpcSocketPacket packet = { 0 };
	packet.header = 0x2719;
	packet.cmd = 4;
	packet.npcID = GetAccountID();
	packet.key = in_key;
	packet.value = result == true ? 3 : 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char*)&packet);
}

// ASB7 0x549b61: puts a card into an equipment item; the answer is the same
// OFFSET: 0x00549B61
// FUNCTION: fn_06992
void CNpcEvt::OnMergeCard(unsigned long in_AID, unsigned long in_location, int in_slot, int in_ITID, int in_key)
{
	CPC* pc = (CPC*)CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE);
	if (pc == NULL)
		return;
	AegisNpcSocketPacket packet;
	packet.header = 0x2719;
	packet.cmd = 4;
	packet.npcID = GetAccountID();
	packet.key = in_key;
	packet.value = pc->m_pcitemInventoryMgr.MergeCard(in_location, in_slot, in_ITID) ? 3 : 2;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char*)&packet);
}

// A cinematic NPC is shown or hidden for each player (scripts SetCinematicNpc and ShowCinematicNpc). It starts hidden
// when in_isShown is false.
// OFFSET: 0x0054B15C
// FUNCTION: fn_07030
void CNpcEvt::SetCinematic(bool in_isShown)
{
	if (!in_isShown)
		SetEffectState(EFFECTSTATE_HIDING);
	m_isCinematic = true;
}

// Tells one player the NPC's state, with or without the hidden bit; the player keeps the choice (CPC::ShowNpc, HideNpc)
// OFFSET: 0x0054B17E
// FUNCTION: fn_07031
void CNpcEvt::ShowCinematic(CPC* pc, bool in_isShown)
{
	if (!m_isCinematic)
		return;
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned long AID;
		short bodyState;
		short healthState;
		int effectState;
		bool isPKModeON;
	} packet;
#pragma pack(pop)
	packet.PacketType = HEADER_ZC_STATE_CHANGE3;  // HEADER_ZC_STATE_CHANGE3
	packet.AID = GetAccountID();
	packet.bodyState = (short)m_characterPInfo.bodyState;
	packet.healthState = (short)m_characterPInfo.healthState;
	packet.effectState = in_isShown ? m_characterPInfo.effectState & ~EFFECTSTATE_HIDING : m_characterPInfo.effectState | EFFECTSTATE_HIDING;
	packet.isPKModeON = false;
	pc->Send(sizeof(packet), (char*)&packet);
}

int GetMaxCharacterLevel();  // ExpParameter.h

// OFFSET: 0x00548A92
// FUNCTION: fn_06958
void CNpcEvt::BeginQuestCondition(unsigned long questID, short effectType, unsigned char minimapType)
{
	m_questCondition.t_qid = questID;
	m_questCondition.t_minimapType = effectType;
	m_questCondition.t_sex = 3;
	m_questCondition.t_hiLV = GetMaxCharacterLevel();
	m_questCondition.t_lowLV = 0;
	m_questCondition.t_itemList.clear();
	m_questCondition.t_jobList.clear();
	m_questCondition.t_completeItemList.clear();
	m_questCondition.t_homun_evolution = -1;
	m_questCondition.t_homun_maxLv = -1;
	m_questCondition.t_homun_minLv = -1;
	m_questCondition.t_job_minLv = 0;
	m_questCondition.t_ExsitQuestInfo.clear();
	m_questCondition.t_QuestItemList.clear();
	m_questCondition.t_job_maxLv = GetMaxCharacterLevel();
	m_questCondition.EffectType = minimapType;
}
