// The store assistants (ASB7, see the header).
#include "AegisChanges.h"
#define _USE_32BIT_TIME_T
#include "ExpParameter.h"
#include "PC.h"  // first: winsock2.h before windows.h
#include "CStoreAssistant.h"
#include "CListPacket.h"

#include "AsyncDBWork/NAsyncWork.h"
#include "AsyncDBWork/StoreAssistantADBWorks.h"
#include "AdvancedDBLog/LogDBWorks.h"
#include "CharacterMgr.h"
#include "ITP.h"
#include "ITPMgr.h"
#include "IVItItem.h"
#include "MapRes.h"
#include "MapResMgr.h"
#include "Player/Inventory/CReadBufferAddapter.h"
#include "Rodex/CRodexMgr.h"
#include "SectionMgr.h"
#include "StoreSearch2.h"
#include "ZoneEnums.h"
#include "NCriticalErrorLog.h"
#include "NODBCSession.h"
#include "ServerInfo.h"
#include <algorithm>
#include <list>
#include <stdlib.h>
#include <time.h>

// OFFSET: 0x00429D31
// FUNCTION: fn_01342
int GetAssistantVendingExpiryDate(const unsigned long in_AID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, const_cast<unsigned long*>(&in_AID), 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call Usp_GetAssistantVendingExpiryDate(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x662, NULL);
			Handler.Disconnect();
		}
		return 0;
	}
	int date = 0;
	Handler.BindCol(1, SQL_C_SLONG, &date, 0, &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		break;
	default:
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x674, NULL);
		Handler.Disconnect();
	}
	return date;
}

// OFFSET: 0x00429C2A
// FUNCTION: fn_01341
int GetAssistantBuyingExpiryDate(const unsigned long in_AID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, const_cast<unsigned long*>(&in_AID), 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call Usp_GetAssistantBuyingExpiryDate(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x687, NULL);
			Handler.Disconnect();
		}
		return 0;
	}
	int date = 0;
	Handler.BindCol(1, SQL_C_SLONG, &date, sizeof(date), &cbInt);
	switch (Handler.Fetch())
	{
	case SQL_SUCCESS:
	case SQL_SUCCESS_WITH_INFO:
	case SQL_NO_DATA:
		break;
	default:
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x699, NULL);
		Handler.Disconnect();
	}
	return date;
}

#pragma pack(push, 1)
struct ASSISTANT_VENDING_LIST_ITEM
{
	int price;
	short count;
	short index;
	unsigned char type;
	int ITID;
	bool isIdentified;
	bool isDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
	ITEM_RANDOM_OPTION option[MAX_ITEM_RANDOM_OPTION];
	int location;
	short view;
};
static_assert(sizeof(ASSISTANT_VENDING_LIST_ITEM) == 0x3f, "0xa8d item");

namespace
{
struct PACKET_ZC_ASSISTANT_ENTRY  // 0xb05, name ours
{
	short PacketType;
	unsigned long AID;
	int job;
	short xPos;
	short yPos;
	unsigned char sex;
	short head;
	int weapon;
	int shield;
	short accessory;
	short accessory2;
	short accessory3;
	short headpalette;
	short bodypalette;
	short robe;
	char name[24];
	short body;
};
static_assert(sizeof(PACKET_ZC_ASSISTANT_ENTRY) == 0x3f, "0xb05");

struct PACKET_STORE_AID  // 0xa8a, 0x132, 0x816
{
	short PacketType;
	unsigned long AID;
};

struct PACKET_STORE_ENTRY  // 0x131, 0x814
{
	short PacketType;
	unsigned long AID;
	char storeName[80];
};

struct PACKET_ZC_ASSISTANT_VENDING_LIST  // 0xa8d, name ours
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long storeID;
	bool isEmployer;
	int remainTime;  // ms
};
struct PACKET_ZC_ASSISTANT_BUYING_LIST  // 0xa91, name ours
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long storeID;
	bool isEmployer;
	int remainTime;  // ms
	__int64 zeny;
};
struct PACKET_PURCHASE_RESULT  // 0xca
{
	short PacketType;
	unsigned char result;
};
struct PACKET_PURCHASE_RESULT_FROMMC  // 0x135
{
	short PacketType;
	short index;
	short curcount;
	unsigned char result;
};
struct PACKET_FAILED_TRADE_TO_SELLER  // 0x824 as ASB7 has it
{
	short PacketType;
	short result;
	int ITID;
};
struct PACKET_ITEM_DELETE_BUYING_STORE  // 0x81c
{
	short PacketType;
	short index;
	short count;
	int zeny;
};
}
#pragma pack(pop)

struct IntPairList
{
	std::list<std::pair<int, int> > m_List;
	void ClearValue(const int in_Key);
};

// OFFSET: 0x00429BF3
// FUNCTION: fn_01338
void IntPairList::ClearValue(const int in_Key)
{
	for (std::list<std::pair<int, int> >::iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		if (iter->first == in_Key)
			iter->second = 0;
	}
}

namespace
{
// 0x42ccdb: at most the buffer's size, the closing 0 included
void CopyText(char* out_pText, const int in_Size, const std::string& in_Text)
{
	memcpy_s(out_pText, in_Size, in_Text.c_str(), min(in_Size, static_cast<int>(in_Text.length() + 1)));
}

struct SendFailedTradeToSeller  // name ours
{
	void operator()(CPC* in_pPC, const unsigned char in_Result, const int in_ITID) const;
};

// OFFSET: 0x004293AD
// FUNCTION: fn_01325
void SendFailedTradeToSeller::operator()(CPC* in_pPC, const unsigned char in_Result, const int in_ITID) const
{
	PACKET_FAILED_TRADE_TO_SELLER packet;
	packet.PacketType = HEADER_ZC_FAILED_TRADE_BUYING_STORE_TO_SELLER;
	packet.result = in_Result;
	packet.ITID = in_ITID;
	in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
}
}

// 0x429400
// OFFSET: 0x00429400
// FUNCTION: fn_01327
__int64 CStoreAssistantTax::operator()(const __int64 in_Price) const
{
	return static_cast<__int64>(static_cast<double>(GetStoreTaxRate(in_Price) * in_Price) / 100.0);
}

// 0x428c8f
// OFFSET: 0x00428DD1
// FUNCTION: fn_01303
CStoreAssistant::CStoreAssistant()
{
	m_type = STORE_ASSISTANT_TYPE;
	m_AID = 0;
	m_mapRes = NULL;
	m_Name[0] = '\0';
	m_state = CHARACTER_STATE_ENTER;
	m_xPos = 0;
	m_yPos = 0;
	m_bForced = false;
	m_neighborCache.Init();
}

// OFFSET: 0x0042932C
// FUNCTION: fn_01323
CStoreAssistant::~CStoreAssistant()
{
}

// OFFSET: 0x00429FFC
// FUNCTION: fn_01357
void CStoreAssistant::Init()
{
	CCharacter::Init();
	m_mapRes = NULL;
	m_Name[0] = '\0';
	m_state = CHARACTER_STATE_ENTER;
	m_xPos = 0;
	m_yPos = 0;
	m_neighborCache.Init();
	m_dwErrorCount = 0;
	m_Step = STEP_OPEN;
	m_StoreID = 0;
	m_Store.m_Zeny = 0;
	m_Store.m_VendingList.clear();
	m_Store.m_StoreName.clear();
	m_Store.m_BuyingList.clear();
	m_bForced = false;
}

// OFFSET: 0x0042B43D
// FUNCTION: fn_01375
void CStoreAssistant::Reset()
{
	m_mapRes = NULL;
	m_Name[0] = '\0';
	m_AID = 0;
	m_state = CHARACTER_STATE_ENTER;
	m_xPos = 0;
	m_yPos = 0;
	m_neighborCache.Init();
	m_Step = STEP_OPEN;
	m_dwErrorCount = 0;
	m_StoreID = 0;
	m_Store.m_Zeny = 0;
	m_Store.m_VendingList.clear();
	m_Store.m_StoreName.clear();
}

void CStoreAssistant::SetAccountID(const unsigned long in_AID)
{
	m_AID = in_AID;
}

// OFFSET: 0x0042BA5A
// FUNCTION: fn_01382
void CStoreAssistant::SetExpiryDate(const int in_Date)
{
	m_ExpiryDate = in_Date;
}

// OFFSET: 0x00429F73
// FUNCTION: fn_01353
int CStoreAssistant::GetRemainTime()
{
	return (m_ExpiryDate - static_cast<int>(time(NULL))) * 1000;
}

// OFFSET: 0x00429E37
// FUNCTION: fn_01343
CStoreAssistant::WANTED_INFO CStoreAssistant::GetWantedInfo(const int in_ITID)
{
	const BUYING_LIST::iterator iter = m_Store.m_BuyingList.find(in_ITID);
	if (iter != m_Store.m_BuyingList.end())
		return std::make_pair(iter->second.count, iter->second.price);
	return std::make_pair(0, -1);
}

// OFFSET: 0x0042B9D2
// FUNCTION: fn_01380
void CStoreAssistant::AddBuyingItems(const std::vector<STORE_ASSISTANT_WANTED>& in_List)
{
	for (std::vector<STORE_ASSISTANT_WANTED>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		BUYING_ITEM item;
		item.count = iter->count;
		item.price = iter->price;
		item.SSI_ID = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GeneratorSSI_ID();
		m_Store.m_BuyingList.insert(std::make_pair(iter->ITID, item));
	}
}

// OFFSET: 0x0042BA6A
// FUNCTION: fn_01383
void CStoreAssistant::AddVendingItems(std::vector<STORE_ASSISTANT_ITEM> in_List)
{
	for (std::vector<STORE_ASSISTANT_ITEM>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		VENDING_ITEM item(iter->first, static_cast<int>(iter->second), STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GeneratorSSI_ID());
		m_Store.m_VendingList.push_back(item);
	}
}

// OFFSET: 0x00429F04
// FUNCTION: fn_01352
std::vector<CARItemPtr> CStoreAssistant::GetItems()
{
	std::vector<CARItemPtr> items;
	std::for_each(m_Store.m_VendingList.begin(), m_Store.m_VendingList.end(), [&items](const VENDING_ITEM item) { items.push_back(item.item); });
	return items;
}

// OFFSET: 0x00429F8E
// FUNCTION: fn_01354
void CStoreAssistant::GetBuyingItems(std::vector<BUYING_STORE_ITEMLIST>& out_List)
{
	for (BUYING_LIST::const_iterator iter = m_Store.m_BuyingList.begin(); iter != m_Store.m_BuyingList.end(); ++iter)
	{
		const ITEMID ITID = iter->first;
		const int price = static_cast<int>(iter->second.price);
		const short count = iter->second.count;
		out_List.push_back(BUYING_STORE_ITEMLIST(ITID, price, count, static_cast<unsigned char>(g_itpMgr.GetInventoryItemType(ITID))));
	}
}

// OFFSET: 0x004295B2
// FUNCTION: fn_01334
void CStoreAssistant::OpenBuying(const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
	const std::string& in_Name, const std::string& in_StoreName, const short in_xPos, const short in_yPos,
	const std::string& in_MapName, const __int64 in_Zeny, const unsigned long in_StoreID,
	const STORE_ASSISTANT_LOOK& in_Look, const std::vector<STORE_ASSISTANT_WANTED>& in_List)
{
	Init();
	m_mapRes = g_mapResMgr.GetMapRes(in_MapName.c_str());
	CopyText(m_Name, sizeof(m_Name), in_Name);
	m_Name[sizeof(m_Name) - 1] = '\0';
	m_xPos = in_xPos;
	m_Kind = KIND_BUYING;
	m_yPos = in_yPos;
	m_Look = in_Look;
	m_Store.m_Zeny = in_Zeny;
	m_Store.m_StoreName = in_StoreName;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	m_StoreID = in_StoreID;
	m_StartTime = timeGetTime();
	AddBuyingItems(in_List);
	NotifyAll();
	m_state = CHARACTER_STATE_STAND;

	PACKET_STORE_ENTRY packet = { 0 };
	packet.PacketType = HEADER_ZC_BUYING_STORE_ENTRY;
	packet.AID = GetAccountID();
	CopyText(packet.storeName, sizeof(packet.storeName), m_Store.m_StoreName);
	packet.storeName[sizeof(packet.storeName) - 1] = '\0';
	MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));

	STORE_SEARCH2::CData data;
	data.AID = m_AID;
	data.StoreName = in_StoreName;
	data.x = in_xPos;
	data.y = in_yPos;
	for (BUYING_LIST::const_iterator iter = m_Store.m_BuyingList.begin(); iter != m_Store.m_BuyingList.end(); ++iter)
	{
		data.price = static_cast<int>(iter->second.price);
		data.ITID = iter->first;
		CITP* const itp = g_itpMgr.GetITP(data.ITID);
		if (itp == NULL)
			continue;
		data.ItemType = static_cast<unsigned char>(itp->GetType());
		data.count = iter->second.count;
		data.SSI_ID = iter->second.SSI_ID;
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertBuyingStore(GetMapID(), data);
	}
}

// OFFSET: 0x004297F0
// FUNCTION: fn_01335
void CStoreAssistant::OpenVending(const unsigned long in_EmployerAID, const unsigned long in_EmployerGID,
	const std::string& in_Name, const std::string& in_StoreName, const short in_xPos, const short in_yPos,
	const std::string& in_MapName, const unsigned long in_StoreID, const STORE_ASSISTANT_LOOK& in_Look,
	std::vector<STORE_ASSISTANT_ITEM> in_List)
{
	Init();
	m_mapRes = g_mapResMgr.GetMapRes(in_MapName.c_str());
	CopyText(m_Name, sizeof(m_Name), in_Name);
	m_Name[sizeof(m_Name) - 1] = '\0';
	m_Kind = KIND_VENDING;
	m_xPos = in_xPos;
	m_yPos = in_yPos;
	m_Look = in_Look;
	m_Store.m_StoreName = in_StoreName;
	m_EmployerAID = in_EmployerAID;
	m_EmployerGID = in_EmployerGID;
	AddVendingItems(in_List);
	m_StoreID = in_StoreID;
	m_StartTime = timeGetTime();
	NotifyAll();
	m_state = CHARACTER_STATE_STAND;

	PACKET_STORE_ENTRY packet = { 0 };
	packet.PacketType = HEADER_ZC_STORE_ENTRY;
	packet.AID = GetAccountID();
	CopyText(packet.storeName, sizeof(packet.storeName), m_Store.m_StoreName);
	packet.storeName[sizeof(packet.storeName) - 1] = '\0';
	MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));

	STORE_SEARCH2::CData data;
	data.x = in_xPos;
	data.y = in_yPos;
	data.AID = m_AID;
	data.StoreName = in_StoreName;
	for (VENDING_LIST::iterator iter = m_Store.m_VendingList.begin(); iter != m_Store.m_VendingList.end(); ++iter)
	{
		data.price = static_cast<int>(iter->price);
		data.count = iter->item->GetCount();
		data.ITID = iter->item->GetID();
		CITP* const itp = g_itpMgr.GetITP(data.ITID);
		if (itp == NULL)
			continue;
		data.ItemType = static_cast<unsigned char>(itp->GetType());
		data.CardSlot = iter->item->m_slotInfo;
		// the refining level and the options stay from the item before when this one is no equipment, as in the target
		if (iter->item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			IVItItem* const equip = iter->item.get();
			data.refiningLevel = equip->GetRefiningLevel();
			*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(data.randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(equip->m_randomOption);
		}
		data.SSI_ID = iter->SSI_ID;
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertMCStore(GetMapID(), data);
	}
}

// OFFSET: 0x00429EA3
// FUNCTION: fn_01351
int CStoreAssistant::GetParameterValue(unsigned short id, int& value)
{
	switch (id)
	{
	case VAR_CURXPOS: value = m_xPos; break;
	case VAR_CURYPOS: value = m_yPos; break;
	case VAR_MAPID: value = m_mapRes->m_mapID; break;
	case VAR_STATE: value = m_state; break;
	case VAR_MOVEREQTIME: value = m_StartTime; return 1;
	default:
		value = 0;
		return 0;
	}
	return 1;
}

// OFFSET: 0x0042A0A3
// FUNCTION: fn_01360
int CStoreAssistant::IsMyArea(CCharacter* ch, int range)
{
	int mapID;
	int x;
	int y;
	ch->GetParameterValue(VAR_MAPID, mapID);
	ch->GetParameterValue(VAR_CURXPOS, x);
	ch->GetParameterValue(VAR_CURYPOS, y);
	if (abs(m_xPos - x) <= range && abs(m_yPos - y) <= range && m_mapRes->m_mapID == mapID)
		return 1;
	return 0;
}

// OFFSET: 0x0042A58F
// FUNCTION: fn_01366
void CStoreAssistant::OnReqDismiss(const int in_AID, const int in_Forced)
{
	m_bForced = in_Forced > 0;
	if (in_Forced > 0 || in_AID == static_cast<int>(m_EmployerAID))
		m_Step = STEP_CLOSE;
}

// FOLDED: fn_01358
void CStoreAssistant::InitThePCCacheInfo(const int in_AID)
{
	m_neighborCache.InitThePCCacheInfo(in_AID);
}

// OFFSET: 0x0042A616
// FUNCTION: fn_01368
int CStoreAssistant::OnMsg(CCharacter* sender, CCharacter* receiver, unsigned long msgID, int par1, int par2, int par3,
	MSGpar::CVar par4)
{
	switch (msgID)
	{
	case CM_INIT_CACHEINFO_THEPC:
		InitThePCCacheInfo(par1);
		break;
	case CM_NOTIFY_ITEMINFO_INMCSTORE:
		SendVendingList(par1);
		break;
	case CM_NOTIFY_ITEMINFO_INBUYUNG_STORE:
		SendBuyingList(par1);
		break;
	case CM_DISMISS_ASSISTANT:  // 0x42a58f: par1 who asks, par2 an operator's order
		OnReqDismiss(par1, par2);
		break;
	default:
		CCharacter::OnMsg(sender, receiver, msgID, par1, par2, par3, par4);
		break;
	}
	return 0;
}

// OFFSET: 0x0042A67D
// FUNCTION: fn_01369
int CStoreAssistant::OnProcess()
{
	if (m_dwErrorCount != 0)
		return 0;
	switch (m_Step)
	{
	case STEP_OPEN:
		if (m_ExpiryDate < static_cast<int>(time(NULL)))
			m_Step = STEP_CLOSE;
		else
			CheckCommandQueue();
		break;
	case STEP_CLOSE:
		Close();
		break;
	case STEP_DISMISS:
		Dismiss();
		break;
	case STEP_DISAPPEAR:  // 0x42a55e: the error makes the next turn the last
		Finish();
		break;
	}
	return -1;
}

// OFFSET: 0x0042A11D
// FUNCTION: fn_01361
void CStoreAssistant::NotifyAll()
{
	if (m_mapRes == NULL)
		return;
	NEIGHBORHOOD_SECTION sections;
	sections.section[0] = NULL;
	sections.section[1] = NULL;
	sections.section[2] = NULL;
	sections.section[3] = NULL;
	m_mapRes->m_sectionMgr.GetNeighborhoodSections(m_xPos, m_yPos, RANGE, &sections);
	for (int i = 0; i < 4; ++i)
	{
		if (sections.section[i] != NULL)
			NotifySection(sections.section[i]);
	}
}

// OFFSET: 0x0042C390
// FUNCTION: fn_01386
void CStoreAssistant::NotifySection(std::vector<CCharacter*>* in_pSection)
{
	if (in_pSection == NULL)
		return;
	for (std::vector<CCharacter*>::iterator iter = in_pSection->begin(); iter != in_pSection->end(); ++iter)
	{
		CCharacter* const character = *iter;
		if (character == NULL || character->GetType() != PC_TYPE)
			continue;
		CPC* const pc = static_cast<CPC*>(character);
		if (pc->IsSendable() && IsMyArea(pc, RANGE))
			NotifyUpdateInfo(pc);
	}
}

// OFFSET: 0x0042A175
// FUNCTION: fn_01362
void CStoreAssistant::NotifyUpdateInfo(CPC* in_pPC)
{
	switch (m_neighborCache.GetUpdateInfo(this, in_pPC))
	{
	case CHARACTER_STATE_STAND:
	case CHARACTER_STATE_ENTER:
	{
		PACKET_ZC_ASSISTANT_ENTRY packet;
		SecureZeroMemory(&packet, sizeof(packet));
		packet.PacketType = 0xb05;
		packet.AID = m_AID;
		packet.job = m_Look.job;
		packet.xPos = m_xPos;
		packet.yPos = m_yPos;
		packet.head = m_Look.head;
		packet.weapon = m_Look.weapon;
		packet.shield = m_Look.shield;
		packet.headpalette = m_Look.headpalette;
		packet.bodypalette = m_Look.bodypalette;
		packet.robe = m_Look.robe;
		packet.accessory = m_Look.accessory;
		packet.accessory2 = m_Look.accessory2;
		packet.accessory3 = m_Look.accessory3;
		packet.sex = m_Look.sex;
		packet.body = m_Look.body;
		memcpy_s(packet.name, sizeof(packet.name), m_Name, sizeof(m_Name));
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));

		if (m_Kind == KIND_VENDING)
		{
			PACKET_STORE_ENTRY store;
			store.PacketType = HEADER_ZC_STORE_ENTRY;
			store.AID = GetAccountID();
			CopyText(store.storeName, sizeof(store.storeName), m_Store.m_StoreName);
			store.storeName[sizeof(store.storeName) - 1] = '\0';
			in_pPC->Send(sizeof(store), reinterpret_cast<const char*>(&store));
		}
		else
		{
			PACKET_STORE_ENTRY store;
			store.PacketType = HEADER_ZC_BUYING_STORE_ENTRY;
			store.AID = m_AID;
			CopyText(store.storeName, sizeof(store.storeName), m_Store.m_StoreName);
			store.storeName[sizeof(store.storeName) - 1] = '\0';
			in_pPC->Send(sizeof(store), reinterpret_cast<const char*>(&store));
		}
		break;
	}
	case CHARACTER_STATE_EXIT:
	{
		PACKET_STORE_AID packet;
		packet.PacketType = 0xa8a;
		packet.AID = m_AID;
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		break;
	}
	}
}

// OFFSET: 0x0042A584
// FUNCTION: fn_01365
void CStoreAssistant::Close()
{
	m_Step = STEP_DISMISS;
}

// OFFSET: 0x0042A55E
// FUNCTION: fn_01364
void CStoreAssistant::Finish()
{
	Disappear();
	AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x62a, 4, timeGetTime());
}

// OFFSET: 0x0042A5BD
// FUNCTION: fn_01367
void CStoreAssistant::Disappear()
{
	{
		PACKET_STORE_AID packet;
		packet.PacketType = 0xa8a;
		packet.AID = m_AID;
		MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}
	if (m_Kind == KIND_VENDING)
	{
		PACKET_STORE_AID packet;
		packet.PacketType = HEADER_ZC_DISAPPEAR_ENTRY;
		packet.AID = m_AID;
		MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}
	else
	{
		PACKET_STORE_AID packet;
		packet.PacketType = HEADER_ZC_DISAPPEAR_BUYING_STORE_ENTRY;
		packet.AID = m_AID;
		MultiCast(reinterpret_cast<char*>(&packet), sizeof(packet));
	}
}

// OFFSET: 0x0042A7F3
// FUNCTION: fn_01371
void CStoreAssistant::SendVendingList(const unsigned long in_AID)
{
	if (m_dwErrorCount != 0)
		return;
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE));
	if (pc == NULL)
		return;
	CListPacket<PACKET_ZC_ASSISTANT_VENDING_LIST> packet;
	packet.GetHeader()->PacketType = 0xa8d;
	packet.GetHeader()->AID = m_AID;
	packet.GetHeader()->storeID = m_StoreID;
	packet.GetHeader()->isEmployer = m_EmployerAID == in_AID;
	packet.GetHeader()->remainTime = GetRemainTime();
	std::vector<ASSISTANT_VENDING_LIST_ITEM> items;
	for (VENDING_LIST::iterator iter = m_Store.m_VendingList.begin(); iter != m_Store.m_VendingList.end(); ++iter)
	{
		const CARItemPtr item = iter->item;
		ASSISTANT_VENDING_LIST_ITEM info;
		SecureZeroMemory(&info, sizeof(info));
		CITP* const itp = g_itpMgr.GetITP(item->GetID());
		if (itp != NULL)
		{
			info.index = item->GetIndex();
			info.type = static_cast<unsigned char>(itp->GetType());
			info.price = static_cast<int>(iter->price);
			info.count = item->GetCount();
			info.isIdentified = item->m_isIdentified;
			info.ITID = item->GetID();
			info.slot = item->m_slotInfo;
			if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
			{
				IVItEquipItem* const equip = dynamic_cast<IVItEquipItem*>(item.get());
				if (equip == NULL)
					continue;
				info.isDamaged = equip->m_isDamaged;
				info.refiningLevel = equip->GetRefiningLevel();
				if (equip->HasRandomOption())
					*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(info.option) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(equip->m_randomOption);
				info.location = itp->GetLocation(pc->m_characterInfo.job);
				info.view = itp->GetClass();
			}
			else
			{
				info.isDamaged = false;
				info.refiningLevel = 0;
			}
			packet.insert(packet.end(), reinterpret_cast<char*>(&info), reinterpret_cast<char*>(&info + 1));
		}
	}
	packet.GetHeader()->PacketLength = static_cast<short>(packet.size());
	pc->Send(packet.GetHeader()->PacketLength, reinterpret_cast<const char*>(packet.GetHeader()));
}

// OFFSET: 0x0042A6E7
// FUNCTION: fn_01370
void CStoreAssistant::SendBuyingList(const unsigned long in_AID)
{
	if (m_dwErrorCount != 0)
		return;
	CPC* const pc = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(in_AID, PC_TYPE));
	if (pc == NULL)
		return;
	CListPacket<PACKET_ZC_ASSISTANT_BUYING_LIST> packet;
	packet.GetHeader()->PacketType = 0xa91;
	packet.GetHeader()->AID = m_AID;
	packet.GetHeader()->isEmployer = m_EmployerAID == in_AID;
	packet.GetHeader()->remainTime = GetRemainTime();
	packet.GetHeader()->storeID = m_StoreID;
	packet.GetHeader()->zeny = m_Store.m_Zeny;
	std::vector<BUYING_STORE_ITEMLIST> items;
	GetBuyingItems(items);
	packet.Add(reinterpret_cast<const char*>(items.data()), items.size() * sizeof(BUYING_STORE_ITEMLIST));
	packet.GetHeader()->PacketLength = static_cast<short>(packet.size());
	pc->Send(packet.GetHeader()->PacketLength, reinterpret_cast<const char*>(packet.GetHeader()));
}

void CStoreAssistant::CheckVendingEnd()
{
	if (m_Store.m_VendingList.empty())
		m_Step = STEP_CLOSE;
}

// OFFSET: 0x00429509
// FUNCTION: fn_01331
void CStoreAssistant::CheckBuyingEnd()
{
	for (BUYING_LIST::const_iterator iter = m_Store.m_BuyingList.begin(); iter != m_Store.m_BuyingList.end(); ++iter)
	{
		if (0 < iter->second.count)
			return;
	}
	m_Step = STEP_CLOSE;
}

// OFFSET: 0x0042A34A
// FUNCTION: fn_01363
void CStoreAssistant::Dismiss()
{
	if (m_Kind == KIND_VENDING)
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DISMISS_ASSISTANT_VENDING);
		StoreAssistantEmployment::CDismissAssistantVendingADBWork* const dismiss
			= static_cast<StoreAssistantEmployment::CDismissAssistantVendingADBWork*>(work.Get());
		if (dismiss != NULL)
		{
			const int mapID = GetMapID();
			dismiss->Init(m_AID, m_EmployerAID, m_EmployerGID, mapID, m_bForced, GetItems());
			CAsyncWorkMgr::GetObj()->Request(work);
		}
		else
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x5fa,
				"Failed Alloc CDismissAssistantVendingADBWork() AID:%d, EmployerAID(%d), EmployerGID(%d)", m_AID, m_EmployerAID,
				m_EmployerGID);
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteMCStore(GetMapID(), m_AID);
	}
	else
	{
		NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::DISMISS_ASSISTANT_BUYING);
		StoreAssistantEmployment::CDismissAssistantBuyingADBWork* const dismiss
			= static_cast<StoreAssistantEmployment::CDismissAssistantBuyingADBWork*>(work.Get());
		if (dismiss != NULL)
		{
			dismiss->Init(m_AID, m_EmployerAID, m_EmployerGID, GetMapID(), m_bForced, m_Store.m_Zeny);
			CAsyncWorkMgr::GetObj()->Request(work);
		}
		else
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x60e,
				"Failed Alloc CDismissAssistantBuyingADBWork() NPC AID:%d, EmployerAID(%d), EmployerGID(%d)", m_AID, m_EmployerAID,
				m_EmployerGID);
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteBuyingStore(GetMapID(), m_AID);
	}
	m_Store.m_Zeny = 0;
	m_Store.m_VendingList.clear();
	m_Step = STEP_DISAPPEAR;
}

// A player buys. As in the target the weight is held against the player's maximum alone, not what the player carries,
// each item's price is held against the whole money, and a count below 1 is not refused.
// OFFSET: 0x0042ABDC
// FUNCTION: fn_01374
void CStoreAssistant::Purchase(CPC* in_pPC, const unsigned long in_StoreID, std::vector<STORE_ASSISTANT_PURCHASE> in_List)
{
	if (m_dwErrorCount != 0)
		return;
	if (m_Kind != KIND_VENDING)
		return;
	if (in_pPC->GetAccountID() == m_EmployerAID)
		return;
	if (in_pPC->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (in_StoreID != m_StoreID)
	{
		PACKET_PURCHASE_RESULT packet;
		packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
		packet.result = 6;
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		return;
	}

	int weight = 0;
	__int64 totalPrice = 0;
	__int64 totalTax = 0;
	const int money = in_pPC->m_characterInfo.money;
	const int maxWeight = in_pPC->GetBodyMaxItemWeight();
	for (std::vector<STORE_ASSISTANT_PURCHASE>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		const short count = iter->count;
		const short index = iter->index;
		const VENDING_LIST::iterator stock = std::find_if(m_Store.m_VendingList.begin(), m_Store.m_VendingList.end(), [&](const VENDING_ITEM in_Item) { return in_Item.item->GetIndex() == index; });
		if (stock == m_Store.m_VendingList.end())
		{
			PACKET_PURCHASE_RESULT_FROMMC packet;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT_FROMMC;
			packet.index = index;
			packet.curcount = 0;
			packet.result = 4;
			in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
			return;
		}
		const CARItemPtr item = stock->item;
		weight += g_itpMgr.GetItemWeight(item->GetID()) * count;
		if (maxWeight < weight)
		{
			PACKET_PURCHASE_RESULT_FROMMC packet;
			packet.result = 2;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT_FROMMC;
			packet.index = index;
			packet.curcount = 0;
			in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
			return;
		}
		const int price = static_cast<int>(stock->price);
		const int amount = price * count;
		if (count > item->GetCount())
		{
			PACKET_PURCHASE_RESULT_FROMMC packet;
			packet.result = 4;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT_FROMMC;
			packet.index = index;
			packet.curcount = item->GetCount();
			in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
			return;
		}
		if (money < amount)
		{
			PACKET_PURCHASE_RESULT_FROMMC packet;
			packet.result = 1;
			packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT_FROMMC;
			packet.index = index;
			packet.curcount = item->GetCount();
			in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
			return;
		}
	}

	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UPDATE_ASSISTANT_VENDING);
	StoreAssistantEmployment::CUpdateAssistantVendingADBWork* const update
		= static_cast<StoreAssistantEmployment::CUpdateAssistantVendingADBWork*>(work.Get());
	if (update == NULL)
	{
		PACKET_PURCHASE_RESULT packet;
		packet.PacketType = HEADER_ZC_PC_PURCHASE_RESULT;
		packet.result = 6;
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		return;
	}

	std::vector<STORE_ASSISTANT_ITEM> soldList;
	for (std::vector<STORE_ASSISTANT_PURCHASE>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		const short index = iter->index;
		const short count = iter->count;
		// the same index twice reads behind the list's end once the first has sold out, as in the target
		const VENDING_LIST::iterator stock = std::find_if(m_Store.m_VendingList.begin(), m_Store.m_VendingList.end(), [&](const VENDING_ITEM in_Item) { return in_Item.item->GetIndex() == index; });
		const CARItemPtr item = stock->item;
		const __int64 price = stock->price;
		const __int64 amount = price * count;
		const CARItemPtr sold = CRecycleARItemMgr::GetObj()->AllocInventoryItem(item->GetID(), 1);
		if (sold.get() != NULL)
		{
			sold->CopyFromOtherItem(item.get());
			sold->SetCount(count);
			item->SetCount(item->GetCount() - count);
			item->m_isFavorite = false;
			const __int64 tax = CStoreAssistantTax()(price) * count;
			totalTax += tax;
			totalPrice += amount;
			soldList.push_back(std::make_pair(sold, price));
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_ASSISTANT_VENDING, in_pPC, m_EmployerAID,
					m_EmployerGID, m_Name, sold.get(), sold->GetCount(), static_cast<int>(amount)))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			if (tax > 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_STORE_TAX, in_pPC, m_EmployerAID,
					m_EmployerGID, m_Name, sold.get(), sold->GetCount(), static_cast<int>(tax)))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			STORE_SEARCH2::CStoreSearchMgr2::GetObj()->UpdateMCStore(GetMapID(), stock->SSI_ID, item->GetCount());
			if (0 == item->GetCount())
				m_Store.m_VendingList.erase(stock);
		}
	}
	in_pPC->DeleteMoney(static_cast<int>(totalPrice));
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_ASSISTANT_VENDING, in_pPC, m_EmployerAID,
			m_EmployerGID, m_Name, NULL, 0, static_cast<int>(totalPrice)))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	if (totalTax > 0)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_STORE_TAX, in_pPC, m_EmployerAID,
			m_EmployerGID, m_Name, NULL, 0, static_cast<int>(totalTax)))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}

	const std::vector<CARItemPtr> items = GetItems();
	update->Init(m_AID, m_EmployerAID, m_EmployerGID, in_pPC->GetCharacterID(), in_pPC->GetMapID(), items, soldList);
	CAsyncWorkMgr::GetObj()->Request(work);
	CheckVendingEnd();
}

// OFFSET: 0x0042BAEB
// FUNCTION: fn_01384
void CStoreAssistant::Sell(CPC* in_pPC, const unsigned long in_StoreID, std::vector<STORE_ASSISTANT_SELL> in_List)
{
	if (m_dwErrorCount != 0)
		return;
	if (m_EmployerAID == in_pPC->GetAccountID())
		return;
	if (in_pPC->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	if (m_StoreID != in_StoreID)
	{
		SendFailedTradeToSeller()(in_pPC, 5, 0);
		return;
	}

	__int64 totalPrice = 0;
	__int64 totalTax = 0;
	struct ACCEPTED
	{
		short index;
		short count;
		int price;
		// INLINED
		ACCEPTED(const short in_Index, const short in_Count, const int in_Price) { index = in_Index; price = in_Price; count = in_Count; }
	};
	std::vector<ACCEPTED> acceptedList;
	for (std::vector<STORE_ASSISTANT_SELL>::iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
	{
		if (!g_BuyingStoreItemList.IsPossibleTradeItem(iter->ITID))
		{
			in_pPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 1186, 4, timeGetTime());
			return;
		}
		const WANTED_INFO wanted = GetWantedInfo(iter->ITID);
		if (wanted.second == -1 || iter->count > wanted.first)
		{
			SendFailedTradeToSeller()(in_pPC, 4, iter->ITID);
			continue;
		}
		totalPrice += wanted.second * iter->count;
		totalTax += static_cast<int>(CStoreAssistantTax()(wanted.second)) * iter->count;
		IVItItem* const item = in_pPC->m_pcitemInventoryMgr.SearchItem(0, iter->index);
		if (item == NULL || 0 >= item->GetCount() || item->GetID() != iter->ITID || item->GetCount() < iter->count)
		{
			in_pPC->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 1210, 4, timeGetTime());
			return;
		}
		if (m_Store.m_Zeny < totalPrice + totalTax || !in_pPC->IsAddableMoney(totalPrice))
		{
			SendFailedTradeToSeller()(in_pPC, 5, 0);
			return;
		}
		acceptedList.push_back(ACCEPTED(iter->index, iter->count, wanted.second));
	}

	NAsyncWorkPtr work(CAsyncWorkMgr::GetObj()->GetPoolMgr(), WORKNAME::UPDATE_ASSISTANT_BUYING);
	StoreAssistantEmployment::CUpdateAssistantBuyingADBWork* const update
		= static_cast<StoreAssistantEmployment::CUpdateAssistantBuyingADBWork*>(work.Get());
	if (update == NULL)
	{
		SendFailedTradeToSeller()(in_pPC, 8, 0);
		return;
	}

	totalPrice = 0;
	totalTax = 0;
	std::vector<STORE_ASSISTANT_ITEM> boughtList;
	for (std::vector<ACCEPTED>::const_iterator iter = acceptedList.begin(); iter != acceptedList.end(); ++iter)
	{
		CARItemPtr item = in_pPC->m_pcitemInventoryMgr.Remove(0, iter->index, iter->count);
		if (item.get() == NULL)
			continue;
		item->m_isFavorite = false;
		PACKET_ITEM_DELETE_BUYING_STORE packet;
		packet.PacketType = HEADER_ZC_ITEM_DELETE_BUYING_STORE;
		packet.index = iter->index;
		packet.count = iter->count;
		packet.zeny = iter->price;
		in_pPC->Send(sizeof(packet), reinterpret_cast<const char*>(&packet));
		const int amount = iter->count * iter->price;
		const __int64 price = amount;
		const __int64 tax = CStoreAssistantTax()(iter->price) * iter->count;
		totalPrice += price;
		totalTax += tax;

		const BUYING_LIST::iterator wanted = m_Store.m_BuyingList.find(item->GetID());
		if (wanted != m_Store.m_BuyingList.end())
		{
			wanted->second.count -= iter->count;
			STORE_SEARCH2::CStoreSearchMgr2::GetObj()->UpdateBuyingStore(GetMapID(), wanted->second.SSI_ID, wanted->second.count);
			if (0 >= wanted->second.count)
				m_Store.m_BuyingList.erase(wanted);
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_ASSISTANT_BUYING, in_pPC, m_EmployerAID,
					m_EmployerGID, m_Name, item.get(), wanted->second.count, amount))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			if (tax > 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_STORE_TAX, in_pPC, m_EmployerAID,
					m_EmployerGID, m_Name, item.get(), wanted->second.count, static_cast<int>(tax)))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			boughtList.push_back(std::make_pair(item, iter->price));
		}
	}
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_ASSISTANT_BUYING, in_pPC, m_EmployerAID,
			m_EmployerGID, m_Name, NULL, 0, static_cast<int>(totalPrice)))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	if (totalTax > 0)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* const itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL && itemLogDB->SetStoreAssistantLog(ITEMLOG_STORE_TAX, in_pPC, m_EmployerAID,
			m_EmployerGID, m_Name, NULL, 0, static_cast<int>(totalTax)))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	in_pPC->m_pcitemInventoryMgr.RefreshItemWeight();
	Request request;
	request.SetID(3);
	in_pPC->m_pcitemInventoryMgr.Save(&request);
	m_Store.m_Zeny -= totalPrice + totalTax;
	update->Init(m_AID, m_EmployerAID, m_EmployerGID, in_pPC->GetCharacterID(), in_pPC->GetMapID(), m_Store.m_Zeny, boughtList);
	CAsyncWorkMgr::GetObj()->Request(work);
	CheckBuyingEnd();
}

namespace
{
// 0x42aa0b: the saved items; one that can't be read empties the list
// OFFSET: 0x0042AA0B
// FUNCTION: fn_01373
std::vector<CARItemPtr> ParseItems(const unsigned char* in_pData, const unsigned short in_Length, const int in_Version)
{
	CReadBufferAddapter reader(in_pData, in_Length);
	std::vector<CARItemPtr> items;
	while (reader.GetReadBytes() < reader.GetDataBytes())
	{
		const ITEMID ITID = CItemDBViewITID()(reader, in_Version);
		const int type = g_itpMgr.GetInventoryItemType(ITID);
		const CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocBlankInventoryItem(type);
		if (item.get() == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x6b5,
				"nullptr == InstanceCRecycleARItemMgr()->AllocBlankInventoryItem( ITID : %d )", ITID);
			items.clear();
			return items;
		}
		switch (type)
		{
		case INVENTORYITEMTYPE_NORMALITEM:
		case INVENTORYITEMTYPE_NORMALARROWITEM:
		case INVENTORYITEMTYPE_EQUIPITEM:
		case INVENTORYITEMTYPE_CASHPOINTITEM:
			item->LoadItem(reader, in_Version);
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x6cd, "Error unknown Inventory Item Type  ITID=%d", ITID);
			items.clear();
			return items;
		}
		items.push_back(item);
	}
	return items;
}

// OFFSET: 0x00429B3C
// FUNCTION: fn_01337
void DeleteSavedVending(const int in_ZSID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, const_cast<int*>(&in_ZSID), 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call Usp_DeleteAssistantVending(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x6e4, NULL);
		Handler.Disconnect();
	}
}

// OFFSET: 0x00429A85
// FUNCTION: fn_01336
void DeleteSavedBuying(const int in_ZSID)
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, const_cast<int*>(&in_ZSID), 0, &cbInt);
	const SQLRETURN ret = Handler.ExecDirect("{ call Usp_DeleteAssistantBuying(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret)
	{
		Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x744, NULL);
		Handler.Disconnect();
	}
}
}

// OFFSET: 0x0042B6A9
// FUNCTION: fn_01377
bool StoreAssistant::RestoreAssistantVending()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	int ZSID = g_serverInfo.GetLocalServerID();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call Usp_GetAssistantVending(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x6fa, NULL);
			Handler.Disconnect();
		}
		return false;  // 0x42b979
	}
	int GID = 0;
	SQLINTEGER cbData = SQL_NTS;
	unsigned char data[500];
	Handler.BindCol(1, SQL_C_SLONG, &GID, sizeof(GID), &cbInt);
	Handler.BindCol(2, SQL_C_BINARY, data, sizeof(data), &cbData);
	std::map<unsigned long, std::vector<CARItemPtr> > itemList;  // by the employer's GID
	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		switch (ret)
		{
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
		{
			std::vector<CARItemPtr> items = ParseItems(data + sizeof(short), static_cast<unsigned short>(cbData - sizeof(short)),
				*reinterpret_cast<unsigned short*>(data));
			const int count = static_cast<int>(items.size());
			if (count != 0)
				itemList[GID] = items;
			items.clear();
			GID = 0;
			SecureZeroMemory(data, sizeof(data));
			break;
		}
		default:
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x71c, NULL);
			Handler.Disconnect();
			return false;
		}
	}
	int senderAID = 0;
	for (std::map<unsigned long, std::vector<CARItemPtr> >::iterator iter = itemList.begin(); iter != itemList.end(); ++iter)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantItemsBack(senderAID++, iter->first, 0, false, iter->second);
	DeleteSavedVending(ZSID);
	return true;
}

// OFFSET: 0x0042B4AE
// FUNCTION: fn_01376
bool StoreAssistant::RestoreAssistantBuying()
{
	NODBCSessionHandler Handler(DBNAME::character);
	SQLINTEGER cbInt = 0;
	int ZSID = g_serverInfo.GetLocalServerID();
	Handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &ZSID, 0, &cbInt);
	SQLRETURN ret = Handler.ExecDirect("{ call Usp_GetAssistantBuying(?) }");
	if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret)
	{
		if (SQL_NO_DATA != ret)
		{
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x759, NULL);
			Handler.Disconnect();
		}
		return false;  // 0x42b675
	}
	int GID = 0;
	__int64 zeny = 0;
	Handler.BindCol(1, SQL_C_SLONG, &GID, sizeof(GID), &cbInt);
	Handler.BindCol(2, SQL_C_UBIGINT, &zeny, sizeof(zeny), &cbInt);
	std::map<unsigned long, __int64> zenyList;  // by the employer's GID
	while ((ret = Handler.Fetch()) != SQL_NO_DATA)
	{
		switch (ret)
		{
		case SQL_SUCCESS:
		case SQL_SUCCESS_WITH_INFO:
			break;
		default:
			Handler.OutputErrorString("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\cstoreassistant.cpp", 0x778, NULL);
			Handler.Disconnect();
			return false;
		}
		if (zeny > 0)
			zenyList[GID] = zeny;
		GID = 0;
		zeny = 0;
	}
	int senderAID = 0;
	for (std::map<unsigned long, __int64>::iterator iter = zenyList.begin(); iter != zenyList.end(); ++iter)
		RODEX_SYSTEM::CRoDexMgr::GetObj()->SendAssistantZenyBack(senderAID++, iter->first, 0, false, iter->second);
	DeleteSavedBuying(ZSID);
	return true;
}

AmpStoreAssistantPermint::~AmpStoreAssistantPermint()
{
}

// OFFSET: 0x00410556
// FUNCTION: fn_00607
bool AmpStoreAssistantPermint::operator()()
{
	return m_pPC->GetErrorCount() < MAX_ERROR_TOLERANCE;
}
