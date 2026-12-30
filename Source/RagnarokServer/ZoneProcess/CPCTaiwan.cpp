// The player's cash and points on Taiwan's cash shops (cpctaiwan.cpp, ASB7 0x42cfcb-0x42da51): a purchase takes cash and,
// as many as the player says, points. ASB7 only; PC.cpp has the functions of the other builds. GetCashPoint, the packets'
// and the locals' names are ours or PC.cpp's.
#include "PC.h"

#include "AdvancedDBLog/LogDBWorks.h"
#include "AsyncDBWork/BargainSaleADBWorks.h"
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "CASH_BUY_ITEM.h"
#include "CCashBargainSaleMgr.h"
#include "CImitationInventory.h"
#include "CTWSSCashDB.h"
#include "CashItemShopScript.h"
#include "CharacterMgr.h"
#include "ITPMgr.h"
#include "ItemLog.h"
#include "NCriticalErrorLog.h"
#include "NPC.h"
#include "PCPacketHandler.h"
#include "SimpleCashItemShopScript.h"
#include "UIDGenerator.h"

extern CITPMgr g_itpMgr;
extern CItemLog g_itemLog;

namespace
{
#pragma pack(push, 1)
struct PACKET_ZC_PC_CASH_POINT_UPDATE  // 0x289
{
	short PacketType;
	int CashPoint;
	int Point;
	short Error;
};
struct PACKET_ZC_SE_CASHSHOP_OPEN  // 0x845
{
	short PacketType;
	int cashPoint;
	int point;
};
struct PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT  // 0x849
{
	short PacketType;
	unsigned long itemID;  // always 0
	short result;
	int cashPoint;
	int point;
};
#pragma pack(pop)

const int BARGAIN_SALE_TAB = 8;

// OFFSET: 0x0042DA06
// FUNCTION: fn_01447
void SendBuyResult(CPC* in_pPC, const int in_CashPoint, const int in_Point, const short in_Result)
{
	PACKET_ZC_SE_PC_BUY_CASHITEM_RESULT packet = { 0 };
	packet.PacketType = 0x849;
	packet.cashPoint = in_CashPoint;
	packet.point = in_Point;
	packet.result = in_Result;
	in_pPC->Send(sizeof(packet), (const char*)&packet);
}

struct lcCheckBargainSales
{
	// OFFSET: 0x0042CFCB
	// FUNCTION: fn_01440
	bool operator()(CPC* in_pPC, const std::vector<CASH_BUY_ITEM>& in_List) const
	{
		for (std::vector<CASH_BUY_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		{
			if (BARGAIN_SALE_TAB != iter->tab)
				continue;
			const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(iter->itemID);
			if (item.first == false)
			{
				SendBuyResult(in_pPC, 0, 0, 11);
				return false;
			}
			if (item.second.state != BARGAIN_SALE_ITEM::STATE_SALE)
			{
				SendBuyResult(in_pPC, 0, 0, 11);
				return false;
			}
			if (item.second.count < iter->count)
			{
				SendBuyResult(in_pPC, 0, 0, 10);
				return false;
			}
		}
		return true;
	}
};

// the cash shop request of the packet handler is unlocked at the end
struct lcUnlockCashPoint
{
	CPCPacketHandler* m_pHandler;
	bool m_unlock;
	// INLINED
	explicit lcUnlockCashPoint(char* in_pHandler) : m_pHandler(reinterpret_cast<CPCPacketHandler*>(in_pHandler)), m_unlock(true) {}
	// OFFSET: 0x0042CFBE
	// FUNCTION: fn_24757
	~lcUnlockCashPoint() { if (m_unlock == true) m_pHandler->m_bLockCashPoint = 0; }
};
}

// OFFSET: 0x0042D0AF
// FUNCTION: fn_01442
void CPC::GetCashPoint(unsigned long in_NAID)  // 0x42d0af
{
	const CTWSSCashDB::lcCash cash = CTWSSCashDB::GetObj()->Get(GetAccountID(), GetAccountName());
	SendNPCCashPoint(in_NAID, cash.Cash, cash.Point);
}

// OFFSET: 0x0042D2AC
// FUNCTION: fn_01444
void CPC::OnSECashShopOpen()  // 0x42d2ac
{
	const CTWSSCashDB::lcCash cash = CTWSSCashDB::GetObj()->Get(GetAccountID(), GetAccountName());
	m_seCashPoint = cash.Cash;
	m_sePoint = cash.Point;
	const CTWSSCashDB::lcCash sent = cash;
	PACKET_ZC_SE_CASHSHOP_OPEN packet = { 0x845, sent.Cash, cash.Point };
	Send(sizeof(packet), (const char*)&packet);
}

// OFFSET: 0x0042D0ED
// FUNCTION: fn_01443
void CPC::InsertCashPointItem(ITEMID in_ITID, short in_Count, const std::pair<int, int> in_Used, const std::pair<int, int> in_Cash,
	const std::pair<int, int> in_Point)
{
	m_packetHandler.m_bLockCashPoint = 0;
	const __int64 purchaseID = CUIDGenerator::GetObj()->Get();
	CCharacter* const npc = CCharacterMgr::GetObj()->FindCharacter(m_lastNPCAID, 1);
	CAdvancedDBLogMgr::GetObj()->SetCashLog(purchaseID, this, npc, in_ITID, in_Count, std::get<0>(in_Used), std::get<1>(in_Used),
		std::get<0>(in_Cash), std::get<1>(in_Cash), std::get<0>(in_Point), std::get<1>(in_Point));
	const int price = (std::get<0>(in_Used) + std::get<1>(in_Used)) / in_Count;
	for (int i = 0; i < in_Count; ++i)
	{
		IVItItem* const item = m_pcitemInventoryMgr.BuyCashPointItem(in_ITID);
		if (item == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpctaiwan.cpp", 94,
				"InsertCashPointItem error AID(%d) GID(%d) ITID(%d) ITCnt(1)", GetAccountID(), GetCharacterID(), in_ITID);
			CAdvancedDBLogMgr::GetObj()->SetCashShopLog(CTWSSCashShopDBLog::TYPE_FAIL, purchaseID, this, -1, NULL);
		}
		else
		{
			CAdvancedDBLogMgr::GetObj()->SetCashShopLog(CTWSSCashShopDBLog::TYPE_GIVEN, purchaseID, this, -1, item);
			AEGIS_ADDITEMLOG(35, this, NULL, item, price, 1, 0, "", 0);
		}
	}
	AsyncSaveBodyItem();
}

// OFFSET: 0x0042D31B
// FUNCTION: fn_01445
void CPC::OnSEPcBuyCashItemList(int in_Count, const std::vector<CASH_BUY_ITEM>& in_List, int in_UsePoint)
{
	lcUnlockCashPoint unlock((char*)&m_packetHandler);
	if (m_exchangeItemInfo.AID != 0)
	{
		SendBuyResult(this, 0, 0, 6);
		return;
	}
	if (!lcCheckBargainSales()(this, in_List))
		return;

	int total = 0;
	for (std::vector<CASH_BUY_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		const int price = CSimpleCashShopScript::GetObj()->GetPrice(iter->tab, iter->itemID) * iter->count;
		if (price <= 0)
		{
			SendBuyResult(this, 0, 0, 3);
			return;
		}
		total += price;
	}
	if (total <= 0 || total > m_seCashPoint + m_sePoint || in_UsePoint > m_sePoint)
	{
		SendBuyResult(this, 0, 0, 2);
		return;
	}

	{
		std::vector<CImitationInventory::lcItem> items;
		for (std::vector<CASH_BUY_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		{
			for (int i = 1; i <= iter->count; ++i)
			{
				CImitationInventory::lcItem item;
				item.ITID = iter->itemID;
				item.Count = 1;
				item.HireExpireDate = 0;
				item.MakerGID = 0;
				item.UniqueID = CUIDGenerator::GetObj()->Get();
				items.push_back(item);
			}
		}
		const int maxCount = m_pcitemInventoryMgr.m_BodyItemExtendSize + 100;
		switch (CImitationInventory(m_pcitemInventoryMgr, GetBodyMaxItemWeight(), maxCount, items).GetResult())
		{
		case CImitationInventory::RESULT_OK:
			break;
		case CImitationInventory::RESULT_WEIGHT:
			SendBuyResult(this, 0, 0, 4);
			return;
		case CImitationInventory::RESULT_PLACE:
			SendBuyResult(this, 0, 0, 5);
			return;
		case CImitationInventory::RESULT_RUNE_COUNT:
			SendBuyResult(this, 0, 0, 9);
			return;
		case CImitationInventory::RESULT_COUNT:
			SendBuyResult(this, 0, 0, 10);
			return;
		default:
			SendBuyResult(this, 0, 0, 11);
			return;
		}
	}

	const int cash = total - in_UsePoint;
	const CTWSSCashDB::lcMinusResult minus = CTWSSCashDB::GetObj()->Minus(GetAccountID(), GetAccountName(), in_UsePoint - total, -in_UsePoint);
	if (std::get<0>(minus) != CTWSSCashDB::MINUS_RESULT_OK)
	{
		if (std::get<0>(minus) == 4)
			SendBuyResult(this, 0, 0, 2);
		else
			SendBuyResult(this, 0, 0, 11);
		return;
	}
	m_seCashPoint = std::get<1>(minus).second;
	m_sePoint = std::get<2>(minus).second;
	const __int64 purchaseID = CUIDGenerator::GetObj()->Get();
	CCharacter* const npc = CCharacterMgr::GetObj()->FindCharacter(m_lastNPCAID, 1);
	CAdvancedDBLogMgr::GetObj()->SetCashLog(purchaseID, this, npc, 0, 0, cash, in_UsePoint, std::get<1>(minus).first,
		std::get<1>(minus).second, std::get<2>(minus).first, std::get<2>(minus).second);

	std::vector<CASH_BUY_ITEM> bargainSales;
	for (std::vector<CASH_BUY_ITEM>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		if (BARGAIN_SALE_TAB == iter->tab)
			bargainSales.push_back(*iter);
		for (int i = 1; i <= iter->count; ++i)
		{
			IVItItem* const item = m_pcitemInventoryMgr.BuyCashPointItem(iter->itemID);
			if (item == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cpctaiwan.cpp", 493,
					"InsertCashPointItem error AID(%d) GID(%d) ITID(%d) ITCnt(1)", GetAccountID(), GetCharacterID(), iter->itemID);
				CAdvancedDBLogMgr::GetObj()->SetCashShopLog(CTWSSCashShopDBLog::TYPE_FAIL, purchaseID, this,
					CSimpleCashShopScript::GetObj()->GetPrice(iter->tab, iter->itemID), NULL);
			}
			else
			{
				CAdvancedDBLogMgr::GetObj()->SetCashShopLog(CTWSSCashShopDBLog::TYPE_GIVEN, purchaseID, this,
					CSimpleCashShopScript::GetObj()->GetPrice(iter->tab, iter->itemID), item);
				AEGIS_ADDITEMLOG(35, this, NULL, item, CSimpleCashShopScript::GetObj()->GetPrice(iter->tab, iter->itemID), 1, 0, "", 0);
			}
		}
	}
	AsyncSaveBodyItem();
	SendBuyResult(this, m_seCashPoint, m_sePoint, 0);

	for (std::vector<CASH_BUY_ITEM>::const_iterator iter = bargainSales.begin(); iter != bargainSales.end(); ++iter)
	{
		const std::pair<bool, BARGAIN_SALE_ITEM> item = CCashBargainSaleMgr::GetObj()->Get(iter->itemID);
		if (item.first == false)
			continue;
		CBargainSaleItemUpdateADBWork* const work = CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Get();
		if (work != NULL)
		{
			work->Init(item.second.ITID, item.second.price, item.second.count - iter->count, item.second.startTime,
				item.second.endTime, item.second.state);
			if (NAsyncDBMgr::GetObj()->RequestWork(work) == false)
				CObjectRecycleMgr<CBargainSaleItemUpdateADBWork>::Instance()->Put(work);
		}
		PACKET_ZI_BUY_BARGAIN_SALE_ITEM packet = { 0x2ac0, iter->itemID, static_cast<unsigned short>(iter->count) };
		CCharacterMgr::GetObj()->SendToIServer(sizeof(packet), (const char*)&packet);
	}
}

// 0x42d844: from an NPC's shop (in_IsSimpleShop 0) or the simple cash shop (1)
// OFFSET: 0x0042D844
// FUNCTION: fn_01446
void CPC::PCBuyCashPointItem(ITEMID in_ITID, short in_Count, int in_UsePoint, int in_IsSimpleShop)
{
	if (m_Open_SeSimpleCashShop)
		return;
	int& isLocked = m_packetHandler.m_bLockCashPoint;
	PACKET_ZC_PC_CASH_POINT_UPDATE packet;
	packet.PacketType = 0x289;
	packet.Point = 0;
	packet.CashPoint = 0;
	CITP* const itp = g_itpMgr.GetITP(in_ITID);
	int totalPrice;
	if (in_IsSimpleShop != 1)
	{
		CNPC* const npc = static_cast<CNPC*>(CCharacterMgr::GetObj()->FindCharacter(m_lastNPCAID, 1));
		if (npc == NULL)
			return;
		if (npc->m_npcType != 36)
		{
			isLocked = 0;
			return;
		}
		if (!IsMyArea(npc, 18))
		{
			isLocked = 0;
			return;
		}
		totalPrice = in_Count * CCashItemShopScript::GetObj()->GetItemPrice(npc->m_characterInfo.cashShopName, in_ITID);
	}
	else
		totalPrice = in_Count * CCashItemShopScript::GetObj()->GetItemPrice("SIMPLE_CASHSHOP", in_ITID);

	if (m_exchangeItemInfo.AID != 0)
		packet.Error = 4;
	else if (itp == NULL)
		packet.Error = 5;
	else if (!m_pcitemInventoryMgr.isAddBodyCashItem(in_ITID, in_Count))
		packet.Error = 3;
	else
	{
		const CTWSSCashDB::lcMinusResult minus = CTWSSCashDB::GetObj()->Minus(GetAccountID(), GetAccountName(),
			in_UsePoint - totalPrice, -in_UsePoint);
		switch (std::get<0>(minus))
		{
		case CTWSSCashDB::MINUS_RESULT_OK:
			InsertCashPointItem(in_ITID, in_Count, std::pair<int, int>(totalPrice - in_UsePoint, in_UsePoint), std::get<1>(minus),
				std::get<2>(minus));
			m_CashPoint = std::get<1>(minus).second;
			packet.CashPoint = std::get<1>(minus).second;
			packet.Point = std::get<2>(minus).second;
			packet.Error = 0;
			break;
		case 4:
			m_CashPoint = 0;
		case 3:
			packet.Error = 6;
			break;
		case 2:
			packet.Error = 2;
			break;
		default:
			packet.Error = 2;
			break;
		}
	}
	isLocked = 0;
	Send(sizeof(packet), (const char*)&packet);
}
