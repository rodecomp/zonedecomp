// CPCItemInventoryMgr (base build: PCItemInventoryMgr.obj): a character's item lists, the pools they draw from, the
// packets about them. In parts, in the cut's order: the helpers of one part are static or in
// a namespace of their own and prefixed with the part's number.
#include "AegisChanges.h"
#include "GameNames.h"
#define _USE_32BIT_TIME_T  // time_t as the zone has it
#include "PCItemInventoryMgrIncludes.h"
#define g_characterMgr (*CCharacterMgr::GetObj())

#include "CStoreAssistant.h"
#include "MVPInfo.h"
#include "PreventDuplicateUse/CPCPreventDuplicateUseItemMgr.h"
// part 1 (inv40): the constructor and the inventory routing, Add, the DB formats, wear and take off, throw and pick up
#include "AsyncDBWork/NAsyncDBMgr.h"
#include "AsyncDBWork/Effect3rdUpdateAllADBWork.h"
#include <new>

extern int g_ForeignCode;  // ZoneProcess.cpp, no source
extern CItemLog g_itemLog;  // ItemLog.cpp's
void CopyEquipItemSlotInfo(EQUIPSLOTINFO* out_Slot, EQUIPSLOTINFO* in_Slot);
  // ZoneProcessStuff.cpp, no source

// the later zones compare a stack's size unsigned
#define MORE_THAN_30000(count) ((unsigned int)(count) > 30000)

// file-static, not in the anonymous namespace: the base build's PDB names it plain IsDamagedEquip

// OFFSET: 0x004F5ED3
// FUNCTION: fn_05597
static __declspec(noinline) bool IsDamagedEquip(IVItItem* p)  // the base calls it out of line from CountDamaged and RepairDamagedItem
{
	if (g_itpMgr.GetITP(p->m_ID) == NULL)
		return false;
	if (p->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return false;
	if (g_petDefaultValue.IsPetEgg(p->m_ID))
		return false;
	if (!p->m_isIdentified)
		return false;
	return ((IVItEquipItem*)p)->m_isDamaged;
}

#pragma pack(push, 1)
struct P1_STORECOUNT_PACKET
{
	short header;
	short count;
	short maxCount;
};
#pragma pack(pop)

namespace {

#pragma pack(push, 1)
// the packets this part sends (no struct of their own in the repo)
struct P1_HEADERONLY_PACKET
{
	short header;
	short length;
};
// ASB6: 32-bit positions, and the result counts the other way: 0 done, 1 not now (OnWearEquip), 2 failed
struct P1_WEAR_PACKET
{
	short header;
	unsigned short index;
	unsigned long wearLocation;
	unsigned short viewSprite;
	unsigned char result;
};
struct P1_TAKEOFF_PACKET
{
	short header;
	unsigned short index;
	unsigned long wearLocation;
	unsigned char result;
};
struct P1_PICKUP_ACT_PACKET
{
	short header;
	unsigned long srcId;
	unsigned long targetId;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	short damage;
	short count;
	unsigned char action;
	short leftDamage;
};
struct P1_PICKUP_FAIL_PACKET
{
	short header;
	unsigned long ITAID;
};
#pragma pack(pop)

// parameter IDs of CPC::GetParameterValue / UpdateParameterValue the cut uses that ZoneEnums.h lacks
enum
{
	P1_VAR_GROUPID = 0x51,
	P1_VAR_ISIDENTIFIED = 0x86,
	P1_VAR_ISDAMAGED = 0x85,
	P1_VAR_REFININGLEVEL = 0x87,
	P1_VAR_ITEM_SLOT1 = 0x48,
	P1_VAR_ITEM_SLOT2 = 0x49,
	P1_VAR_ITEM_SLOT3 = 0x4a,
	P1_VAR_ITEM_SLOT4 = 0x4b,
	P1_VAR_ARMORPROPERTY = 0x9a,
	P1_VAR_DEFPOWER_A = 0xc1,  // the four the equip changes refresh on the client
	P1_VAR_DEFPOWER_B = 0xc5,
	P1_VAR_ITEMDEFPOWER = 0x2d,
	P1_VAR_MDEFPOWER = 0x2f
};

// the fields the pick up reads, at the base build's offsets; ASB6 and ASB7 have other offsets and use CItem's functions
template <class T> inline T& P1_ItemField(CItem* item, int offset)
{
	return *(T*)((char*)item + offset);
}

}
  // namespace

// OFFSET: 0x004F1811
// FUNCTION: fn_05505
CPCItemInventoryMgr::CPCItemInventoryMgr()
	: m_owner(NULL)
{
}

// OFFSET: 0x004F199B
// FUNCTION: fn_05508
CPCItemInventoryMgr::~CPCItemInventoryMgr()
{
}

// OFFSET: 0x004F5C83
// FUNCTION: fn_05590
void CPCItemInventoryMgr::Init()
{
	m_owner = NULL;
	m_bodyItemParsing = 0;
	m_MCStoreUniqueID = 0;
	m_bodyItem.Init();
	m_bodyItem.SetOwner(this);
	m_cartItem.Init();
	m_cartItem.SetOwner(this);
	m_storeItem.Init();
	m_storeItem.SetOwner(this);
	m_exchangeItem.Init();
	m_exchangeItem.SetOwner(this);
	m_equipedItem.Init();
	m_equipedItem.SetOwner(this);
	m_mcStoreItem.Init();
	m_mcStoreItem.SetOwner(this);
	m_BuyingStore.Init();
	m_writeMail.Init();
	m_writeMail.SetOwner(this);
	m_readMail.Init();
	m_readMail.SetOwner(this);
	m_AuctionItem.Init();
	m_AuctionItem.SetOwner(this);
	m_swapEquip.clear();
	m_isSwapEquipChanged = false;
	m_swapEquipTime = 0;
	m_tempItemInventory.erase(m_tempItemInventory.begin(), m_tempItemInventory.end());
	SetExtendBodyItemSize(0);
}

// OFFSET: 0x00502CDD
// FUNCTION: fn_05689
void CPCItemInventoryMgr::Reset()
{
	m_bodyItem.Reset();
	m_cartItem.Reset();
	m_storeItem.Reset();
	m_exchangeItem.Reset();
	m_equipedItem.Reset();
	m_mcStoreItem.Reset();
	m_BuyingStore.Reset();
	m_writeMail.Clear();  // 0x502d35: m_readMail is not reset here in the original
	m_AuctionItem.Reset();
	m_tempItemInventory.erase(m_tempItemInventory.begin(), m_tempItemInventory.end());
}

// OFFSET: 0x00503942
// FUNCTION: fn_05708
void CPCItemInventoryMgr::SetMyOwner(CPC* owner)
{
	m_owner = owner;
}

// the later zones tell stacks apart by their unique number too
#define SEARCH_SAME_ITEM(items) items.SearchItem(ITID, ITGID, item->m_unique_identity_number)

// The parameter counts the item: whatever the lists do with it, it stays alive till the end of the call
// OFFSET: 0x004F1E73
// FUNCTION: fn_05516
IVItItem* CPCItemInventoryMgr::Add(CARItemPtr item, unsigned long type, WEARLOCATION desPos, int IsClientNotified,
	int IsFroceInsert)
{
	if (item.get() == NULL)
		return NULL;
	switch (item->GetType())
	{
	case INVENTORYITEMTYPE_NORMALITEM:
	case INVENTORYITEMTYPE_NORMALARROWITEM:
	case INVENTORYITEMTYPE_EQUIPITEM:
	case INVENTORYITEMTYPE_MONEYITEM:
	case INVENTORYITEMTYPE_QUESTITEM:
	case INVENTORYITEMTYPE_CASHPOINTITEM:
		break;
	default:
		return NULL;
	}
	const ITEMID ITID = item->GetID();
	const unsigned long ITGID = item->GetMakerGID();
	const int weight = g_itpMgr.GetItemWeight(ITID) * item->GetCount();
	CITP* itp = g_itpMgr.GetITP(item->GetID());
	const int ITType = itp != NULL ? itp->GetType() : -1;
	if (ITType == TYPE_QUEST)
	{
		if (type != 0)
			return NULL;
		IVItItem* tItem = m_bodyItem.SearchItemByID(ITID, false);
		if (tItem != NULL && MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
		{
			NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
			return NULL;
		}
		return m_bodyItem.Add(item, 0, 1);
	}
	switch (type)
	{
	case 0:
	{
		const int runeItemMaxCount = g_runeItemInfo.GetRuneItemMaxCount(ITID);
		if (runeItemMaxCount != 0)
		{
			int runecount = 0;
			GetJustBodyItemCount(ITID, runecount);
			if (item->GetCount() + runecount > runeItemMaxCount)
			{
				NotifyAckAddItemToBody(PICKUP_MAXCOUNT_LIMIT, NULL);
				return NULL;
			}
		}
		if (m_owner->GetBodyMaxItemWeight() < GetBodyItemWeight() + weight && desPos != 7 && IsFroceInsert == 0)
		{
			NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
			return NULL;
		}
		IVItItem* added;
		if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize())
		{
			IVItItem* tItem = m_bodyItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
			if (tItem != NULL)
			{
				const int tItemType = tItem->GetType();
				if (tItemType == INVENTORYITEMTYPE_NORMALITEM || tItemType == INVENTORYITEMTYPE_NORMALARROWITEM)
				{
					if (!MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
					{
						added = m_bodyItem.Add(item, 0, 1);
						if (IsClientNotified != 0)
							NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
						return added;
					}
					NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
					return NULL;
				}
			}
			NotifyAckAddItemToBody(PICKUP_OVERCOUNT, NULL);
			return NULL;
		}
		IVItItem* tItem = m_bodyItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
		if (tItem != NULL)
		{
			if (MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
			{
				NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
				return NULL;
			}
			item->m_isFavorite = tItem->m_isFavorite;
		}
		else if (ITType == TYPE_ARROW || ITType == TYPE_AMMO || ITType == TYPE_THROWWEAPON || ITType == TYPE_CANNONBALL)
		{
			IVItItem* arrow = GetEquipedArrow();
			if (arrow != NULL && ITID == arrow->GetID() && MORE_THAN_30000(arrow->GetCount() + item->GetCount()))
			{
				NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
				return NULL;
			}
		}
		added = m_bodyItem.Add(item, 0, 1);
		if (IsClientNotified != 0)
			NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
		if (g_petDefaultValue.IsPetEgg(ITID) == 1)
		{
			const int petDBKey = (int)item->GetUniqueIdentityNumV2();
			if (petDBKey != 0)
				InstanceCPetDB()->UpdateGID(petDBKey, m_owner->GetCharacterID());
		}
		return added;
	}
	case 1:
	{
		if (IsFroceInsert == 0 && m_owner->GetCartMaxItemWeight() < m_cartItem.GetWeight() + weight)
		{
			NotifyAckAddItemToCart(0, NULL);
			return NULL;
		}
		IVItItem* added;
		if (m_cartItem.GetSize() >= 100)
		{
			IVItItem* tItem = m_cartItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
			if (tItem != NULL)
			{
				const int tItemType = tItem->GetType();
				if (tItemType == INVENTORYITEMTYPE_NORMALITEM || tItemType == INVENTORYITEMTYPE_NORMALARROWITEM)
				{
					if (!MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
					{
						added = m_cartItem.Add(item, 0, 1);
						if (IsClientNotified != 0)
							NotifyAckAddItemToCart(0, item);
						NotifyCartItemCountInfo();
						return added;
					}
					NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
					return NULL;
				}
			}
			NotifyAckAddItemToCart(1, NULL);
			return NULL;
		}
		IVItItem* tItem = m_cartItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
		if (tItem != NULL && MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
		{
			NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
			return NULL;
		}
		added = m_cartItem.Add(item, 0, 1);
		if (IsClientNotified != 0)
			NotifyAckAddItemToCart(0, item);
		NotifyCartItemCountInfo();
		return added;
	}
	case 2:
	case 8:  // the guild storage
	case 11:
	{
		const int maxSize = m_owner->m_StoreMaxItemSize;
		bool bOver = false;
		if (maxSize <= m_storeItem.GetSize())
			bOver = true;
		if (IsFroceInsert != 0 && bOver == true)
		{
			if (m_storeItem.GetSize() < 600)
				bOver = false;
		}
		IVItItem* added;
		if (bOver == true)
		{
			IVItItem* tItem = m_storeItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
			if (tItem != NULL)
			{
				const int tItemType = tItem->GetType();
				if (tItemType == INVENTORYITEMTYPE_NORMALITEM || tItemType == INVENTORYITEMTYPE_NORMALARROWITEM)
				{
					if (!MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
					{
						added = m_storeItem.Add(item, 0, 1);
						if (IsClientNotified != 0)
						{
							NotifyAckAddItemToStore(item);
							NotifyStoreItemCountInfo(type);
						}
						return added;
					}
					NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
					return NULL;
				}
			}
			return NULL;
		}
		IVItItem* tItem = m_storeItem.SearchItem(ITID, ITGID, item->GetUniqueIdentityNumV2());
		if (tItem != NULL && MORE_THAN_30000(tItem->GetCount() + item->GetCount()))
		{
			NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
			return NULL;
		}
		added = m_storeItem.Add(item, 0, 1);
		if (IsClientNotified != 0)
		{
			NotifyAckAddItemToStore(item);
			NotifyStoreItemCountInfo(type);
		}
		return added;
	}
	case 3:
		if (ITID == 0 && item->GetType() == INVENTORYITEMTYPE_MONEYITEM)
		{
			m_exchangeItem.SetMoney(((IVItMoneyItem*)item.get())->m_money);
			return item.get();
		}
		if (m_exchangeItem.GetSize() >= 10)
		{
			if ((item->GetType() == INVENTORYITEMTYPE_NORMALITEM || item->GetType() == INVENTORYITEMTYPE_NORMALARROWITEM)
				&& m_exchangeItem.IsAlreadyExist(item) != 0)
				return m_exchangeItem.Add(item, 0, 1);
			return NULL;
		}
		return m_exchangeItem.Add(item, 0, 1);
	case 4:
	{
		IVItItem* pItem;
		switch (ITType)
		{
		case TYPE_ARROW:
		case TYPE_AMMO:
		case TYPE_THROWWEAPON:
		case TYPE_CANNONBALL:
			pItem = GetEquipedArrow();
			if (pItem != NULL && ITID == pItem->GetID())
			{
				pItem->SetCount(pItem->GetCount() + item->GetCount());
				m_equipedItem.PlusWeight(weight);
				RefreshItemWeight();
				goto case4_ret;
			}
			break;
		}
		if (m_equipedItem.IsEquipable(desPos, item, 0) == 0)
			return NULL;
		if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
			return NULL;
		pItem = m_equipedItem.Add(item, desPos, 1);
	case4_ret:
		return pItem;
	}
	case 5:
		if (m_mcStoreItem.GetSize() >= 10)
			return NULL;
		return m_mcStoreItem.Add(item, 0, 1);
	case 10:  // 0x4f266b: an item out of a mail
		return m_readMail.Add(item, 0, 1);
	case 7:
		if (ITID == 0 && item->GetType() == INVENTORYITEMTYPE_MONEYITEM)
		{
			m_AuctionItem.SetMoney(((IVItMoneyItem*)item.get())->m_money);
			return item.get();
		}
		if (m_AuctionItem.GetSize() < 1)
			return m_AuctionItem.Add(item, 0, 1);
		return NULL;
	}
	return NULL;
}


// the inventory argument is dead in the base build: both route to the body
// INLINED
static inline CARItemPtr EmptyItemPtr()
{
	return CARItemPtr(NULL);
}

// OFFSET: 0x005016E1
// FUNCTION: fn_05677
CARItemPtr CPCItemInventoryMgr::Remove(unsigned long where, short index, short count)
{
	switch (where)  // 0x5016e1: every list again
	{
	case 0:
		return m_bodyItem.Remove(index, count);
	case 1:
		return m_cartItem.Remove(index, count);
	case 2:
		return m_storeItem.Remove(index, count);
	case 3:
		return m_exchangeItem.Remove(index, count);
	case 4:
		return m_equipedItem.Remove(index, count);
	case 5:
		return m_mcStoreItem.Remove(index, count);
	case 7:
		return m_AuctionItem.Remove(index, count);
	}
	return EmptyItemPtr();
}

// OFFSET: 0x004F55D8
// FUNCTION: fn_05566
unsigned long CPCItemInventoryMgr::GetEquipLocationbyIndex(int index)
{
	IVItItem* item = m_equipedItem.SearchItemByIndex((short)index);
	return item != NULL ? item->GetWearState() : 0;
}

// 0x4f55b8
// OFFSET: 0x004F55B8
// FUNCTION: fn_05565
ITEMID CPCItemInventoryMgr::GetEquipITIDbyIndex(int index)
{
	IVItItem* item = m_equipedItem.SearchItemByIndex((short)index);
	return item != NULL ? item->GetID() : 0;
}

// OFFSET: 0x00502DE1
// FUNCTION: fn_05692
IVItItem* CPCItemInventoryMgr::SearchItem(unsigned long where, short index)
{
	switch (where)  // 0x502de1: every list again, mail and auction share one
	{
	case BODY:
		return m_bodyItem.SearchItemByIndex(index);
	case CART:
		return m_cartItem.SearchItemByIndex(index);
	case STORE:
		return m_storeItem.SearchItemByIndex(index);
	case EXCHANGE:
		return m_exchangeItem.SearchItemByIndex(index);
	case EQUIPMENT:
		return m_equipedItem.SearchItemByIndex(index);
	case MCSTORE:
		return m_mcStoreItem.SearchItemByIndex(index);
	case MAIL:
	case AUCTION:
		return m_AuctionItem.SearchItemByIndex(index);
	}
	return NULL;
}

// OFFSET: 0x00502E51
// FUNCTION: fn_05693
const std::vector<int> CPCItemInventoryMgr::SearchItemByID(unsigned long where, const std::vector<int>& ITIDList)
{
	std::vector<int> result;
	result.clear();
	for (std::vector<int>::const_iterator it = ITIDList.begin(); it != ITIDList.end(); ++it)
	{
		IVItItem* item = NULL;
		switch (where)
		{
		case 0: item = m_bodyItem.SearchItemByID(*it, false); break;
		case 1: item = m_cartItem.SearchItemByID(*it, false); break;
		case 2: item = m_storeItem.SearchItemByID(*it, false); break;
		case 3: item = m_exchangeItem.SearchItemByID(*it, false); break;
		case 4: item = m_equipedItem.SearchItemByID(*it, false); break;
		case 5: item = m_mcStoreItem.SearchItemByID(*it, false); break;
		case 7: item = m_mcStoreItem.SearchItemByID(*it, false); break;
		}
		if (item != NULL)
			result.push_back(*it);
	}
	return result;
}

// OFFSET: 0x00502F03
// FUNCTION: fn_05694
IVItItem* CPCItemInventoryMgr::SearchItemByID(unsigned long where, ITEMID ITID)
{
	switch (where)
	{
	case 0:
		return m_bodyItem.SearchItemByID(ITID, false);
	case 1:
		return m_cartItem.SearchItemByID(ITID, false);
	case 2:
		return m_storeItem.SearchItemByID(ITID, false);
	case 3:
		return m_exchangeItem.SearchItemByID(ITID, false);
	case 4:
		return m_equipedItem.SearchItemByID(ITID, false);
	case 5:
		return m_mcStoreItem.SearchItemByID(ITID, false);
	case 7:
		return m_mcStoreItem.SearchItemByID(ITID, false);
	}
	return NULL;
}

// OFFSET: 0x004FF1FB
// FUNCTION: fn_05661
bool CPCItemInventoryMgr::ParseDBFmtBodyItemData(int in_Length, const unsigned char* in_pData)
{
	m_owner->m_characterInfo.weapon = 0;
	m_owner->m_characterInfo.accessory = 0;
	if (in_Length > 2)
	{
		m_bodyItemParsing = 1;
		if (m_owner->m_pcItem.ParseItem((const char*)in_pData, (short)in_Length) != 0)
		{
			m_bodyItemParsing = 0;
			RefreshItemWeight();
			return true;
		}
		else
		{
			Request request;
			request.SetID(0);
			request.par1 = (int)in_pData;
			request.par2 = in_Length;
			PASERRET::enumError error = Parse(&request, false, false, false);
			m_bodyItemParsing = 0;
			if (error != 0)
			{
				m_owner->m_isValid = 0;
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 1818, 4, timeGetTime());
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 1819, "Load Body Item");
				return false;
			}
			RefreshItemWeight();
		}
	}
	else if (in_Length == 0)
	{
		const int weaponID = JT_DO_SUMMONER == m_owner->m_characterInfo.job ? 0x691 : 1201;
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(weaponID, 1);
		if (item == NULL || item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
			return false;
		item->m_count = 1;
		item->m_ID = weaponID;
		item->m_isIdentified = true;
		m_bodyItem.Add(item, 0, 1);
		m_equipedItem.Add(m_bodyItem.Remove(item->GetIndex(), 1), 2, 1);
		CARItemPtr armor = CRecycleARItemMgr::GetObj()->AllocInventoryItem(2301, 1);
		if (armor == NULL || armor->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
			return false;
		armor->m_count = 1;
		armor->m_ID = 2301;
		armor->m_isIdentified = true;
		m_bodyItem.Add(armor, 0, 1);
		m_equipedItem.Add(m_bodyItem.Remove(armor->GetIndex(), 1), 0x10, 1);
	}
	else if (in_Length != 2)
		return false;
	return true;
}

// OFFSET: 0x004FF496
// FUNCTION: fn_05662
bool CPCItemInventoryMgr::ParseDBFmtCartItemData(int in_Length, const unsigned char* in_pData)
{
	if (m_cartItem.IsCartOn() != 0)
		return false;
	if (in_Length == -1)
		return false;
	m_cartItem.SetCartOnFlag(1);
	if (in_Length == 0)
	{
		P1_HEADERONLY_PACKET outpacket;
		outpacket.header = 0x123;
		outpacket.length = 4;
		m_owner->Send(4, (char*)&outpacket);
		NotifyCartItemCountInfo();
		return true;
	}
	if (in_Length == 2)
	{
		P1_HEADERONLY_PACKET outpacket;
		outpacket.header = 0x123;
		outpacket.length = 4;
		m_owner->Send(4, (char*)&outpacket);
		NotifyCartItemCountInfo();
		return true;
	}
	if (m_owner->m_pcItem.ParseCartItem((const char*)in_pData, (short)in_Length) == 0)
	{
		Request request;
		request.SetID(2);
		request.par1 = (int)in_pData;
		request.par2 = in_Length;
		if (Parse(&request, false, false, false) != 0)
		{
			m_cartItem.SetCartOnFlag(0);
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x7ce, 4, timeGetTime());
			return false;
		}
	}
	NotifyItemInfo(1);
	return true;
}

// OFFSET: 0x004FF6D0
// FUNCTION: fn_05665
void CPCItemInventoryMgr::ParseDBFmtStoreItemData(int in_Length, const unsigned char* in_pData, int in_StoreNumber,
	const std::string in_StoreName)
{
	if (IsStoreOpen() == 1)
		return;
	if (m_owner->IsGuildStoreOpen() == true || in_Length == -1)
		return;
	m_storeItem.Reset();
	m_storeItem.SetStoreNumber(in_StoreNumber);
	m_storeItem.SetStoreName(in_StoreName);
	m_storeItem.SetStoreOpenFlag(1);
	switch (in_Length)
	{
	case 0:
	case 2:  // an empty storage is listed as well: the list carries the storage's name
		break;
	default:
		if (m_owner->m_pcItem.ParseStoredItem((const char*)in_pData, (short)in_Length) == 0)
		{
			Request request;
			request.SetID(1);
			request.par1 = (int)in_pData;
			request.par2 = in_Length;
			if (Parse(&request, false, false, false) != 0)
			{
				m_storeItem.SetStoreOpenFlag(0);
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x8be, 4, timeGetTime());
				return;
			}
		}
		break;
	}
	NotifyItemInfo(2);  // the count and the achievements come at the list's end (0x4f1dc1)
}

// 0x4ff57e: the storage's items are the guild's, and the store's own open flag stays 0
// OFFSET: 0x004FF57E
// FUNCTION: fn_05663
void CPCItemInventoryMgr::ParseDBFmtGuildStoreItemData(int in_Length, const unsigned char* in_pData)
{
	if (IsStoreOpen() == 1 || in_Length == -1)
		return;
	m_storeItem.Reset();
	m_owner->m_isGuildStoreOpen = true;
	switch (in_Length)
	{
	case 0:
	case 2:
		break;
	default:
		if (m_owner->m_pcItem.ParseStoredItem((const char*)in_pData, (short)in_Length) == 0)
		{
			Request request;
			request.par1 = (int)in_pData;
			request.SetID(1);
			request.par2 = in_Length;
			if (Parse(&request, false, false, false) != 0)
			{
				m_owner->m_isGuildStoreOpen = false;
				m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 2047, 4, timeGetTime());
				return;
			}
		}
		break;
	}
	NotifyItemInfo(8);
}

// OFFSET: 0x004F91EE
// FUNCTION: fn_05625
void CPCItemInventoryMgr::NotifyStoreItemCountInfo(int in_Type)
{
	if (in_Type == 2)
	{
		P1_STORECOUNT_PACKET outpacket = { 0 };
		outpacket.header = 0xf2;
		outpacket.count = (short)m_storeItem.GetSize();
		outpacket.maxCount = (short)m_owner->m_StoreMaxItemSize;
		m_owner->Send(6, (char*)&outpacket);
	}
	else if (in_Type == 8)
	{
		const int level = m_owner->GetGuildSkillLevel(SKID_GD_GUILD_STORAGE);
		const int maxCount = g_skillTypeInfoMgr.SendMsg(NULL, SKID_GD_GUILD_STORAGE, SM_GETINFO_SKILL, level, 0, 0, MSGpar::CVar());
		P1_STORECOUNT_PACKET outpacket = { 0 };
		outpacket.header = 0xf2;
		outpacket.count = (short)m_storeItem.GetSize();
		outpacket.maxCount = (short)maxCount;
		m_owner->Send(6, (char*)&outpacket);
	}
}

// the version the readers (ParseV4, DBValueParserV4) get back, with the records of GetAllItemWithDBFormat
static const unsigned short P1_ITEM_DB_VERSION = 6;  // 0x4f533b: the records with 32-bit item numbers


// OFFSET: 0x004F53F9
// FUNCTION: fn_05560
void CPCItemInventoryMgr::GetCartItemDBFormat(CItemDBFmtBuffer& out_Buffer)
{
	out_Buffer.Add(P1_ITEM_DB_VERSION);
	m_cartItem.GetAllItemWithDBFormat(out_Buffer, false);
	m_mcStoreItem.GetAllItemWithDBFormat(out_Buffer, false);
}

// OFFSET: 0x004F5A0A
// FUNCTION: fn_05584
void CPCItemInventoryMgr::GetStoreItemDBFormat(CItemDBFmtBuffer& out_Buffer)
{
	out_Buffer.Add(P1_ITEM_DB_VERSION);
	m_storeItem.GetAllItemWithDBFormat(out_Buffer, false);
}

// OFFSET: 0x004F5327
// FUNCTION: fn_05556
void CPCItemInventoryMgr::GetBodyItemDBFormat(CItemDBFmtBuffer& out_Buffer)
{
	out_Buffer.Add(P1_ITEM_DB_VERSION);
	m_bodyItem.GetAllItemWithDBFormat(out_Buffer, false);
	m_equipedItem.MoveBack_NORMALARROWITEM();
	m_equipedItem.GetAllItemWithDBFormat(out_Buffer, false);
	m_exchangeItem.GetAllItemWithDBFormat(out_Buffer, false);
}

// OFFSET: 0x00502D52
// FUNCTION: fn_05690
int CPCItemInventoryMgr::Save(Request* request)
{
	if (m_owner->m_isValid == 0)
		return 0;
	switch (request->GetID())
	{
	case 3:
		m_owner->AsyncSaveBodyItem();
		break;
	case 4:
		m_owner->AsyncSaveStore(true);
		break;
	case 21:
		m_owner->AsyncSaveGuildStore(true);
		break;
	case 5:
		m_owner->AsyncSaveCart();
		break;
	default:
		return 0;
	}
	return 1;
}

// ASB6 0x4a8dae: as the base build's, but the answer is ZC_ACK_WEAR_EQUIP_V5, weapons end EFST_P_ALTER too, and
// ammunition gets the same answer as the rest instead of NotifyActionFailure(3).
// OFFSET: 0x004FEABF
// FUNCTION: fn_05658
void CPCItemInventoryMgr::OnWearItem(short index, WEARLOCATION wearLocation)
{
	P1_WEAR_PACKET outpacket = {0};
	outpacket.header = HEADER_ZC_ACK_WEAR_EQUIP_V5;
	outpacket.index = index;
	outpacket.result = 0;
	if (m_owner->GetState() == CHARACTER_STATE_DEAD)
	{
		outpacket.result = 2;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	if (m_owner->m_exchangeItemInfo.AID != 0)
		m_owner->CancelExchangeItem();
	IVItItem* item = m_bodyItem.SearchItemByIndex(index);
	if (item == NULL)
	{
		outpacket.result = 2;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
	{
		outpacket.result = 2;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	switch (itp->GetType())
	{
	case TYPE_ARMOR:
	case TYPE_ARMORTM:
	case TYPE_ARMORTB:
	case TYPE_ARMORMB:
	case TYPE_ARMORTMB:
		outpacket.viewSprite = itp->GetClass();
		break;
	default:
		outpacket.viewSprite = 0;
		break;
	}
	if (itp->GetType() == TYPE_ARMORTB && !g_itpMgr.IsCostumeItem(wearLocation))
		wearLocation = LOCATION_HEAD_TB;
	if (m_equipedItem.IsEquipable(wearLocation, item, 0) != 0)
	{
		if ((wearLocation & LOCATION_RARM) != 0)
		{
			if (m_owner->GetEffective(EFST_KAGEMUSYA, 0) != 0)
				m_owner->ResetEffective(EFST_KAGEMUSYA, 0);
		}
		if ((wearLocation & LOCATION_RARM) != 0)
		{
			if (m_owner->GetEffective(EFST_P_ALTER, 0) != 0)
				m_owner->ResetEffective(EFST_P_ALTER, 0);
		}
		switch (itp->GetType())
		{
		case TYPE_BOW:
		case TYPE_BOTHHAND:
		case TYPE_GUN:
			wearLocation = itp->GetLocation(m_owner->m_characterInfo.job);
			break;
		case TYPE_ARROW:
		case TYPE_AMMO:
		case TYPE_THROWWEAPON:
		case TYPE_CANNONBALL:
			{
				wearLocation = LOCATION_ARROW;
				CARItemPtr arrow = m_bodyItem.Remove(index, item->m_count);
				if (arrow != NULL)
				{
					m_equipedItem.Add(arrow, wearLocation, 1);
					m_owner->UpdateParameterValue(P1_VAR_DEFPOWER_A, 0);
					m_owner->NotifyArrowEquiped(index);
					if (m_owner->GetEffective(EFST_P_ALTER, 0) != 0)
						m_owner->ResetEffective(EFST_P_ALTER, 0);
				}
				outpacket.result = 0;
				outpacket.wearLocation = wearLocation;
				m_owner->Send(sizeof(outpacket), (char*)&outpacket);
				return;
			}
		}
		outpacket.result = 0;
		outpacket.wearLocation = wearLocation;
	}
	else
	{
		do
		{
			if (m_owner->m_pcSkill.GetSkillLevel(SKID_MB_B_EQUIP, 0) != 0)
			{
				if ((wearLocation & LOCATION_RARM) != 0)
					goto petWear;
				outpacket.wearLocation = wearLocation;
				outpacket.result = 0;
				TakeOffEquip(wearLocation);
				break;
			}
			if (CPC::GetCategorySecondJob(m_owner->m_characterInfo.job) == JT_SUPERNOVICE)
			{
				unsigned short ItemClass = itp->GetClass();
				if (m_owner->GetEffective(EFST_SOULLINK, 0) != 0 && m_owner->m_characterInfo.clevel >= 90
					&& (wearLocation == LOCATION_HEAD || (wearLocation >= 0x100 && wearLocation < 0x8000)))
				{
					outpacket.wearLocation = wearLocation;
					outpacket.result = 0;
					TakeOffEquip(wearLocation);
					break;
				}
				if (m_owner->GetEffective(EFST_SOULLINK, 0) != 0 && m_owner->m_characterInfo.clevel >= 96
					&& itp->GetItemLevel() == 4
					&& (ItemClass == 1 || ItemClass == 2 || ItemClass == 6 || ItemClass == 7 || ItemClass == 8
						|| ItemClass == 10 || ItemClass == 0x17))
				{
					outpacket.result = 0;
					outpacket.wearLocation = wearLocation;
					if (itp->GetType() == TYPE_BOTHHAND)
					{
						TakeOffEquip(LOCATION_LARM);
						TakeOffEquip(LOCATION_RARM);
					}
					else
						TakeOffEquip(wearLocation);
					break;
				}
			}
petWear:
			outpacket.result = 2;
			if (m_owner->IsPetWearable(item->m_ID) != 0)
			{
				m_owner->OnUsePetAcc(item->m_ID);
				return;
			}
		} while (false);
	}
	if (outpacket.result == 0)
	{
		CARItemPtr removed = m_bodyItem.Remove(index, 1);
		if (removed.get() != NULL)
		{
			m_equipedItem.Add(removed, wearLocation, 1);
			if (IsSwapEquipItem((unsigned short)index, false))
				RemoveSwapEquip(index);
			if ((itp->GetType() == TYPE_ARMOR || itp->GetType() == TYPE_ARMORTM || itp->GetType() == TYPE_ARMORTB
					|| itp->GetType() == TYPE_ARMORMB || itp->GetType() == TYPE_ARMORTMB)
				&& g_itpMgr.IsCostumeItem(wearLocation))
			{
				m_owner->Send(sizeof(outpacket), (char*)&outpacket);
				return;
			}
			m_owner->UpdateParameterValue(P1_VAR_DEFPOWER_A, 0);
			m_owner->UpdateParameterValue(P1_VAR_DEFPOWER_B, 0);
			m_owner->UpdateParameterValue(P1_VAR_ITEMDEFPOWER, 0);
			m_owner->UpdateParameterValue(P1_VAR_MDEFPOWER, 0);
		}
		else
			outpacket.result = 2;
	}
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00503C71
// FUNCTION: fn_05713
void CPCItemInventoryMgr::TakeOffEquip(unsigned long wearLocation)
{
	if (wearLocation == LOCATION_HEAD_TMB)
	{
		m_equipedItem.TakeOffEquipItem(0x100);
		m_equipedItem.TakeOffEquipItem(0x200);
		m_equipedItem.TakeOffEquipItem(1);
	}
	else if (wearLocation == LOCATION_HEAD_MB)
	{
		m_equipedItem.TakeOffEquipItem(0x200);
		m_equipedItem.TakeOffEquipItem(1);
	}
	else if (wearLocation == LOCATION_HEAD_TM)
	{
		m_equipedItem.TakeOffEquipItem(0x100);
		m_equipedItem.TakeOffEquipItem(0x200);
	}
	else if (wearLocation == LOCATION_HEAD_TB)
	{
		m_equipedItem.TakeOffEquipItem(0x100);
		m_equipedItem.TakeOffEquipItem(1);
	}
	if (wearLocation == LOCATION_COSTUME_HEAD_TMB)
	{
		m_equipedItem.TakeOffEquipItem(0x400);
		m_equipedItem.TakeOffEquipItem(0x800);
		m_equipedItem.TakeOffEquipItem(0x1000);
		return;
	}
	if (wearLocation == LOCATION_COSTUME_HEAD_MB)
	{
		m_equipedItem.TakeOffEquipItem(0x800);
		m_equipedItem.TakeOffEquipItem(0x1000);
		return;
	}
	if (wearLocation == LOCATION_COSTUME_HEAD_TM)
	{
		m_equipedItem.TakeOffEquipItem(0x400);
		m_equipedItem.TakeOffEquipItem(0x800);
		return;
	}
	if (wearLocation == LOCATION_COSTUME_HEAD_TB)
	{
		m_equipedItem.TakeOffEquipItem(0x400);
		m_equipedItem.TakeOffEquipItem(0x1000);
		return;
	}
	m_equipedItem.TakeOffEquipItem(wearLocation);
}

// ASB6 0x4b678b: the arrow comes off if there is no weapon or the weapon has another ammunition group.
// OFFSET: 0x004F96A0
// FUNCTION: fn_05628
void CPCItemInventoryMgr::CheckArrow()
{
	CITP* arrow = m_equipedItem.GetITPEquipedArrow();
	CITP* weapon = m_equipedItem.GetITPEquipedWeapon();
	if (m_equipedItem.GetITPEquipedArrow() == NULL)
		return;
	if (weapon != NULL && arrow->m_ammoGroup == weapon->m_ammoGroup)
		return;
	switch (arrow->m_ammoGroup)
	{
	case 1:
	case 2:
	case 3:
		TakeOffEquip(LOCATION_ARROW);
		break;
	}
}

// ASB6 0x4a936d: the special items' messages went to CPCEquipedItemIV::Remove, and arrows end EFST_P_ALTER.
// OFFSET: 0x004FC66E
// FUNCTION: fn_05652
void CPCItemInventoryMgr::OnTakeOffEquip(short index)
{
	P1_TAKEOFF_PACKET outpacket = {0};
	outpacket.header = HEADER_ZC_ACK_TAKEOFF_EQUIP_V5;
	outpacket.index = index;
	if (m_owner->m_exchangeItemInfo.AID != 0)
		m_owner->CancelExchangeItem();
	IVItItem* item = m_equipedItem.SearchItemByIndex(index);
	if (item == NULL)
	{
		outpacket.result = 2;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
	{
		outpacket.result = 2;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	outpacket.result = 0;
	if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		outpacket.wearLocation = item->GetWearState();
		if ((outpacket.wearLocation & (LOCATION_RARM | LOCATION_LARM)) != 0)
		{
			if (m_equipedItem.GetITPEquipedArrow() != NULL)
			{
				switch (m_equipedItem.GetITPEquipedArrow()->m_ammoGroup)
				{
				case 1:
				case 2:
				case 3:
					TIME_EVENT_NOTIFY::CTimeEventNotifyMgr::GetObj()->AddEvent(100, TIME_EVENT_NOTIFY::EVENT_CHECK_ARROW, m_owner->GetAccountID(), 0, 0, 0, 0);
					break;
				}
			}
		}
		if ((outpacket.wearLocation & LOCATION_RARM) != 0)
		{
			if (m_owner->GetEffective(EFST_AURABLADE, 0) != 0)
				m_owner->ResetEffective(EFST_AURABLADE, 0);
			m_owner->ResetEffective(EFST_POISONINGWEAPON, 0);
			m_owner->ResetEffective(EFST_FEARBREEZE, 0);
			if (m_owner->GetEffective(EFST_EDP, 0) != 0)
				m_owner->ResetEffective(EFST_EDP, 0);
			if (m_owner->GetEffective(EFST_STRIKING, 0) != 0)
				m_owner->ResetEffective(EFST_STRIKING, 0);
			if (m_owner->GetEffective(EFST_KAGEMUSYA, 0) != 0)
				m_owner->ResetEffective(EFST_KAGEMUSYA, 0);
		}
		m_bodyItem.Add(m_equipedItem.Remove(index, 1), 0, 0);
		if ((outpacket.wearLocation & LOCATION_RARM) != 0)
			m_owner->ResetEffective(EFST_CRUSHSTRIKE, 0);
		if ((outpacket.wearLocation & LOCATION_RARM) != 0)
			m_owner->ResetEffective(EFST_P_ALTER, 0);
	}
	else if (item->GetType() == INVENTORYITEMTYPE_NORMALARROWITEM)
	{
		outpacket.wearLocation = item->GetWearState();
		m_bodyItem.Add(m_equipedItem.Remove(index, item->m_count), 0, 0);
		m_owner->ResetEffective(EFST_P_ALTER, 0);
	}
	if (outpacket.result == 0)
	{
		if (TYPE_ARMOR == itp->GetType() || 11 == itp->GetType() || 12 == itp->GetType() || 13 == itp->GetType()
			|| 14 == itp->GetType())  // the armour places TYPE_ARMORTM to TYPE_ARMORTMB
		{
			if (g_itpMgr.IsCostumeItem(outpacket.wearLocation))
			{
				m_owner->Send(sizeof(outpacket), (char*)&outpacket);
				return;
			}
			if (itp->GetLocation(m_owner->m_characterInfo.job) == 0x10)
				m_owner->UpdateParameterValue(P1_VAR_ARMORPROPERTY, 0);
		}
		m_owner->UpdateParameterValue(P1_VAR_DEFPOWER_A, 0);
		m_owner->UpdateParameterValue(P1_VAR_DEFPOWER_B, 0);
		m_owner->UpdateParameterValue(P1_VAR_ITEMDEFPOWER, 0);
		m_owner->UpdateParameterValue(P1_VAR_MDEFPOWER, 0);
	}
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x00503C66
// FUNCTION: fn_05712
void CPCItemInventoryMgr::TakeOffAllEquip()
{
	m_equipedItem.TakeOffAllEquip();
}

// OFFSET: 0x004F5B16
// FUNCTION: fn_05587
IVItItem* CPCItemInventoryMgr::GetThrowItem(short in_Index, short in_Count, int in_ThrowType)
{
	if (m_owner == NULL)
		return NULL;
	if (m_owner->m_PersonalInfo.isPCBang == 1 && g_ForeignCode == 2 && m_owner->m_PersonalInfo.PremiumType == 0)
		return NULL;
	if (in_ThrowType != 1 && m_owner->GetState() == CHARACTER_STATE_DEAD)
		return NULL;
	if (m_owner->m_mapRes == NULL || m_owner->IsItemMovable() == 0)
		return NULL;
	IVItItem* item = m_bodyItem.SearchItemByIndex(in_Index);
	if (item == NULL || ConvertPet(item) != NULL)
		return NULL;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
		return NULL;
	if ((item->IsMovable() & 1) != 0)
		return NULL;
	if (TYPE_QUEST == itp->GetType() || itp->IsCashItem() == true)
		return NULL;
	if (g_zoneScript.CheckAccount((m_owner)->GetAccountName(), (m_owner)->GetAccountID(), 0x10) == 1)
		return NULL;
	return item;
}

// OFFSET: 0x004FC9BB
// FUNCTION: fn_05653
CItem* CPCItemInventoryMgr::OnThrowItem(short index, short count, int type)
{
	if (m_owner->CheckRestraintTrade("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0xdc4))
		return NULL;
	IVItItem* thrown = GetThrowItem(index, count, type);
	if (thrown == NULL)
		return NULL;
	CITP* itp = g_itpMgr.GetITP(thrown->m_ID);
	if (itp == NULL)
		return NULL;
	if (IsSwapEquipItem((unsigned short)index, true))
		return NULL;
	CARItemPtr item = m_bodyItem.Remove(index, count);
	if (item == NULL)
		return NULL;
	ITEM_INFO itemInfo;
	itemInfo.mapRes = m_owner->m_mapRes;
	itemInfo.count = item->m_count;
	itemInfo.IsIdentified = item->m_isIdentified;
	itemInfo.unique_identity_numberV2 = item->m_unique_identity_number;
	itemInfo.hire_expire_date = item->m_hire_expire_date;
	itemInfo.hasOption = item->HasRandomOption();
	*(ITEM_RANDOM_OPTIONS*)itemInfo.option = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
	if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		IVItEquipItem* equipItem = (IVItEquipItem*)item.get();
		itemInfo.IsDamaged = equipItem->m_isDamaged;
		itemInfo.RefiningLevel = equipItem->GetRefiningLevel();
		CopyEquipItemSlotInfo(&itemInfo.slot, &equipItem->m_slotInfo);
	}
	else
	{
		itemInfo.IsDamaged = false;
		itemInfo.RefiningLevel = 0;
		memcpy_s(&itemInfo.slot, sizeof(itemInfo.slot), &item->m_slotInfo, sizeof(itemInfo.slot));
	}
	int x;
	int y;
	m_owner->GetParameterValue(VAR_CURXPOS, x);
	m_owner->GetParameterValue(VAR_CURYPOS, y);
	itemInfo.mapRes->GetRandomPos(x, y, 1, 3, 0);
	itemInfo.xPos = x;
	itemInfo.yPos = y;
	CItem* dropedItem = CCharacterMgr::GetObj()->CreateItem(itp, &itemInfo);
	if (dropedItem != NULL)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_THROWITEM, m_owner, NULL, item, 0, itemInfo.count, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		FreeInventoryItem(item);
		m_owner->NotifyItemThrowed(index, count);
		m_owner->AsyncSaveBodyItem();
	}
	else
		m_bodyItem.Add(item, 0, 0);
	return dropedItem;
}

// OFFSET: 0x004FAE00
// FUNCTION: fn_05645
void CPCItemInventoryMgr::OnPickUpItem(unsigned long ITAID)
{
	if (m_owner->IsPickable() == 0)
	{
		NotifyAckAddItemToBody(PICKUP_FAILED, NULL);
		return;
	}
	CCharacter* ch = CCharacterMgr::GetObj()->FindCharacter(ITAID, 2);
	if (ch != NULL)
	{
		CItem* dropped = (CItem*)ch;
		int PartyID;
		if (dropped->GetPickableType() == 1 && (PartyID = (int)dropped->GetPickablePARTYID()) != 0)
		{
			int myPartyID = 0;
			m_owner->GetParameterValue(P1_VAR_GROUPID, myPartyID);
			if (myPartyID != PartyID)
			{
				NotifyAckAddItemToBody(PICKUP_REFUSED_TIME, NULL);
				return;
			}
		}
		else if (dropped->IsPickUpable(m_owner->GetAccountID()) == 0)
		{
			NotifyAckAddItemToBody(PICKUP_REFUSED_TIME, NULL);
			return;
		}
		const int divisionRule = m_owner->m_characterInfo.PartyItemDivisionRule;
		if (divisionRule != 0 && m_owner->m_groupMember.size() > 1)
		{
			RandomDivision(dropped);
			return;
		}
		int otherXPos = 0;
		int otherYPos = 0;
		ch->GetParameterValue(VAR_CURXPOS, otherXPos);
		ch->GetParameterValue(VAR_CURYPOS, otherYPos);
		int myXpos = 0;
		int myYpos = 0;
		m_owner->GetParameterValue(VAR_CURXPOS, myXpos);
		m_owner->GetParameterValue(VAR_CURYPOS, myYpos);
		int mapID = 0;
		ch->GetParameterValue(VAR_MAPID, mapID);
		if (mapID != m_owner->m_characterInfo.mapID)
			return;
		if (abs(otherXPos - myXpos) >= 5 || abs(otherYPos - myYpos) >= 5)
			return;
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(dropped->GetITID(), dropped->GetCount());
		if (item.get() == NULL)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 3718, 4, timeGetTime());
			return;
		}
		int identifyflag = 0;
		ch->GetParameterValue(P1_VAR_ISIDENTIFIED, identifyflag);
		item->m_isIdentified = identifyflag != 0;
		int slot1 = 0;
		int slot2 = 0;
		int slot3 = 0;
		int slot4 = 0;
		ch->GetParameterValue(P1_VAR_ITEM_SLOT1, slot1);
		ch->GetParameterValue(P1_VAR_ITEM_SLOT2, slot2);
		ch->GetParameterValue(P1_VAR_ITEM_SLOT3, slot3);
		ch->GetParameterValue(P1_VAR_ITEM_SLOT4, slot4);
		EQUIPSLOTINFO slotinfo;
		slotinfo.info[0] = (ITEMID)slot1;
		slotinfo.info[1] = (ITEMID)slot2;
		slotinfo.info[2] = (ITEMID)slot3;
		slotinfo.info[3] = (ITEMID)slot4;
		item->m_slotInfo = slotinfo;
		item->SetUniqueIdentityNumV2(dropped->UniqueID());
		item->SetHireExpireDate(dropped->GetHireExpireDate());
		item->SetRandomOption(dropped->GetOption());
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			int isdamaged;
			ch->GetParameterValue(P1_VAR_ISDAMAGED, isdamaged);
			int refininglevel;
			ch->GetParameterValue(P1_VAR_REFININGLEVEL, refininglevel);
			IVItEquipItem* equipItem = (IVItEquipItem*)item.get();
			equipItem->m_isDamaged = isdamaged != 0;
			equipItem->m_refiningLevel = (unsigned char)refininglevel;
		}
		if (Add(item, 0, 0, 1, 0) != NULL)
		{
			NotifyPickUpToParty(item);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_PICKUPITEM, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			if (*dropped->GetDropMonsterName() != 0
				&& InstanceCBroadCastingSpecialItemListMgr()->IsBroadCast(dropped->GetITID()))
			{
				CVarLenPacketPtr<PACKET_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN, 0x18> packet;
				packet->PacketType = HEADER_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN;
				packet->type = 1;
				packet->ITID = dropped->GetITID();
				bool isMask = CGVar::GetObj()->m_bIsMaskPlayerNameBSI;
				std::vector<char> charmarkname = GetMarkingName(m_owner->m_characterInfo.characterName, isMask);
				unsigned char charmarknamelength = (unsigned char)charmarkname.size();
				packet.add(&charmarknamelength, 1);
				packet.add((unsigned char*)&charmarkname[0], charmarknamelength);
				std::vector<char> monstername = GetMarkingName(dropped->GetDropMonsterName(), false);
				unsigned char monsternamelength = (unsigned char)monstername.size();
				packet.add(&monsternamelength, 1);
				packet.add((unsigned char*)&monstername[0], monsternamelength);
				packet->PacketLength = (short)packet.size();
				C2InterServerClient::GetObj()->Send(packet->PacketLength, (char*)packet);
			}
			if (*dropped->GetDropMonsterName() != 0)  // 0x4fb34d: a monster dropped it
			{
				CITP* itp = g_itpMgr.GetITP(dropped->GetITID());
				if (itp != NULL)
				{
					UpdateAchievement(m_owner, ACHEVENT_PICK_ITEM_PRICE, 1, itp->m_price);
					if (g_mvpInfo.GetInfo(dropped->GetDropMonsterJob()) != NULL && TYPE_CARD == itp->GetType())
						UpdateAchievement(m_owner, ACHEVENT_PICKUP_BOSS_CARD, 1);
				}
			}
			RefreshItemWeight();
			P1_PICKUP_ACT_PACKET outpacket2;
			outpacket2.header = 0x8a;
			outpacket2.startTime = timeGetTime();
			outpacket2.srcId = m_owner->GetAccountID();
			outpacket2.targetId = ch->GetAccountID();
			outpacket2.action = ACTION_ITEMPICKUP;
			m_owner->Send(0x1d, (char*)&outpacket2);
			m_owner->MultiCast((char*)&outpacket2, 0x1d);
			CCharacterMgr::GetObj()->RemoveCharacter(ch);
			return;
		}
	}
}

// Effect3rd::UpdateAll sits in this unit's range in the cut: it saves all of a player's effects and tells the player
// when the work is queued.
namespace Effect3rd
{
// OFFSET: 0x00503D89
// FUNCTION: fn_05715
inline void UpdateAll(CPC* in_cpPlayer)
{
	typedef void (__thiscall* P1_OnMsg)(CPC*, int, int, int, int, unsigned long, int , bool, int);
	CEffect3rdUpdateAllADBWork* cpWork = new (std::nothrow) CEffect3rdUpdateAllADBWork(in_cpPlayer->GetAccountID(), in_cpPlayer->GetCharacterID());
	if (cpWork == NULL)
		return;
	in_cpPlayer->GetEfstListDBFmt_And_UpdateResetFlag(cpWork->m_List, false);
	if (!NAsyncDBMgr::GetObj()->RequestWork(cpWork))
	{
		delete cpWork;
		return;
	}
	int type = cpWork->GetType();
	int identity = cpWork->GetIdentity();
	// the cut calls the player's virtual at +0x84 (the message handler) with 0x120, 0x9c40, identity, type, now, 0
	(*reinterpret_cast<P1_OnMsg**>(in_cpPlayer))[((0x84) < 0x8 ? (0x84) : (0x84) < 0x14 ? (0x84) + 4 : (0x84) < 0x18 ? (0x84) + 0x14 : (0x84) < 0x34 ? (0x84) + 0x18 : (0x84) + 0x1c) / 4](in_cpPlayer, 0x120, 0x9c40, identity, type, timeGetTime(), 0 , false, -1);
}
}

// part 2 (inv40): using items (the Stone of Cursa, the cash point items, OnUseItem and its item-specific checks)
#include "CCollection.h"
extern CItemLog g_itemLog;  // ItemLog.cpp's

namespace Effect3rd
{
void UpdateAll(CPC* in_cpPlayer);  // part 1's
}

namespace {

#pragma pack(push, 1)
// the packets OnUseItem sends (no struct of their own in the repo)
struct P2_PACKET_ZC_USE_ITEM_ACK2
{
	short PacketType;
	unsigned short index;
	ITEMID id;
	unsigned long AID;
	short count;
	bool result;
};

struct P2_PACKET_ZC_MSG
{
	short PacketType;
	short msg;
};

struct P2_PACKET_ZC_MSG_VALUE
{
	short PacketType;
	short msg;
	int value;
};

struct P2_PACKET_ZC_NOTIFY_MAPINFO
{
	short PacketType;
	short type;
};
#pragma pack(pop)

// CPCSkill has no member for the skill being cast yet: its slot, +0x180 of the skill object
inline unsigned short P2_SpellCastingSKID(CPC* in_cpPC)
{
	return in_cpPC->m_pcSkill.m_spellCastingSKID;
}

// CPCBattleMercenary's m_WorkStep (+0x1c of the battle object; the member is private)
inline int P2_MercenaryWorkStep(CPC* in_cpPC)
{
	return (int)in_cpPC->m_pcBattle.m_Mercenary.GetWorkStep();
}

// INLINED
static __forceinline void P2_SendMsgValue(CPC* in_owner, P2_PACKET_ZC_MSG_VALUE& in_packet, short in_msg, int in_value)
{
	in_packet.PacketType = HEADER_ZC_MSG_VALUE;
	in_packet.msg = in_msg;
	in_packet.value = in_value;
	in_owner->Send(sizeof(in_packet), (char*)&in_packet);
}

// OFFSET: 0x004FE63E
// FUNCTION: fn_05656
bool OnUseItem_STONE_OF_CURSA(CPC* const in_cpOwner, int in_ItemID)
{
	if (in_ItemID == 0x3158)
	{
		if (in_cpOwner->GetEffective(EFST_MACRO_POSTDELAY, 0) == 0)
		{
			in_cpOwner->SendZCMsg(MSI_MACRO_NOT_POSTDELAY);
			return false;
		}
		in_cpOwner->ResetEffective(EFST_MACRO_POSTDELAY, 0);
		return true;
	}
	if (in_cpOwner->GetEffective(EFST_MACRO, 0) != 0)
	{
		in_cpOwner->SendZCMsg(MSI_MACRO_DUPLICATE);
		return false;
	}
	if (in_cpOwner->GetEffective(EFST_MACRO_POSTDELAY, 0) != 0)
	{
		in_cpOwner->SendZCMsg(MSI_MACRO_POSTDELAY);
		return false;
	}
	switch (in_ItemID)
	{
	case 0x3157:
		in_cpOwner->SetEffective(EFST_MACRO, 3600000, 1, 0, 0, 0);
		break;
	case 0x315a:
		in_cpOwner->SetEffective(EFST_MACRO, 86400000, 1, 0, 0, 0);
		break;
	case 0x315b:
		in_cpOwner->SetEffective(EFST_MACRO, 604800000, 1, 0, 0, 0);
		break;
	}
	return true;
}

}
  // namespace

// OFFSET: 0x004FCCE0
// FUNCTION: fn_05654
bool CPCItemInventoryMgr::OnUseIUtemCashPointItem(int in_index, CITPCashPointItem* const in_cpCashPointItem)
{
	CITP* cpITP = g_itpMgr.GetITP(in_cpCashPointItem->GetChangeItemID());
	if (cpITP == NULL)
		return false;
	if (GetBodyItemWeightByPercent() < 90)
	{
		const int count = in_cpCashPointItem->GetCount();
		if (m_owner->GetBodyMaxItemWeight() >= cpITP->m_weight * count + m_owner->GetBodyItemWeight())
		{
			if (m_owner->GetBodyMaxItemSize() <= m_exchangeItem.GetSize() + m_equipedItem.GetSize() + m_bodyItem.GetSize())
			{
				NotifyAckAddItemToBody(PICKUP_OVERCOUNT, 0);
				return false;
			}
			if (m_bodyItem.Delete(in_index, 1) == 0)
				return false;
			if (in_cpCashPointItem->GetChangeItemID() != 0)
			{
				m_owner->OnAddItem(in_cpCashPointItem->GetChangeItemID(), 7, in_cpCashPointItem->GetCount(), 0, true, 2);  // 0x4fcdc6
			}
			RefreshItemWeight();
			return true;
		}
	}
	NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, 0);
	return false;
}

// OFFSET: 0x004FCE1D
// FUNCTION: fn_05655
void CPCItemInventoryMgr::OnUseItem(short index, unsigned long AID)
{
	P2_PACKET_ZC_USE_ITEM_ACK2 outpacket;
	IVItItem* item;
	CITP* itp;
	int bodyState;
	ITEMID ITID;
	bool isEventConsume;
	bool isSendClient;
	bool isItemReuseLimit;
	ITEMREUSE itemReuseInfo;
	int result;
	short jobCategory;
	unsigned short busyMsg;

	outpacket.PacketType = HEADER_ZC_USE_ITEM_ACK2;
	outpacket.index = index;
	outpacket.AID = AID;
	bodyState = m_owner->GetBodyState();
	if (m_owner->GetState() == CHARACTER_STATE_DEAD || (m_owner->GetEffectState() & EFFECTSTATE_BURROW) != 0 || IsStoreOpen() != 0
		|| m_owner->IsMCStoreOpen() != 0 || m_owner->GetRoomID() != 0 || m_owner->IsBadGuy() != 0)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	{
		CPC* pc = m_owner;
		if (pc->IsGuildStoreOpen() || pc->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() || (int)pc->m_InstantVar(CInstantVar::ITEMUSEBLOCK) > 0
			|| pc->GetEffective(EFST_BLOCKING_PLAY, 0) != 0)
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
	}
	if (m_owner->m_fvarb_ItemUseBlock() || bodyState == BODYSTATE_IMPRISON || m_owner->GetEffective(EFST_NOACTION_WAIT, 0) > 0)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	if (m_owner->m_exchangeItemInfo.AID != 0)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	if (m_owner->m_lockCounter > 0 || m_owner->m_eventNo > 0)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		busyMsg = MSI_BUSY;
	sendBusyMsg:
		m_owner->SendZCMsg(busyMsg);
		return;
	}
	item = m_bodyItem.SearchItemByIndex(index);
	if (item == NULL || item->GetCount() <= 0)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	ITID = item->GetID();
	if (m_owner->GetState() == CHARACTER_STATE_SIT && CUseItemBlockWhenSitdownMgr::GetObj()->IsBlockItem(ITID))
	{
		P2_PACKET_ZC_MSG packet;
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		packet.PacketType = HEADER_ZC_MSG;
		packet.msg = MSI_CANT_USE_WHEN_SITDOWN;
		m_owner->Send(4, (char*)&packet);
		return;
	}
	if (ITID != 0x31b5)
	{
		if (m_owner->IsHandicapState(BODY_FREEZING) || m_owner->IsHandicapState(BODY_STUN) || m_owner->IsHandicapState(HANDICAPSTATE_DEEPSLEEP)
			|| m_owner->IsHandicapState(BODY_STONECURSE) || m_owner->IsHandicapState(BODY_SLEEP) || m_owner->IsHandicapState(HANDICAPSTATE_COLD))
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
	}
	if (CFontShopMgr::GetObj()->Change(m_owner, ITID) == true)
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	if (m_owner->m_mapRes->IsPropertyBlockItem(ITID) == true)
	{
		P2_PACKET_ZC_NOTIFY_MAPINFO packet;
		packet.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
		packet.type = 3;
		m_owner->Send(4, (char*)&packet);
		return;
	}
	outpacket.id = ITID;
	isSendClient = true;
	isEventConsume = true;
	itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		goto sendOutPacket;
	if (itp->m_isUseEvent == true)
	{
		if (m_owner->m_itemScriptEventNo != 0 || m_owner->GetEventNo() != 0)
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
	}
	if (itp->IsApparel() != 0)
	{
		if (ITID != 0x2fb5)
			return;
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 4312, "Flash STick isApparel ID : %d", ITID);
	}
	if (!itp->IsUsableLevel(m_owner->m_characterInfo.clevel))
	{
		m_owner->SendZCMsg(MSI_CANNOT_USE_ITEM_LEVEL);
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		return;
	}
	itemReuseInfo.estateID = -1;
	itemReuseInfo.time = 0;
	isItemReuseLimit = g_itemReuseLimit.GetItemReuseLimit(ITID, itemReuseInfo);
	if (isItemReuseLimit == true && m_owner->GetEffective(itemReuseInfo.estateID, 0) != 0)
	{
		P2_PACKET_ZC_MSG_VALUE packet;
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		EFFECTIVE_INFO* effectiveInfo = m_owner->GetEffectiveInfo(itemReuseInfo.estateID);
		if (effectiveInfo == NULL)
			return;
		const int seconds = __max(1, (int)(effectiveInfo->time - timeGetTime()) / 1000);
		P2_SendMsgValue(m_owner, packet, MSI_ITEM_REUSE_LIMIT_SECOND, seconds);
		return;
	}
	if (!CPCPreventDuplicateUseEfstItemMgr::GetObj()->IsPossible(m_owner, ITID))  // 0x4fd235
	{
		outpacket.result = false;
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		busyMsg = 0xaf4;
		goto sendBusyMsg;
	}
	if (NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->IsPackageItem(ITID))
	{
		OnUsePackageItem(index, ITID, itp->GetType(), AID, item);
		return;
	}
	switch (itp->GetType())
	{
	case TYPE_HEAL:
	{
		short healAmount;
		if (ITID == 0x1fa || ITID == 0x20d)
		{
			if (m_owner->IsItPossible(0xd) != 0)
			{
				outpacket.result = false;
				m_owner->Send(sizeof(outpacket), (char*)&outpacket);
				return;
			}
		}
		outpacket.count = item->GetCount() - 1;
		if (m_bodyItem.Delete(index, 1) == 0)
			return;
		RefreshItemWeight();
		outpacket.result = true;
		CITPHeal* heal = (CITPHeal*)itp;
		if (heal->m_maxHp == 0)
			healAmount = (unsigned short)heal->m_minHp;
		else
		{
			const int range = __max(heal->m_maxHp - heal->m_minHp, 1);
			healAmount = (unsigned short)(GetServerRandom(0, 20000) % range + heal->m_minHp);
		}
		if (healAmount > 0)
		{
			const int statValue = m_owner->GetVitValue();
			const int skillLevel = m_owner->m_pcSkill.GetSkillLevel(SKID_SM_RECOVERY, 0);
			__int64 amount = healAmount + healAmount * statValue / 50 + healAmount * skillLevel / 10;
			int skill = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_LEARNINGPOTION, SM_GETINFO_SKILL,
				m_owner->m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0), 0, 0, MSGpar::CVar());
			int maker = (*CMakerRankMgr::GetObj()).GetMakerPower(item->GetMakerGID(), 1);
			maker = m_owner->GetEffective(EFST_SOULLINK, 0) == 0x11 ? maker * 3 : maker;
			skill += maker;
			amount += (m_owner->m_pcBattle.GetHealPercent_ITEM(ITID) + skill) * amount / 100;
			m_owner->GetModifiedHealAmount(amount);
			m_owner->m_HPAmount += amount;
			if ((int)m_owner->m_HPAmount > m_owner->GetMaxHP())
			{
				const __int64 maxAmount = m_owner->GetMaxHP();
				m_owner->m_HPAmount = maxAmount;
			}
			m_owner->NotifyParameter(VAR_HP, (int)m_owner->m_HPAmount);
		}
		if (heal->m_maxSp == 0)
			healAmount = (unsigned short)heal->m_minSp;
		else
		{
			const int range = __max(heal->m_maxSp - heal->m_minSp, 1);
			healAmount = (unsigned short)(GetServerRandom(0, 20000) % range + heal->m_minSp);
		}
		if (healAmount > 0)
		{
			const int statValue = m_owner->GetIntValue();
			const int skillLevel = m_owner->m_pcSkill.GetSkillLevel(SKID_MG_SRECOVERY, 0);
			__int64 amount = healAmount + healAmount * statValue / 50 + healAmount * skillLevel / 10;
			int skill = g_skillTypeInfoMgr.SendMsg(NULL, SKID_AM_LEARNINGPOTION, SM_GETINFO_SKILL,
				m_owner->m_pcSkill.GetSkillLevel(SKID_AM_LEARNINGPOTION, 0), 0, 0, MSGpar::CVar());
			skill += (*CMakerRankMgr::GetObj()).GetMakerPower(item->GetMakerGID(), 1);
			amount += skill * amount / 100;
			m_owner->GetModifiedSPHealAmount(amount);
			m_owner->m_SPAmount += amount;
			if ((int)m_owner->m_SPAmount > m_owner->GetMaxSP())
			{
				const __int64 maxAmount = m_owner->GetMaxSP();
				m_owner->m_SPAmount = maxAmount;
			}
			m_owner->NotifyParameter(VAR_SP, (int)m_owner->m_SPAmount);
		}
		m_owner->HealStatus(itp->GetStatus());
		if (ITID == 0x20d)
			m_owner->ResetEffective(EFST_STOMACHACHE, 0);
		break;
	}
	case TYPE_CASH_POINT_ITEM:
		outpacket.count = item->GetCount();
		outpacket.result = false;
		if (!OnUseIUtemCashPointItem(index, (CITPCashPointItem*)itp))
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
		outpacket.count--;
		outpacket.result = true;
		break;
	case TYPE_SPECIAL:
	{
		if (!IsEnable_UseItem(ITID))
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
		if (ITID == 0x3104 && CPCFriendClass::CheckNPCAround(m_owner))
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			m_owner->SkillUseAck(SKID_ALL_BUYING_STORE, 0, false, USESKILL_FAIL_THERE_ARE_NPC_AROUND);
			return;
		}
		if (InstanceCCollection()->IsBox((ITEMID)ITID) == true)
		{
			// a collection box needs room for all it may give
			if (GetBodyItemWeightByPercent() >= 70
				|| m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize()
					+ InstanceCCollection()->GetMaxItemCount((ITEMID)ITID))
			{
				NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
				outpacket.result = false;
				m_owner->Send(sizeof(outpacket), (char*)&outpacket);
				return;
			}
		}
		const std::tr1::tuple<bool, bool, int> tfRet = InstanceCMonsterTransformMgr()->IsTransform(m_owner, ITID);
		if (std::tr1::get<0>(tfRet) == true && std::tr1::get<1>(tfRet) == false)
		{
			if (std::tr1::get<2>(tfRet) != 0)
				m_owner->SendZCMsg((unsigned short)std::tr1::get<2>(tfRet));
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
	}
	case TYPE_SCHANGE:
	default:
	{
		{
			P2_PACKET_ZC_MSG_VALUE changePacket;
			P2_PACKET_ZC_MSG_VALUE guildPacket;
			P2_PACKET_ZC_MSG_VALUE partyPacket;
			P2_PACKET_ZC_MSG_VALUE* pMsgPacket;
			switch (ITID)
			{
			case 0x31f6:
			{
				const int cnt = m_owner->m_characterInfo.m_nCharNameChangeCnt;
				if (cnt > 0)
				{
					changePacket.PacketType = HEADER_ZC_MSG_VALUE;
					changePacket.msg = MSI_CHARNAME_CHANGE_DUPLICATE;
					changePacket.value = cnt;
					pMsgPacket = &changePacket;
					goto sendMsgPacket;
				}
				if (m_owner->GetGDID() != 0)
				{
					const int gcnt = m_owner->m_characterInfo.m_nCharNameChangeCnt;
					guildPacket.PacketType = HEADER_ZC_MSG_VALUE;
					guildPacket.msg = MSI_CHARNAME_CHANGE_FILED_GUILDMEMBER;
					guildPacket.value = gcnt;
					pMsgPacket = &guildPacket;
					goto sendMsgPacket;
				}
				else
				{
					int var = 0;
					m_owner->GetParameterValue(VAR_GROUPID, var);
					if (var != 0)
					{
						partyPacket.PacketType = HEADER_ZC_MSG_VALUE;
						partyPacket.msg = MSI_CHARNAME_CHANGE_FILED_PARTYMEMBER;
						partyPacket.value = m_owner->m_characterInfo.m_nCharNameChangeCnt;
						pMsgPacket = &partyPacket;
						goto sendMsgPacket;
					}
				}
				break;
			}
			case 0x31f2:
			{
				const int cnt = m_owner->m_characterInfo.m_nChrSlotChangeCnt;
				if (cnt > 0)
				{
					P2_PACKET_ZC_MSG_VALUE slotPacket;
					slotPacket.PacketType = HEADER_ZC_MSG_VALUE;
					slotPacket.msg = MSI_CHARSLOT_CHANGE_DUPLICATE;
					slotPacket.value = cnt;
					pMsgPacket = &slotPacket;
				sendMsgPacket:
					m_owner->Send(sizeof(*pMsgPacket), (char*)pMsgPacket);
					outpacket.result = false;
					m_owner->Send(sizeof(outpacket), (char*)&outpacket);
					return;
				}
				break;
			}
			}
		}

		switch (ITID)
		{
		case 0x2f64:
		case 0x2fe4:
		case 0x580a:
		case 0x5861:
		case 0x5926:
			if (GetPureJob(m_owner->m_characterInfo.job) == JT_DO_SUMMONER)
			{
#pragma pack(push, 1)
				struct
				{
					short PacketType;
					short msg;
					int color;
				} packet = { 0x9cd, 0xb64, 0xff };
#pragma pack(pop)
				m_owner->Send(sizeof(packet), (char*)&packet);
				return;
			}
			break;
		}

		result = 1;
		jobCategory = CPC::GetCategorySecondJob(m_owner->m_characterInfo.job);
		switch (ITID)
		{
		case 0x283:
			if (m_owner->GetEffective(EFST_GROOMY, 0) != 0)
			{
				m_owner->SendZCMsg(MSI_NOTUSE_GROOMY);
				result = 0;
			}
			break;
		case 0x265:
		case 0x266:
		case 0x267:
			if (!m_owner->IsExistItem(0x3da, 1, true) && !m_owner->IsExistItem(0x3db, 1, true)
				&& !m_owner->IsExistItem(0x3dc, 1, true) && !m_owner->IsExistItem(0x3dd, 1, true))
			{
				result = 0;
				m_owner->SendZCMsg(MSI_HAVENOT_ANVIL);
			}
			break;
		case 0x262:
			if (!m_owner->IsSkillUsable(0x36) || P2_SpellCastingSKID(m_owner) != 0)
				result = 0;
			break;
		case 0x25c:
		case 0x2f47:
		case 0x2f4d:
			if (m_owner->IsItPossible(6) == 0)
			{
				m_owner->SendZCMsg(MSI_CALLMONSTER_FAIL_AREA);
				result = 0;
			}
			break;
		case 0x2a6:
		case 0x5815:
			switch (m_owner->m_characterInfo.job)
			{
			case 4013:
			case 4059:
			case 4065:
			case 4101:
				break;
			default:
				m_owner->UpdateParameterValue(VAR_HP, -(int)m_owner->m_HPAmount);
				m_owner->UpdateParameterValue(VAR_SP, -(int)m_owner->m_SPAmount);
				m_owner->m_pcClientUpdater.OnDead(0);
				isEventConsume = false;
				break;
			}
			break;
		case 0x25b:
		case 0x268:
		case 0x269:
		case 0x2ee4:
		case 0x2ee5:
		case 0x2ee6:
		case 0x2ee7:
		case 0x2ee8:
		case 0x2ee9:
		case 0x2eea:
		case 0x2eeb:
		case 0x2eec:
		case 0x2eed:
		case 0x2eee:
		case 0x2eef:
		case 0x2f70:
		case 0x2f71:
		case 0x2f72:
		case 0x2f73:
		case 0x2f74:
		case 0x2f75:
		case 0x2f76:
		case 0x2f77:
			if (GetBodyItemWeightByPercent() >= 90
				|| m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize())
			{
				result = 0;
				NotifyAckAddItemToBody(PICKUP_OVERCOUNT, 0);
			}
			break;
		case 0x259:
		case 0x25a:
		case 0x2fb4:
		case 0x5af0:
		case 0x5af8:
		case 0x5b9e:
			if (!m_owner->IsSendable())
				result = 0;
			else if (P2_SpellCastingSKID(m_owner) != 0)
				result = 0;
			else if (m_owner->IsItPossible(1) == 0)
			{
				if (ITID == 0x25a)
				result = 1;
			else
				{
					P2_PACKET_ZC_NOTIFY_MAPINFO packet;
					packet.PacketType = HEADER_ZC_NOTIFY_MAPINFO;
					packet.type = 0;
					m_owner->Send(4, (char*)&packet);
					result = 0;
				}
			}
			else if (m_owner->m_lockCounter > 0)
				result = 0;
			break;
		case 0x291:
		case 0x38af:
		case 0x580f:
			switch (jobCategory)
			{
			case JT_SWORDMAN:
			case JT_MAGICIAN:
			case JT_MERCHANT:
			case JT_KNIGHT:
			case JT_WIZARD:
			case JT_BLACKSMITH:
			case JT_CRUSADER:
			case JT_ROGUE:
			case JT_ALCHEMIST:
			case JT_GUNSLINGER:
			case JT_TAEKWON:
			case JT_STAR:
			case JT_LINKER:
				if (m_owner->m_characterInfo.clevel < 85)
					result = 0;
				break;
			default:
				result = 0;
				break;
			}
			break;
		case 0x290:
		case 0x38ae:
		case 0x5810:
			if (m_owner->m_characterInfo.clevel < 40 || jobCategory == JT_ACOLYTE || jobCategory == JT_PRIEST
				|| jobCategory == JT_BARD || jobCategory == JT_DANCER)
				result = 0;
			break;
		case 0x2f98:
		case 0x2f99:
		case 0x2fd1:
		case 0x2fd2:
		case 0x2fd3:
		{
			CNpcMercenary* mercenary = m_owner->m_pcBattle.GetMercenary();
			if (mercenary != NULL)
			{
				if (mercenary->GetEffective(EFST_BERSERK, 0) > 0)
					result = 0;
				else
				{
					int var = 0;
					mercenary->GetParameterValue(VAR_CLEVEL, var);
					switch (ITID)
					{
					case 0x2fd1:
						if (var > 0x27)
							result = 0;
						break;
					case 0x2fd2:
						if (var < 0x28 || var > 0x4f)
							result = 0;
						break;
					case 0x2fd3:
						if (var < 0x50 || var > 0x63)
							result = 0;
						break;
					}
				}
			}
			else
				result = 0;
			break;
		}
		case 0x2fb5:
			if (m_owner->GetEffective(EFST_ON_PUSH_CART, 0) != 0 || GetBodyItemWeight() != 0
				|| (m_owner->GetEffectState() & (EFFECTSTATE_BIRD | EFFECTSTATE_CHICKEN | EFFECTSTATE_WUG | EFFECTSTATE_WUGRIDER | EFFECTSTATE_MADOGEAR)) != 0
				|| DragonStuff::IsMount(m_owner->GetEffectState(), DragonStuff::KINDMASK_ALL))
				result = 0;
			if (m_owner->m_mapRes == NULL)
				result = 0;
			else if (m_owner->m_mapRes->m_mapType != MAPTYPE_VILLAGE && m_owner->m_mapRes->m_mapType != MAPTYPE_VILLAGE_IN)
				result = 0;
			break;
		case 0x3079:
			CCharacterMgr::GetObj()->SendMsg(m_owner, (unsigned long)m_owner->m_pcBattle.GetMyHomunID(), CM_ADD_EXP, 100000000, 0, 0,
				MSGpar::CVar());
			break;
		case 0x307a:
			CCharacterMgr::GetObj()->SendMsg(m_owner, (unsigned long)m_owner->m_pcBattle.GetMyHomunID(), CM_ADD_HOMUN_RELATIONSHIP, 100, 0, 0,
				MSGpar::CVar());
			break;
		case 0x314e:
			if (m_owner->GetEffective(EFST_GROOMY, 0) != 0)
			{
				m_owner->SendZCMsg(MSI_NOTUSE_GROOMY);
				result = 0;
			}
			else if ((m_owner->GetEffectState() & EFFECTSTATE_MADOGEAR) != 0 || (m_owner->GetEffectState() & EFFECTSTATE_DRAGON) != 0
				|| (m_owner->GetEffectState() & EFFECTSTATE_CHICKEN) != 0 || (m_owner->GetEffectState() & EFFECTSTATE_WUGRIDER) != 0)
			{
				P2_PACKET_ZC_MSG packet;
				packet.PacketType = HEADER_ZC_MSG;
				packet.msg = MSI_FAIELD_RIDING_OVERLAPPED;
				m_owner->Send(4, (char*)&packet);
				result = 0;
			}
			else if (0 == P2_SpellCastingSKID(m_owner) && m_owner->GetEffective(EFST_CLOAKINGEXCEED, 0) == 0
				&& m_owner->GetEffective(EFST_CLOAKING, 0) == 0 && m_owner->GetEffective(EFST_CHASEWALK, 0) == 0)
				m_owner->SetEffective(EFST_ALL_RIDING, 9999, 1, 25, 0, 0);
			break;
		case 0x3157:
		case 0x3158:
		case 0x315a:
		case 0x315b:
			result = OnUseItem_STONE_OF_CURSA(m_owner, ITID);
			break;
		case 0x32a8:
		case 0x32a9:
		case 0x32aa:
			if (m_owner->IsGuildMaster(m_owner->GetGDID()) == 0 || m_owner->GetEffective(EFST_GDSKILL_POSTDELAY, 0) != 0)
				result = 0;
			break;
		case 0x302d:
			m_owner->SetEffective(EFST_ANCILLA, 60000, 15, 30, 0, 0);
			break;
		case 0x58ae:
			if (m_owner->m_characterInfo.Str <= 1)
				result = 0;
			break;
		case 0x58af:
			if (m_owner->m_characterInfo.Agi <= 1)
				result = 0;
			break;
		case 0x58b0:
			if (m_owner->m_characterInfo.Vit <= 1)
				result = 0;
			break;
		case 0x58b1:
			if (m_owner->m_characterInfo.Int <= 1)
				result = 0;
			break;
		case 0x58b2:
			if (m_owner->m_characterInfo.Dex <= 1)
				result = 0;
			break;
		case 0x58b3:
			if (m_owner->m_characterInfo.Luk <= 1)
				result = 0;
			break;
		default:
			break;
		}
		if (CMercenaryConfiguration::GetObj()->isScroll(ITID))
		{
			if (P2_MercenaryWorkStep(m_owner) != 0)
				result = 0;
			if (m_owner->m_pcBattle.GetMercenary() != NULL)
				result = 0;
		}
		if (result == 0)
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			return;
		}
		if (ITID == 0x2ae || ITID == 0x2af)
		{
			int level = m_owner->GetEffective(EFST_EARTHSCROLL, 0);
			if (level > 0)
			{
				const int chance = 11 - level;
				if (GetServerRandom(0, 20000) % 100 >= chance && m_owner->GetSP() >= 10)
				{
					m_owner->UpdateParameterValue(VAR_SP, -10);
					outpacket.count = item->GetCount();
					outpacket.result = true;
					goto finish;
				}
			}
		}
		if (m_owner->m_pcSkill.GetSkillLevel(SKID_MB_SCROLL, 0) > 0
			&& ((ITID >= 0x2ae && ITID <= 0x2bc) || (ITID >= 0x2ee0 && ITID <= 0x2ee3))
			&& m_owner->GetEffective(EFST_PERFORMANCE, 0) != 0)
		{
			int chance = 21 - m_owner->m_pcSkill.GetSkillLevel(SKID_MB_SCROLL, 0) * 2;
			if (GetServerRandom(0, 20000) % 100 >= chance && m_owner->GetSP() >= 0x28)
			{
				m_owner->UpdateParameterValue(VAR_SP, -0x28);
				outpacket.count = item->GetCount();
				outpacket.result = true;
				goto finish;
			}
		}
		outpacket.count = item->GetCount() - 1;
		if (g_NotDisappearAfterUsingItemList.IsPartOfItemList(ITID) == true)
		{
			outpacket.result = false;
			m_owner->Send(sizeof(outpacket), (char*)&outpacket);
			isSendClient = false;
			goto finish;
		}
		if (g_itpMgr.IsScrollItem(ITID) == true)
		{
			m_owner->m_scrollItemIndex = index;
			isSendClient = false;
			goto finish;
		}
		if (m_bodyItem.Delete(index, 1) == 0)
			goto finish;
		RefreshItemWeight();
		outpacket.result = true;
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_USEITEM, m_owner, NULL, item, 0, 1, 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			switch (ITID)
			{
			case 0x31f2:
				m_owner->m_characterInfo.m_nChrSlotChangeCnt++;
				break;
			case 0x31f6:
				m_owner->m_characterInfo.m_nCharNameChangeCnt++;
				break;
			}
		}
		break;
	}
	case 7:
		return;
	}

finish:
	if (isSendClient == true)
	{
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
		m_owner->MultiCast((char*)&outpacket, sizeof(outpacket));
	}
	if (isItemReuseLimit == true)
		m_owner->SetEffective(itemReuseInfo.estateID, itemReuseInfo.time, 1, 0, 0, 0);
	m_owner->m_isSetEffectiveBySpecialItem = false;
	if (isEventConsume == true)
		g_specialItmMgr.SendMsg(ITID, 7, m_owner->GetAccountID(), index);
	CGeneticSlingItemMgr::GetObj()->OnConsume(ITID, m_owner);
	if (0 != item->GetUniqueIdentityNumV2() && m_owner->m_isSetEffectiveBySpecialItem == true)
	{
		m_owner->AsyncSaveBodyItem();
		Effect3rd::UpdateAll(m_owner);
	}
sendOutPacket:  // ASB7: 0x4fe56b: an unknown item gets no answer
	UpdateAchievement(m_owner, ACHEVENT_USE_ITEM, 1, ITID);
}

// part 3 (inv40)
extern CItemLog g_itemLog;  // ItemLog.cpp
extern CITPMgr g_itpMgr;
extern int g_bPremium_Service;  // the zone's premium service switch
extern unsigned long g_MCStoreUniqueID;  // PCStoreAssistantAsb7.cpp: the assistants' stores count too
extern int g_MaxZenyStore;  // the vending price limit (likewise)
extern int g_MaxZenyStoreLog;  // the sum of a vending purchase that gets logged (likewise)

namespace {

#pragma pack(push, 1)
struct P3_PACKET_CART_COUNT_INFO
{
	unsigned short header;
	short count;
	short maxCount;
	int weight;
	int maxWeight;
};
struct P3_PACKET_EXEC_EXCHANGE_ITEM
{
	unsigned short header;
	unsigned char result;
};

struct P3_MCSTORE_OPEN_REQ2
{
	unsigned short header;
	unsigned short length;
	char name[80];
	unsigned char flag;
};

struct P3_MCSTORE_ITEM
{
	short index;
	short count;
	int price;
};

// ASB6 packet 0xa28: the answer to opening a store; 0 opened, 1 an item is missing.
struct PACKET_ZC_ACK_OPENSTORE2
{
	short PacketType;
	unsigned char result;
};

struct P3_PACKET_MCSTORE_ENTRY
{
	unsigned short header;
	unsigned long AID;
	char name[80];
};

struct P3_PACKET_MCSTORE_CLOSE
{
	unsigned short header;
	unsigned short length;
	unsigned long AID;
};

struct P3_PACKET_NOTMOVEITEMLIST
{
	unsigned short header;
	unsigned short length;
};

struct P3_PACKET_MCSTORE_ITEMLIST
{
	unsigned short header;
	unsigned short length;
	unsigned long AID;
	unsigned long mcUniqueID;
};

struct P3_PACKET_MCSTORE_MYITEMLIST
{
	unsigned short header;
	unsigned short length;
	unsigned long AID;
};

// an item of the vending lists; the one to the buyers has the count at +4 and the index at +6, the owner's list the other way
struct P3_MCSTORE_LIST_ITEM
{
	int price;
	short count;
	short index;
	unsigned char type;
	ITEMID ITID;
	unsigned char isIdentified;
	unsigned char isDamaged;
	unsigned char refiningLevel;
	EQUIPSLOTINFO slot;
	ITEM_RANDOM_OPTION randomOption[MAX_ITEM_RANDOM_OPTION];
};

struct P3_MCSTORE_BUYER_LIST_ITEM : public P3_MCSTORE_LIST_ITEM  // 63 bytes (0x4f8b02), name ours
{
	unsigned long location;
	short viewSprite;
};

struct P3_PACKET_NPCSERVER_EXCHANGE
{
	unsigned short header;
	unsigned long npcAID;
	unsigned long AID;
	unsigned char type;
	int value;
};
struct P3_PACKET_EXCHANGE_REQUEST
{
	unsigned short header;
	unsigned long npcAID;
	unsigned long AID;
};
struct P3_PACKET_MCSTORE_BUY_RESULT
{
	unsigned short header;
	short index;
	short count;
	unsigned char result;
};

struct P3_PACKET_MCSTORE_SOLD  // 0x9e5, name ours
{
	short header;
	short index;
	short count;
	unsigned long buyerGID;
	int time;
	int zeny;  // less the tax
};
struct P3_MCSTORE_BUY_ENTRY
{
	short count;
	short index;
};

struct P3_PACKET_SELLABLE_LIST
{
	unsigned short header;
	unsigned short length;
};

struct P3_SELLABLE_ITEM
{
	short index;
	int price;
	int overchargePrice;
};

struct P3_PACKET_DEAL_RESULT
{
	unsigned short header;
	unsigned char result;
};
#pragma pack(pop)

}  // namespace

// OFFSET: 0x004FA3ED
// FUNCTION: fn_05637
void CPCItemInventoryMgr::OnMediatorRequest(Request* request)
{
	if (request == NULL || m_owner == NULL)
		return;
	switch (request->GetID())
	{
	case 6:
		m_owner->GetParameterValue((unsigned short)request->par1, request->par2);
		break;
	case 7:
		m_owner->NotifyParameter(request->par1, request->par2);
		break;
	case 8:
		m_owner->NotifyArrowEquiped((unsigned short)request->par1);
		break;
	case 9:
		m_owner->Send(request->par1, (char*)request->par2);
		break;
	case 10:
		m_owner->UpdateParameterValue((unsigned short)request->par1, request->par2);
		break;
	case 11:
		m_owner->NotifyAttackRange();
		break;
	case 0x18:  // 0x4fa43b: the items in both hands
		m_owner->UpdateParameterValue((unsigned short)request->par1,
			((__int64)request->par2 << 32) | (__int64)request->par3);
		break;
	}
}

// OFFSET: 0x004F96F6
// FUNCTION: fn_05629
void CPCItemInventoryMgr::OnDispatchClientRequest(Request* request)
{
	switch (request->GetID())
	{
	case 0x14:
		OnInventoryTab(request->par1, request->par2 != 0);
		break;
	case 0x13:
		OnHireItemReturn((short)request->par1);
		break;
	case 0x10:
		OnWearItem((short)request->par1, (WEARLOCATION)request->par2);
		break;
	case 0xc:
		OnTakeOffEquip((short)request->par1);
		break;
	case 0xd:
		OnPickUpItem(request->par1);
		break;
	case 0xe:
		if (OnThrowItem((short)request->par1, (short)request->par2, 0) == NULL)
			m_owner->NotifyItemThrowed((short)request->par1, 0);
		break;
	case 0xf:
		OnUseItem((short)request->par1, request->par2);
		break;
	case 0x11:
		m_exchangeItem.Reset();
		break;
	case 0x12:
		m_mcStoreItem.Reset();
		break;
	}
}

// ASB6 0x4ab951 (name ours): CZ_INVENTORY_TAB marks an item as a favourite (0) or takes the mark off (1)
// OFFSET: 0x004FA3A1
// FUNCTION: fn_05636
void CPCItemInventoryMgr::OnInventoryTab(const int index, bool tab)
{
	IVItItem* item = m_bodyItem.SearchItemByIndex((short)index);
	if (item == NULL)
		return;
	item->m_isFavorite = !tab;
#pragma pack(push, 1)
	struct
	{
		short header;
		short index;
		bool tab;
	} outpacket = {0};
#pragma pack(pop)
	outpacket.header = HEADER_ZC_INVENTORY_TAB;
	outpacket.index = (short)index;
	outpacket.tab = tab;
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x004F5977
// FUNCTION: fn_05582
void CPCItemInventoryMgr::GetAssistantVendingItems(std::vector<unsigned short>& out_List)
{
	for (std::vector<CARItemPtr>::iterator iter = m_bodyItem.GetDataBeginIterator(); iter != m_bodyItem.GetDataEndIterator(); ++iter)
	{
		IVItItem* const item = iter->get();
		CITP* const itp = g_itpMgr.GetITP(item->m_ID);
		if (itp == NULL || TYPE_QUEST == itp->GetType() || (item->IsMovable() & 2))
			continue;
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && !item->m_isIdentified)
			continue;
		if (IsSwapEquipItem(item->GetIndex(), false))
			continue;
		out_List.push_back(item->GetIndex());
	}
}

// OFFSET: 0x004F59FB
// FUNCTION: fn_05583
short CPCItemInventoryMgr::GetStatusValueOfEquipedItem(unsigned long var)
{
	return m_equipedItem.GetStatusValueOfEquipedItem(var);
}

// OFFSET: 0x004F53B6
// FUNCTION: fn_05558
int CPCItemInventoryMgr::GetBodyItemWeight()
{
	return m_equipedItem.GetWeight() + m_exchangeItem.GetWeight() + m_bodyItem.GetWeight();
}

// OFFSET: 0x004F5387
// FUNCTION: fn_05557
int CPCItemInventoryMgr::GetBodyItemSize()
{
	return m_exchangeItem.GetSize() + m_equipedItem.GetSize() + m_bodyItem.GetSize();
}

// OFFSET: 0x004F5759
// FUNCTION: fn_05572
int CPCItemInventoryMgr::GetExchangeItemWeight()
{
	return m_exchangeItem.GetWeight();
}

// OFFSET: 0x004F574E
// FUNCTION: fn_05571
int CPCItemInventoryMgr::GetExchangeItemSize()
{
	return m_exchangeItem.GetSize();
}

// OFFSET: 0x004F3960
// FUNCTION: fn_05533
void CPCItemInventoryMgr::CloseCart()
{
	CancelMCStore();
	if (m_owner->m_isValid != 0)
	{
		int isCartOn;
		m_owner->GetParameterValue(VAR_ISCARTON, isCartOn);
		if (isCartOn != 0)
		{
			Request saverequest;
			saverequest.SetID(3);
			Save(&saverequest);
			Request cartrequest;
			cartrequest.SetID(5);
			Save(&cartrequest);
			if (m_owner->m_isGuildStoreOpen)
			{
				cartrequest.SetID(21);
				Save(&cartrequest);
			}
			else
			{
				saverequest.SetID(4);
				Save(&saverequest);
			}
		}
	}
	m_cartItem.Reset();
}

// OFFSET: 0x004F84CC
// FUNCTION: fn_05615
void CPCItemInventoryMgr::NotifyCartItemCountInfo()
{
	P3_PACKET_CART_COUNT_INFO outpacket;
	outpacket.header = HEADER_ZC_NOTIFY_CARTITEM_COUNTINFO;
	outpacket.count = (short)m_cartItem.GetSize();
	outpacket.maxCount = 100;
	outpacket.weight = m_cartItem.GetWeight();
	outpacket.maxWeight = m_owner->GetCartMaxItemWeight();
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// type: 0 body to store, 1 body to cart, 2 store to body, 3 store to cart, 4 cart to body, 5 cart to store
// OFFSET: 0x004F6A06
// FUNCTION: fn_05609
void CPCItemInventoryMgr::MoveItem(unsigned char type, short index, int count)
{
	// an item of the swap set stays in the body, and nothing moves during a dialog
	switch (type)
	{
	case 0:
	case 1:
	case 6:
	case 10:
		if (IsSwapEquipItem((unsigned short)index, true))
		{
			struct { short PacketType; short index; short count; } refused = { 0xaa7, index, (short)count };
			m_owner->Send(sizeof(refused), (char*)&refused);
			return;
		}
		break;
	}
	if (m_owner->GetOpenWindows(CPC::OPENWINDOW_NPCEVENT) != 0)
	{
		struct { short PacketType; short index; short count; } refused = { 0xaa7, index, (short)count };
		m_owner->Send(sizeof(refused), (char*)&refused);
		return;
	}
	if (type == 0 || type == 1 || type == 6)
	{
		IVItItem* bodyItem = m_bodyItem.SearchItemByIndex(index);
		if (bodyItem == NULL || ConvertPet(bodyItem) != NULL)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x175a, 4, timeGetTime());
			return;
		}
	}
	switch (type)
	{
	// the guild storage: 6 from the body, 7 to the body, 8 from the cart, 9 to the cart. A move puts off the time the
	// storage closes by itself (EFST_GUILD_STORAGE).
	case 6:
	{
		if (!m_owner->IsGuildStoreOpen())
			return;
		CARItemPtr item = m_bodyItem.Remove(index, (short)count);
		if (item.get() != NULL)
		{
			CITP* itp = g_itpMgr.GetITP(item->GetID());
			if (itp == NULL)
				return;
			if (TYPE_QUEST == itp->GetType())
				return;
			if (item->IsMovable() & 0x80)
			{
				if (Add(item, 0, 0, 1, 1) == NULL)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x177d, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
						m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
			}
			else if (Add(item, 8, 0, 1, 0) != NULL)
			{
				m_owner->SetEffective(EFST_GUILD_STORAGE, 120000, m_owner->GetAccountID(), timeGetTime(), 0, 0);
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (m_owner->IsGuildStoreOpen())
						m_owner->WriteGuildStoreLog(item, 1);
					const int logType = m_owner->IsGuildStoreOpen() ? 0x31 : 0x13;
					if (itemLogDB->SetItemLog(logType, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
			}
			else if (Add(item, 0, 7, 1, 0) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1798, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		m_owner->NotifyDeleteItemFromBody(index, (short)count, 4);
		break;
	}
	case 7:
	{
		if (g_bPremium_Service == 1)
		{
			IVItItem* storeItem = m_storeItem.SearchItemByIndex(index);
			if (storeItem == NULL)
				return;
			CITP* itp = g_itpMgr.GetITP(storeItem->GetID());
			if (itp == NULL)
				return;
			const int weight = itp->m_weight * count;
			if (m_owner->GetBodyMaxItemWeight() <= weight + m_owner->m_pcitemInventoryMgr.GetBodyItemWeight())
				return;
		}
		CARItemPtr item = m_storeItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (Add(item, 0, 0, 1, 0) != NULL)
		{
			m_owner->SetEffective(EFST_GUILD_STORAGE, 120000, m_owner->GetAccountID(), timeGetTime(), 0, 0);
			NotifyStoreItemCountInfo(8);
			RefreshItemWeight();
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (m_owner->IsGuildStoreOpen())
					m_owner->WriteGuildStoreLog(item, 0);
				const int logType = m_owner->IsGuildStoreOpen() ? 0x33 : 0x15;
				if (itemLogDB->SetItemLog(logType, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 8, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x17e0, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 8:
	{
		CARItemPtr item = m_cartItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (Add(item, 8, 0, 1, 0) != NULL)
		{
			m_owner->SetEffective(EFST_GUILD_STORAGE, 120000, m_owner->GetAccountID(), timeGetTime(), 0, 0);
			NotifyCartItemCountInfo();
			RefreshItemWeight();
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (m_owner->IsGuildStoreOpen())
					m_owner->WriteGuildStoreLog(item, 1);
				const int logType = m_owner->IsGuildStoreOpen() ? 0x32 : 0x17;
				if (itemLogDB->SetItemLog(logType, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 1, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1804, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 9:
	{
		CARItemPtr item = m_storeItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (g_itpMgr.GetITP(item->GetID()) == NULL)
			return;
		if (item->IsMovable() & 8)
		{
			if (Add(item, 2, 0, 1, 1) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1817, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		else if (Add(item, 1, 0, 1, 0) != NULL)
		{
			m_owner->SetEffective(EFST_GUILD_STORAGE, 120000, m_owner->GetAccountID(), timeGetTime(), 0, 0);
			NotifyStoreItemCountInfo(8);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (m_owner->IsGuildStoreOpen())
					m_owner->WriteGuildStoreLog(item, 0);
				const int logType = m_owner->IsGuildStoreOpen() ? 0x34 : 0x16;
				if (itemLogDB->SetItemLog(logType, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 8, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1830, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 0:
	{
		if (!IsStoreOpen())
			return;
		CARItemPtr item = m_bodyItem.Remove(index, (short)count);
		if (item.get() != NULL)
		{
			CITP* itp = g_itpMgr.GetITP(item->GetID());
			if (itp == NULL)
				return;
			if (TYPE_QUEST == itp->GetType())
				return;
			if (item->IsMovable() & 4)
			{
				if (Add(item, 0, 0, 1, 1) == NULL)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1846, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
						m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
			}
			else if (m_owner->m_store.IsTakeOnly())
			{
				if (Add(item, 0, 0, 1, 1) == NULL)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1850, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
						m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
			}
			else if (IVItItem* added = Add(item, 2, 0, 1, 0))
			{
				if (g_itpMgr.IsCard(item->GetID()))
					UpdateAchievement(m_owner, ACHEVENT_CARD_IN_STORE, 1, m_storeItem.GetCardCount());
				UpdateAchievement(m_owner, ACHEVENT_ITEM_IN_STORE, 1, m_storeItem.GetKindCount());
				if (30000 <= added->GetCount())
					UpdateAchievement(m_owner, ACHEVENT_LIMIT_ITEM_IN_STORE, 1, item->GetID());
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(ITEMLOG_MOVEITEM_BODY_STORE, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", m_owner->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber()))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
			}
			else if (Add(item, 0, 7, 1, 0) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x187d, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		m_owner->NotifyDeleteItemFromBody(index, (short)count, 4);
		break;
	}
	case 1:
	{
		CARItemPtr item = m_bodyItem.Remove(index, (short)count);
		if (item.get() != NULL)
		{
			CITP* itp = g_itpMgr.GetITP(item->GetID());
			if (itp == NULL)
				return;
			if (TYPE_QUEST == itp->GetType())
				return;
			if (item->IsMovable() & 8)
			{
				if (Add(item, 0, 0, 1, 1) == NULL)
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x18ab, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
						m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
			}
			else if (Add(item, 1, 0, 1, 0) != NULL)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(ITEMLOG_MOVEITEM_BODY_CART, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
			}
			else if (Add(item, 0, 0, 1, 1) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x18be, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		m_owner->NotifyDeleteItemFromBody(index, (short)count, 5);
		break;
	}
	case 2:
	{
		if (g_bPremium_Service == 1)
		{
			IVItItem* storeItem = m_storeItem.SearchItemByIndex(index);
			if (storeItem == NULL)
				return;
			CITP* itp = g_itpMgr.GetITP(storeItem->GetID());
			if (itp == NULL)
				return;
			const int weight = itp->m_weight * count;
			if (m_owner->GetBodyMaxItemWeight() <= weight + m_owner->m_pcitemInventoryMgr.GetBodyItemWeight())
				return;
		}
		CARItemPtr item = m_storeItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (Add(item, 0, 0, 1, 0) != NULL)
		{
			NotifyStoreItemCountInfo(2);
			RefreshItemWeight();
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_MOVEITEM_STORE_BODY, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", m_owner->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber()))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 2, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1906, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 3:
	{
		CARItemPtr item = m_storeItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (g_itpMgr.GetITP(item->GetID()) == NULL)
			return;
		if (item->IsMovable() & 8)
		{
			if (Add(item, 2, 0, 1, 1) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1918, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		else if (Add(item, 1, 0, 1, 0) != NULL)
		{
			NotifyStoreItemCountInfo(2);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_MOVEITEM_STORE_CART, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", m_owner->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber()))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 2, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1934, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 4:
	{
		CARItemPtr item = m_cartItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (Add(item, 0, 0, 1, 0) != NULL)
		{
			NotifyCartItemCountInfo();
			RefreshItemWeight();
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_MOVEITEM_CART_BODY, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 1, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1951, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 5:
	{
		if (!IsStoreOpen() && !m_owner->IsGuildStoreOpen())
			return;
		CARItemPtr item = m_cartItem.Remove(index, count);
		if (item.get() == NULL)
			return;
		if (g_itpMgr.GetITP(item->GetID()) == NULL)
			return;
		if (item->IsMovable() & 4)
		{
			if (Add(item, 1, 0, 1, 1) == NULL)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1965, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
					m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		}
		else if (Add(item, 2, 0, 1, 0) != NULL)
		{
			NotifyCartItemCountInfo();
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (m_owner->IsGuildStoreOpen())
					m_owner->WriteGuildStoreLog(item, 1);
				const int logType = m_owner->IsGuildStoreOpen() ? 0x32 : 0x18;
				if (itemLogDB->SetItemLog(logType, m_owner, NULL, item, 0, item->GetCount(), 0, 0, "", m_owner->m_pcitemInventoryMgr.m_storeItem.GetStoreNumber()))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		else if (Add(item, 1, 0, 1, 1) == NULL)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x1988, "Add()\277\300\267\371 AID(%d) GID(%d) ItemID(%d)",
				m_owner->GetAccountID(), m_owner->GetCharacterID(), item->GetID());
		break;
	}
	case 10:
	case 11:
		return;
	}
}

// OFFSET: 0x004F54EC
// FUNCTION: fn_05562
int CPCItemInventoryMgr::GetCountItemOfMyGID(unsigned long ITID)
{
	CITP* itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		return 0;
	const int isApparel = itp->IsApparel();
	const unsigned long GID = m_owner->GetCharacterID();
	if (!isApparel)
	{
		IVItItem* item = m_bodyItem.SearchItemByID_GID(ITID, GID);
		return item != NULL ? item->GetCount() : 0;
	}
	int count = 0;
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	for (std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator(); it != end; ++it)
	{
		IVItItem* item = *it;
		if (ITID == item->GetID() && (item->m_slotInfo.info[0] == 0xfe || item->m_slotInfo.info[0] == 0xff) && item->GetMakerGID() == GID)
			count++;
	}
	return count;
}

// 0x5017c9: tells the client of each item taken away
// OFFSET: 0x005017C9
// FUNCTION: fn_05679
int CPCItemInventoryMgr::RemoveItemOfMyGID(unsigned long ITID, int count)
{
#pragma pack(push, 1)
	struct PACKET_ZC_DELETE_ITEM_FROM_BODY
	{
		short PacketType;
		short DeleteType;
		short Index;
		short Count;
	};
#pragma pack(pop)
	CITP* itp = g_itpMgr.GetITP((ITEMID)ITID);
	if (itp == NULL)
		return 0;
	if (!itp->IsApparel())
	{
		IVItItem* item = m_bodyItem.SearchItemByID_GID((ITEMID)ITID, m_owner->GetCharacterID());
		if (item == NULL)
			return 0;
		CARItemPtr removed = m_bodyItem.Remove(item->m_index, (short)count);
		if (removed.get() != NULL)
		{
			PACKET_ZC_DELETE_ITEM_FROM_BODY packet = { 0x7fa, 0, removed->m_index, removed->m_count };
			m_owner->Send(sizeof(packet), (char*)&packet);
			return 1;
		}
	}
	else
	{
		int removeCnt = 0;
		const unsigned long GID = m_owner->GetCharacterID();
		for (int i = 0; i < count; i++)
		{
			IVItItem* item = m_bodyItem.SearchItemByID_GID((ITEMID)ITID, GID);
			if (item != NULL)
			{
				CARItemPtr removed = m_bodyItem.Remove(item->m_index, 1);
				PACKET_ZC_DELETE_ITEM_FROM_BODY packet = { 0x7fa, 0, removed->m_index, removed->m_count };
				m_owner->Send(sizeof(packet), (char*)&packet);
				removeCnt++;
			}
		}
		if (count == removeCnt)
			return 1;
	}
	return 0;
}

// OFFSET: 0x004F41A4
// FUNCTION: fn_05542
void CPCItemInventoryMgr::CreateItemOfMyGID(unsigned long ITID, int count, unsigned long sGID)
{
	CITP* itp = g_itpMgr.GetITP((ITEMID)ITID);
	if (itp == NULL)
		return;
	unsigned long GID = sGID == 0 ? m_owner->GetCharacterID() : sGID;
	if (!itp->IsApparel())
	{
		CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, count);
		if (newItem.get() == NULL)
			return;
		newItem->m_isIdentified = true;
		EQUIPSLOTINFO newSlotInfo;
		newSlotInfo.info[0] = 0xfe;
		newSlotInfo.info[1] = 0;
		newSlotInfo.info[2] = LOWORD(GID);
		newSlotInfo.info[3] = HIWORD(GID);
		newItem->m_slotInfo = newSlotInfo;
		Add(newItem, 0, 0, 1, 0);
	}
	else
	{
		for (int i = 0; i < count; i++)
		{
			CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, 1);
			if (newItem.get() == NULL)
				return;
			newItem->m_isIdentified = true;
			EQUIPSLOTINFO newSlotInfo;
			newSlotInfo.info[0] = 0xfe;
			newSlotInfo.info[1] = 0;
			newSlotInfo.info[2] = LOWORD(GID);
			newSlotInfo.info[3] = HIWORD(GID);
			newItem->m_slotInfo = newSlotInfo;
			Add(newItem, 0, 0, 1, 0);
		}
	}
	RefreshItemWeight();
}

// OFFSET: 0x004F52E2
// FUNCTION: fn_05555
int CPCItemInventoryMgr::GetBodyItemCount(ITEMID id, int& value)
{
	IVItItem* item = m_bodyItem.SearchItemByID(id, false);
	value = 0;
	short count = -1;
	if (item != NULL)
		count = item->GetCount();
	else
	{
		item = m_equipedItem.SearchItemByID(id, false);
		if (item != NULL)
			count = item->GetCount();
		else
			return 0;
	}
	value = count;
	return 1;
}

// OFFSET: 0x004F57B5
// FUNCTION: fn_05576
int CPCItemInventoryMgr::GetJustBodyItemCount(ITEMID id, int& value)
{
	IVItItem* item = m_bodyItem.SearchItemByID(id, false);
	value = 0;
	if (item != NULL)
	{
		value = item->GetCount();
		return 1;
	}
	return 0;
}

// OFFSET: 0x004F57E0
// FUNCTION: fn_05577
int CPCItemInventoryMgr::GetJustEquipItemCount(ITEMID id, int& value)
{
	IVItItem* item = m_equipedItem.SearchItemByID(id, false);
	value = 0;
	if (item != NULL)
	{
		value = item->GetCount();
		return 1;
	}
	return 0;
}

// OFFSET: 0x004FC341
// FUNCTION: fn_05651
void CPCItemInventoryMgr::OnSetBodyItem(int npcAID, int ITID, int count)
{
	if (count < 0)
		return;
	IVItItem* item = m_bodyItem.SearchItemByID((ITEMID)ITID, false);
	if (item == NULL)
	{
		CARItemPtr aitem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, count);
		if (aitem.get() == NULL)
			return;
		IVItItem* added = Add(aitem, 0, 0, 1, 0);
		if (added != NULL)
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_NPC_SETITEM, m_owner, NULL, added, 0, count, 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
	}
	else if (item->GetCount() <= count)
	{
		CARItemPtr aitem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, count - item->GetCount());
		if (aitem.get() == NULL)
			return;
		IVItItem* added = Add(aitem, 0, 0, 1, 0);
		if (added != NULL)
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_NPC_SETITEM, m_owner, NULL, added, 0, count - item->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
	}
	else
	{
		m_bodyItem.Delete(item->GetIndex(), (short)(item->GetCount() - count));
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_NPC_SETITEM, m_owner, NULL, item, 0, item->GetCount() - count, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
}

// OFFSET: 0x004F39ED
// FUNCTION: fn_05534
void CPCItemInventoryMgr::CloseStore()
{
	Request saverequest;
	saverequest.SetID(3);
	Save(&saverequest);
	saverequest.SetID(5);
	Save(&saverequest);
	if (m_owner->m_isGuildStoreOpen)
	{
		saverequest.SetID(21);
		Save(&saverequest);
	}
	else
	{
		saverequest.SetID(4);
		Save(&saverequest);
	}
}

// 0x4f5d8b: 0 when the items fit, else why not (names ours)
// OFFSET: 0x004F5D8B
// FUNCTION: fn_05593
int CPCItemInventoryMgr::IsAddableMoreItemToBody(ITEMID ITID, short count, CPC* other)
{
	CITP* itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		return -1;
	if (CheckMaxItemCount(ITID, count) != 0)
		return BODYITEM_TOO_MANY;
	int otherExchangeitemWeight = 0;
	int otherExchangeitemSize = 0;
	if (other != NULL)
	{
		otherExchangeitemWeight = other->m_pcitemInventoryMgr.GetExchangeItemWeight();
		otherExchangeitemSize = other->m_pcitemInventoryMgr.GetExchangeItemSize();
	}
	const int weight = itp->m_weight * count;
	if (m_owner->GetBodyMaxItemWeight() < weight + GetBodyItemWeight() + otherExchangeitemWeight)
		return BODYITEM_TOO_HEAVY;
	if (m_owner->GetBodyMaxItemSize() < GetBodyItemSize() + otherExchangeitemSize + 1)
		return BODYITEM_NO_PLACE;
	return 0;
}

// OFFSET: 0x004F9819
// FUNCTION: fn_05631
void CPCItemInventoryMgr::OnExecExchangeItem(int par1, __int64 ExchangeIdentity)
{
	P3_PACKET_EXEC_EXCHANGE_ITEM outpacket;
	outpacket.header = HEADER_ZC_EXEC_EXCHANGE_ITEM;
	CPC* other = (CPC*)CCharacterMgr::GetObj()->FindCharacter(par1, 0);
	if (other == NULL || (unsigned long)par1 != m_owner->m_exchangeItemInfo.AID)
	{
		outpacket.result = 1;
	}
	else
	{
		int money = m_exchangeItem.GetMoney();
		if (money > 0)
		{
			other->AddMoney(money);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_EXECEXCHANGEITEM, m_owner, other, NULL, money, 0, 0, ExchangeIdentity, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		while (CARItemPtr item = m_exchangeItem.GetFirstItem())
		{
			item->m_isFavorite = false;
			{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_EXECEXCHANGEITEM, m_owner, other, item, 0, item->GetCount(), 0, ExchangeIdentity, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			}
			other->m_pcitemInventoryMgr.Add(item, 0, 0, 1, 0);
		}
		other->m_pcitemInventoryMgr.RefreshItemWeight();
		RefreshItemWeight();
		outpacket.result = 0;
	}
	m_owner->ResetExchangeItemInfo();
	m_exchangeItem.Reset();
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
	CSaveAllADBWork* cpDBWork = CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Get();
	if (cpDBWork != NULL)
	{
		cpDBWork->Init(CSaveAllADBWork::AFTER_ACTION_XXX, m_owner->GetAccountID(), m_owner->GetCharacterID());
		m_owner->GetDBInfo(4, cpDBWork->m_CharacterData.m_data);
		memcpy_s(cpDBWork->m_CharacterData.m_characterName, sizeof(cpDBWork->m_CharacterData.m_characterName),
			m_owner->m_characterInfo.characterName, 24);
		m_owner->GetExtendInfo(cpDBWork->m_CharacterData.m_InfoEx2);
		cpDBWork->m_CharacterData.m_bActive = true;
		m_owner->m_pcitemInventoryMgr.GetBodyItemDBFormat(cpDBWork->m_BodyItemData.m_ItemDBFmtBuffer);
		cpDBWork->m_BodyItemData.m_bActive = true;
		if (!NAsyncDBMgr::GetObj()->RequestWork(cpDBWork))
			CObjectRecycleMgr<CSaveAllADBWork>::Instance()->Put(cpDBWork);
	}
}

// Numbers the vending stores of this zone, from 1.
class CMCStoreUIDGenerator
{
public:
	CMCStoreUIDGenerator() : m_lastID(0) {}
	unsigned long Generate() { return ++m_lastID; }
private:
	unsigned long m_lastID;
};


// OFFSET: 0x004FBB90
// FUNCTION: fn_05647
void CPCItemInventoryMgr::OnReqOpenMCStore2(int len, char* buf)
{
	unsigned long& MCUIDGenerator = g_MCStoreUniqueID;
	P3_MCSTORE_OPEN_REQ2 packet;
	memset(&packet, 0, sizeof(packet));
	memcpy_s(&packet, sizeof(packet), buf, sizeof(packet));
	m_mcStoreItem.SetMCStoreName(std::string(packet.name, sizeof(packet.name) - 1));
	unsigned int contentLength = len - sizeof(P3_MCSTORE_OPEN_REQ2);
	std::vector<ITEMID> NotMoveItemList;
	NotMoveItemList.clear();
	if (contentLength >= 8)
	{
		unsigned int begin = 8;
		while (contentLength >= begin)
		{
			P3_MCSTORE_ITEM content = { 0 };
			memcpy_s(&content, sizeof(content), buf + sizeof(P3_MCSTORE_OPEN_REQ2) + begin - 8, sizeof(content));
			begin += 8;
			if (content.price > g_MaxZenyStore || content.price < 0)
				content.price = g_MaxZenyStore;
			IVItItem* pIVItItem = m_cartItem.SearchItemByIndex(content.index);
			if (pIVItItem == NULL)
			{
				m_owner->ResetEffective(EFST_STOP, 0);
				m_owner->m_lockCounter--;
				m_owner->CancelMCStore();
				PACKET_ZC_ACK_OPENSTORE2 outpacket_open;
				outpacket_open.PacketType = 0xa28;
				outpacket_open.result = 1;
				m_owner->Send(sizeof(outpacket_open), (char*)&outpacket_open);
				return;
			}
			if (pIVItItem->IsMovable() & 2)
			{
				if (NotMoveItemList.end() == std::find(NotMoveItemList.begin(), NotMoveItemList.end(), pIVItItem->GetID()))
					NotMoveItemList.push_back(pIVItItem->GetID());
			}
			else
			{
				CARItemPtr removed = m_cartItem.Remove(content.index, content.count);
				if (removed == NULL)
				{
					m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x20d9, 4, timeGetTime());
					return;
				}
				m_mcStoreItem.Add(removed, content.price, 1);
			}
		}
	}
	if (m_mcStoreItem.GetSize() > 0)
	{
		m_MCStoreUniqueID = ++MCUIDGenerator;
		NotifyMYMCStoreItemInfo();
		P3_PACKET_MCSTORE_ENTRY outpacket = { 0 };
		outpacket.header = HEADER_ZC_STORE_ENTRY;
		outpacket.AID = m_owner->GetAccountID();
		memcpy_s(outpacket.name, sizeof(outpacket.name), m_mcStoreItem.GetMCStoreName(), sizeof(outpacket.name));
		m_owner->MultiCast((char*)&outpacket, sizeof(outpacket));
		for (std::vector<CARItemPtr>::iterator begin = m_mcStoreItem.GetDataBeginIterator(); begin != m_mcStoreItem.GetDataEndIterator(); ++begin)
		{
			IVItItem* itemInfo = *begin;
			if (itemInfo == NULL)
				continue;
			CITP* itp = g_itpMgr.GetITP(itemInfo->GetID());
			if (itp == NULL)
				continue;
			STORE_SEARCH2::CData in_NewData;
			STORE_SEARCH2::CData* info = &in_NewData;
			info->x = (short)m_owner->m_pathInfo.m_moveInfo.xPos;
			info->y = (short)m_owner->m_pathInfo.m_moveInfo.yPos;
			info->AID = m_owner->GetAccountID();
			info->StoreName = packet.name;
			info->price = m_mcStoreItem.GetPrice(itemInfo->GetIndex());
			info->count = itemInfo->GetCount();
			info->ITID = itemInfo->GetID();
			info->ItemType = (unsigned char)itp->GetType();
			if (itemInfo->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
			{
				info->refiningLevel = ((IVItEquipItem*)itemInfo)->GetRefiningLevel();
				info->CardSlot = itemInfo->m_slotInfo;
				*(ITEM_RANDOM_OPTIONS*)info->randomOption = *(const ITEM_RANDOM_OPTIONS*)itemInfo->m_randomOption;
			}
			info->SSI_ID = m_mcStoreItem.GetSSI_ID(itemInfo->GetIndex());
			STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertMCStore(m_owner->GetMapID(), in_NewData);
		}
	}
	else
	{
		P3_PACKET_MCSTORE_CLOSE outpacket;
		outpacket.header = HEADER_ZC_PC_PURCHASE_MYITEMLIST;
		outpacket.AID = m_owner->GetAccountID();
		outpacket.length = sizeof(outpacket);
		CCharacterMgr::GetObj()->SendMsg(m_owner, m_owner, CM_SEND_PACKET, 8, (int)&outpacket, 0, MSGpar::CVar());
		m_owner->m_lockCounter--;
		m_owner->ResetEffective(EFST_STOP, 0);
		m_owner->CancelMCStore();
	}
	if (NotMoveItemList.size() > 0)
	{
		P3_PACKET_NOTMOVEITEMLIST outpacket_notmovitemlist;
		int size = (int)(NotMoveItemList.size() * sizeof(ITEMID));
		outpacket_notmovitemlist.header = HEADER_ZC_MCSTORE_NOTMOVEITEM_LIST;
		outpacket_notmovitemlist.length = (unsigned short)(size + 4);
		CCharacterMgr::GetObj()->SendMsg(m_owner, m_owner, CM_SEND_PACKET, 4, (int)&outpacket_notmovitemlist, 0, MSGpar::CVar());
		CCharacterMgr::GetObj()->SendMsg(m_owner, m_owner, CM_SEND_PACKET, size, (int)&NotMoveItemList[0], 0, MSGpar::CVar());
	}
	PACKET_ZC_ACK_OPENSTORE2 outpacket_open;
	outpacket_open.PacketType = 0xa28;
	outpacket_open.result = 0;
	m_owner->Send(sizeof(outpacket_open), (char*)&outpacket_open);
}

// OFFSET: 0x004F8B02
// FUNCTION: fn_05619
void CPCItemInventoryMgr::NotifyItemInfoInMCStore(unsigned long AID)
{
	if (!m_mcStoreItem.IsMCStoreOpen())
		return;
	CPC* buyer = (CPC*)CCharacterMgr::GetObj()->FindCharacter(AID, 0);
	if (buyer == NULL)
		return;
	CListPacket<P3_PACKET_MCSTORE_ITEMLIST> packet;
	packet.GetHeader()->header = HEADER_ZC_PC_PURCHASE_ITEMLIST_FROMMC2;
	packet.GetHeader()->mcUniqueID = m_MCStoreUniqueID;
	packet.GetHeader()->AID = m_owner->GetAccountID();
	for (std::vector<CARItemPtr>::iterator it = m_mcStoreItem.GetDataBeginIterator(); it != m_mcStoreItem.GetDataEndIterator(); ++it)
	{
		IVItItem* pItem = *it;
		P3_MCSTORE_BUYER_LIST_ITEM item;
		SecureZeroMemory(&item, sizeof(item));
		CITP* itp = g_itpMgr.GetITP(pItem->GetID());
		if (itp == NULL)
			continue;
		item.index = pItem->GetIndex();
		item.type = (unsigned char)itp->GetType();
		item.price = m_mcStoreItem.GetPrice(pItem->GetIndex());
		item.count = pItem->GetCount();
		item.isIdentified = pItem->m_isIdentified;
		item.ITID = pItem->GetID();
		item.slot = pItem->m_slotInfo;
		if (pItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			item.isDamaged = ((IVItEquipItem*)pItem)->m_isDamaged;
			item.refiningLevel = ((IVItEquipItem*)pItem)->GetRefiningLevel();
			if (pItem->HasRandomOption())
				*(ITEM_RANDOM_OPTIONS*)item.randomOption = *(const ITEM_RANDOM_OPTIONS*)pItem->m_randomOption;
			item.location = itp->GetLocation(buyer->m_characterInfo.job);
			item.viewSprite = itp->GetClass();
		}
		else
		{
			item.isDamaged = 0;
			item.refiningLevel = 0;
		}
		packet.Add((const char*)&item, sizeof(item));
	}
	packet.GetHeader()->length = (unsigned short)packet.size();
	buyer->Send((short)packet.GetHeader()->length, (const char*)packet.GetHeader());
}

// OFFSET: 0x004F8D1E
// FUNCTION: fn_05621
void CPCItemInventoryMgr::NotifyMYMCStoreItemInfo()
{
	char buf[0x400];
	P3_PACKET_MCSTORE_MYITEMLIST outpacket;
	outpacket.header = HEADER_ZC_PC_PURCHASE_MYITEMLIST;
	outpacket.AID = m_owner->GetAccountID();
	int count = 0;
	std::vector<CARItemPtr>::iterator it = m_mcStoreItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_mcStoreItem.GetDataEndIterator();
	for (; it != end; ++it)
	{
		IVItItem* pItem = *it;
		P3_MCSTORE_LIST_ITEM item;
		SecureZeroMemory(&item, sizeof(item));
		CITP* itp = g_itpMgr.GetITP(pItem->GetID());
		if (itp == NULL)
			continue;
		item.count = pItem->GetIndex();  // this list has the index first, the other one the count
		item.type = (unsigned char)itp->GetType();
		item.price = m_mcStoreItem.GetPrice(pItem->GetIndex());
		item.index = pItem->GetCount();
		item.isIdentified = pItem->m_isIdentified;
		item.ITID = pItem->GetID();
		if (pItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			item.isDamaged = ((IVItEquipItem*)pItem)->m_isDamaged;
			item.refiningLevel = ((IVItEquipItem*)pItem)->GetRefiningLevel();
			memcpy_s(&item.slot, sizeof(item.slot), &pItem->m_slotInfo, sizeof(item.slot));
			if (pItem->HasRandomOption())
				*(ITEM_RANDOM_OPTIONS*)item.randomOption = *(const ITEM_RANDOM_OPTIONS*)pItem->m_randomOption;
		}
		else
		{
			item.isDamaged = 0;
			item.refiningLevel = 0;
			memcpy_s(&item.slot, sizeof(item.slot), &pItem->m_slotInfo, sizeof(item.slot));
		}
		memcpy_s(buf + count, sizeof(buf) - count, &item, sizeof(item));
		count += sizeof(item);
	}
	outpacket.length = (unsigned short)(count + 8);
	CCharacterMgr::GetObj()->SendMsg(m_owner, m_owner, CM_SEND_PACKET, 8, (int)&outpacket, 0, MSGpar::CVar());
	CCharacterMgr::GetObj()->SendMsg(m_owner, m_owner, CM_SEND_PACKET, count, (int)buf, 0, MSGpar::CVar());
}

// OFFSET: 0x004F2F18
// FUNCTION: fn_05525
void CPCItemInventoryMgr::CancelMCStore()
{
	while (CARItemPtr item = m_mcStoreItem.GetFirstItem())
		Add(item, 1, 0, 1, 1);
	if (m_mcStoreItem.IsMCStoreOpen())
	{
		CPC* pc = m_owner;
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteMCStore(pc->GetMapID(), pc->GetAccountID());
	}
	m_mcStoreItem.Reset();
	m_owner->ResetEffective(EFST_STOP, 0);
}

// 0x4f9183, name ours: tells the seller what somebody bought in the vending store
// OFFSET: 0x004F9183
// FUNCTION: fn_05624
static void NotifyMCStoreSold(CPC* in_pSeller, short in_Index, short in_Count, int in_Zeny, CPC* in_pBuyer)
{
	P3_PACKET_MCSTORE_SOLD packet = { 0 };
	packet.header = 0x9e5;
	packet.index = in_Index;
	packet.count = in_Count;
	packet.zeny = in_Zeny;
	packet.buyerGID = in_pBuyer->GetCharacterID();
	packet.time = (int)time(NULL);
	in_pSeller->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x0050056A
// FUNCTION: fn_05673
void CPCItemInventoryMgr::PurchaseItemFromMCStore(unsigned long targetAID, int contentLength, char* buf, unsigned long in_MCStoreUniqueID)
{
	if (contentLength % 4 != 0)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2610, 4, timeGetTime());
		return;
	}
	if (m_owner->GetEffective(EFST_NOACTION_WAIT, 0) != 0)
		return;
	CPC* other = (CPC*)CCharacterMgr::GetObj()->FindCharacter(targetAID, 0);
	if (other == NULL)
		return;
	P3_PACKET_MCSTORE_BUY_RESULT packet;
	packet.header = HEADER_ZC_PC_PURCHASE_RESULT_FROMMC;
	if (m_owner->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen())
	{
		packet.result = 15;
		m_owner->Send(sizeof(packet), (char*)&packet);
		return;
	}
	if (in_MCStoreUniqueID != (unsigned long)other->m_pcitemInventoryMgr.m_MCStoreUniqueID)
	{
		packet.result = 6;
		m_owner->Send(sizeof(packet), (char*)&packet);
		return;
	}
	P3_MCSTORE_BUY_ENTRY content;
	unsigned long sumOfTotal = 0;
	__int64 sumOfTax = 0;
	__int64 sumOfReceived = 0;  // what the seller gets
	if ((unsigned int)contentLength >= 4)
	{
		unsigned int begin = 4;
		do
		{
			CPCMCStoreItemIV& mcStore = other->m_pcitemInventoryMgr.m_mcStoreItem;
			memcpy_s(&content, sizeof(content), buf + begin - 4, sizeof(content));
			begin += 4;
			packet.index = content.index;
			IVItItem* item = mcStore.SearchItemByIndex(content.index);
			if (item == NULL)
			{
				packet.result = 4;
				packet.count = 0;
				m_owner->Send(sizeof(packet), (char*)&packet);
				continue;
			}
			if (content.count <= 0 || item->GetCount() < content.count)
			{
				packet.result = 4;
				packet.count = item->GetCount();
				m_owner->Send(sizeof(packet), (char*)&packet);
				continue;
			}
			const short org_itemcnt = item->GetCount();
			const unsigned long SSI_ID = mcStore.GetSSI_ID(content.index);
			if (g_itpMgr.GetITP(item->GetID()) == NULL)
			{
				packet.result = 4;
				packet.count = item->GetCount();
				m_owner->Send(sizeof(packet), (char*)&packet);
				continue;
			}
			const int price = mcStore.GetPrice(content.index);
			const __int64 checkTotal = (__int64)content.count * price;
			const int total = content.count * price;
			if (checkTotal > 0x7fffffff || m_owner->m_characterInfo.money < total || price > g_MaxZenyStore || total < 0)
			{
				packet.result = 1;
				m_owner->Send(sizeof(packet), (char*)&packet);
				continue;
			}
			const __int64 tax = CStoreAssistantTax()(price) * content.count;  // the seller pays it
			const __int64 received = total - tax;
			if (!other->IsAddableMoney(received))
			{
				packet.result = 8;
				m_owner->Send(sizeof(packet), (char*)&packet);
				continue;
			}
			// the item itself changes hands
			CARItemPtr removed = mcStore.Remove(content.index, content.count);
			if (removed.get() == NULL)
				return;
			const short storeIndex = removed->m_index;
			STORE_SEARCH2::CData searchData = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GetMCStore(other->GetMapID(),
				item->GetID(), SSI_ID);
			STORE_SEARCH2::CStoreSearchMgr2::GetObj()->UpdateMCStore(other->GetMapID(), SSI_ID, org_itemcnt - content.count);
			if (Add(removed, 0, 0, 1, 0) != NULL)
			{
				removed->m_isFavorite = false;
				AEGIS_ADDITEMLOG(4, m_owner, other, removed, total, removed->GetCount(), 0, "", 0);
				if (tax > 0)
					AEGIS_ADDITEMLOG(ITEMLOG_STORE_TAX, m_owner, other, removed, (int)tax, removed->GetCount(), 0, "", 0);
				UpdateAchievement(other, ACHEVENT_INDIVIUAL_ITEM_PRICE, (int)received, removed->GetID());  // 0x500ad7
				m_owner->DeleteMoney(total);
				other->AddMoney((int)received);
				NotifyMCStoreSold(other, content.index, content.count, (int)received, m_owner);
				RefreshItemWeight();
				UpdateAchievement(m_owner, ACHEVENT_SELL_MARKET_ITEM_ZENY, 1, price);  // 0x500b3f: the buyer
				sumOfTotal += total;
				sumOfReceived += received;
				sumOfTax += tax;
			}
			else
			{
				// back into the store, under a new number of the store search
				removed->m_index = storeIndex;
				mcStore.Add(removed, price, 0);
				STORE_SEARCH2::CStoreSearchMgr2::GetObj()->UpdateMCStore(other->GetMapID(), searchData.SSI_ID, 0);
				searchData.SSI_ID = mcStore.GetSSI_ID(storeIndex);
				STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertMCStore(other->GetMapID(), searchData);
			}
		} while ((unsigned int)contentLength >= begin);
	}
	if (sumOfTotal != 0)  // 0x500ca7
	{
		UpdateAchievement(m_owner, ACHEVENT_PRICE_FOR_MARKET2, (int)sumOfTotal);
		UpdateAchievement(other, ACHEVENT_PRICE_FOR_MARKET, (int)sumOfReceived);
	}
	if (sumOfTotal >= (unsigned long)g_MaxZenyStoreLog)
	{
		AEGIS_ADDITEMLOG(4, m_owner, other, NULL, sumOfTotal, 0, 0, "", 0);
		if (sumOfTax > 0)
			AEGIS_ADDITEMLOG(ITEMLOG_STORE_TAX, m_owner, other, NULL, (int)sumOfTax, 0, 0, "", 0);
	}
}

// OFFSET: 0x004F8CAE
// FUNCTION: fn_05620
void CPCItemInventoryMgr::NotifyMCStore(unsigned long AID)
{
	P3_PACKET_MCSTORE_ENTRY outpacket;
	outpacket.header = HEADER_ZC_STORE_ENTRY;
	outpacket.AID = m_owner->GetAccountID();
	memcpy_s(outpacket.name, sizeof(outpacket.name), m_mcStoreItem.GetMCStoreName(), sizeof(outpacket.name));
	g_characterMgr.SendMsg(m_owner, AID, CM_SEND_PACKET, sizeof(outpacket), (int)&outpacket, 0 , MSGpar::CVar());
}

// OFFSET: 0x004F6212
// FUNCTION: fn_05601
int CPCItemInventoryMgr::IsMCStoreOpen()
{
	return m_mcStoreItem.IsMCStoreOpen();
}

// The items on their way from a cancelled exchange back to the body (vtable 0x731dbc, whose type name gives the class).
class CPCDummyItemIV : public CPCItemInventory
{
public:
	CPCDummyItemIV(CPCItemInventoryMgr* in_pOwner);
	virtual ~CPCDummyItemIV();
	virtual void Reset();
};

// OFFSET: 0x004366AB
// FUNCTION: fn_01690
CPCDummyItemIV::CPCDummyItemIV(CPCItemInventoryMgr* in_pOwner)
{
	Init();
	m_owner = in_pOwner;
}

// OFFSET: 0x004366E6
// FUNCTION: fn_01691
CPCDummyItemIV::~CPCDummyItemIV()
{
	Reset();
}


// OFFSET: 0x00436763
// FUNCTION: fn_01694
void CPCDummyItemIV::Reset()
{
	CPCItemInventory::Reset();
}


// OFFSET: 0x004F2E11
// FUNCTION: fn_05524
void CPCItemInventoryMgr::CancelExchangeItem()
{
	// the exchange is emptied before the body gets the items back
	CPCDummyItemIV items(this);
	m_owner->AddMoney(m_exchangeItem.GetMoney());
	while (CARItemPtr item = m_exchangeItem.GetFirstItem())
		items.Add(item, 0, 1);
	m_exchangeItem.Clear();
	while (CARItemPtr item = items.GetFirstItem())
		Add(item, 0, 0, 1, 0);
}

// OFFSET: 0x004F8F28
// FUNCTION: fn_05622
void CPCItemInventoryMgr::NotifyMySellableItem()
{
	// 0x4f8f28: the whole list (ASB6 stops after 1000 bytes), without the items of the swap set
	const double percent = (float)m_owner->m_pcSkill.GetOverChargePercent() / 100.0;
	float overcharge = (float)(percent < 1.25 ? percent : 1.25);
	if (m_owner->IsCrazyKiller())
		overcharge = (float)(overcharge + 0.1);
	CListPacket<P3_PACKET_SELLABLE_LIST> packet;
	packet.GetHeader()->header = HEADER_ZC_PC_SELL_ITEMLIST;
	for (std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator(); it != m_bodyItem.GetDataEndIterator(); ++it)
	{
		IVItItem* item = *it;
		CITP* itp = g_itpMgr.GetITP(item->GetID());
		if (itp != NULL && !IsSwapEquipItem(item->GetIndex(), false) && 7 != itp->GetType() && (item->IsMovable() & 0x10) == 0)
		{
			P3_SELLABLE_ITEM entry;
			entry.price = (int)(itp->m_price * 0.5);
			entry.overchargePrice = (int)((float)itp->m_price * overcharge * 0.5);
			entry.index = item->GetIndex();
			packet.Add((const char*)&entry, sizeof(entry));
		}
	}
	packet.GetHeader()->length = (short)packet.size();
	m_owner->Send((short)packet.GetHeader()->length, (const char*)packet.GetHeader());
}

// OFFSET: 0x00500EAD
// FUNCTION: fn_05674
void CPCItemInventoryMgr::PurchaseItemR2(int in_Length, const char* in_pData)
{
#pragma pack(push, 1)
	struct PURCHASE_ITEM  // name ours: the item number has 32 bits
	{
		short count;
		int ITID;
	};
#pragma pack(pop)
	const unsigned int length = in_Length;
	const unsigned int itemCount = length / sizeof(PURCHASE_ITEM);
	if (length % sizeof(PURCHASE_ITEM) != 0)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 10411, 4, timeGetTime());
		return;
	}
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_owner->m_lastNPCAID, 1);
	if (npc == NULL || m_owner->IsMyArea(npc, 18) == 0)
		return;
	int discount = m_owner->m_pcSkill.GetDiscountPercent() > 75 ? m_owner->m_pcSkill.GetDiscountPercent() : 75;
	int result = -1;
	unsigned int Cnt = 1;
	for (const PURCHASE_ITEM* pPurchaseItem = (const PURCHASE_ITEM*)in_pData; Cnt <= itemCount; Cnt++, pPurchaseItem++)
	{
		if (pPurchaseItem->count <= 0 || 30000 < pPurchaseItem->count)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 10432, 4, timeGetTime());
			return;
		}
		const int tradeNumber = m_owner->m_InstantVar(CInstantVar::TRADE_NUMBER);
		const int ITID = pPurchaseItem->ITID;
		if (((CNpcEvt*)npc)->IsSellItem(ITID, tradeNumber) == 0)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 10441, 4, timeGetTime());
			return;
		}
		CITP* itp = g_itpMgr.GetITP(ITID);
		if (itp == NULL)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 10455, 4, timeGetTime());
			return;
		}
		const __int64 percent = discount;
		__int64 price = percent * itp->m_price;
		if (price >= 200)
			price /= 100;
		else
			price = 1;
		const __int64 totalprice = (__int64)pPurchaseItem->count * (int)price;
		if (totalprice <= 0 || totalprice > 0x7fffffff)
		{
			result = 1;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 10467, 4, timeGetTime());
			break;
		}
		if ((__int64)m_owner->m_characterInfo.money < totalprice)
		{
			result = 1;
			break;
		}
		const int isAddable = IsAddableMoreItemToBody(ITID, pPurchaseItem->count, NULL);
		if (isAddable != 0)
		{
			switch (isAddable)
			{
			case BODYITEM_TOO_HEAVY:
				result = 2;
				break;
			case BODYITEM_NO_PLACE:
				result = 3;
				break;
			case 3:
			case BODYITEM_TOO_MANY:
				result = 9;
				break;
			}
			break;
		}
		result = 0;
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, pPurchaseItem->count);
		if (item.get() == NULL)
			return;
		item->m_isIdentified = true;
		IVItItem* pItem = Add(item, 0, 0, 1, 0);
		if (pItem == NULL)
			return;
		m_owner->DeleteMoney((int)totalprice);
		RefreshItemWeight();
		AEGIS_ADDITEMLOG(5, m_owner, (CPC*)npc, pItem, (int)totalprice, pPurchaseItem->count, 0, "", 0);
	}
	if (result != -1)
	{
		P3_PACKET_DEAL_RESULT outpacket;
		outpacket.header = HEADER_ZC_PC_PURCHASE_RESULT;
		outpacket.result = (unsigned char)result;
		m_owner->NotifyParameter(VAR_MONEY, 0);
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
	}
}

// OFFSET: 0x00503010
// FUNCTION: fn_05697
void CPCItemInventoryMgr::SellItem(const std::vector<CZ_SELL_ITEM>& in_SellItemList, float in_overcharge)
{
	CCharacter* npc = CCharacterMgr::GetObj()->FindCharacter(m_owner->m_lastNPCAID, 1);
	if (npc == NULL || m_owner->IsMyArea(npc, 18) == 0)
		return;
	__int64 soldPrice = 0;  // name ours
	int result = 0;
	std::vector<CZ_SELL_ITEM>::const_iterator iter = in_SellItemList.begin();
	for (; iter != in_SellItemList.end(); ++iter)
	{
		IVItItem* pSellIVItItem = SearchItem(0, iter->index);
		if (pSellIVItItem == NULL || iter->count < 0 || (unsigned short)iter->count >= 30000
			|| pSellIVItItem->GetCount() < iter->count || ConvertPet(pSellIVItItem) != NULL)
		{
			result = 1;
			break;
		}
		CITP* itp = g_itpMgr.GetITP(pSellIVItItem->GetID());
		if (itp == NULL)
		{
			result = 1;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2997, 4, timeGetTime());
			break;
		}
		if (7 == itp->GetType())
		{
			result = 1;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x299f, 4, timeGetTime());
			break;
		}
		int price = (int)(itp->m_price * in_overcharge * 0.5);
		__int64 totalprice = price * iter->count;
		if (!m_owner->IsAddableMoney(totalprice))
		{
			result = 1;
			break;
		}
		if (IsSwapEquipItem((unsigned short)iter->index, true))
		{
			result = 1;
			break;
		}
		if (pSellIVItItem->IsMovable() & 0x10)
		{
			result = 1;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x29c8, 4, timeGetTime());
			break;
		}
		CARItemPtr pRemoveIVItItem = Remove(0, iter->index, iter->count);
		if (pRemoveIVItItem == NULL)
		{
			result = 1;
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2a18, 4, timeGetTime());
			break;
		}
		m_owner->NotifyDeleteItemFromBody(iter->index, iter->count, 6);
		m_owner->AddMoney((int)totalprice);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_SELLITEM, m_owner, NULL, pRemoveIVItItem, (int)totalprice, iter->count, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		FreeInventoryItem(pRemoveIVItItem);
		soldPrice += totalprice;
	}
	// 0x4aef2e: a sale of a million zeny or more gets a record of its own
	if (soldPrice >= 1000000)
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			itemLogDB->SetMoneyLog(0x2f, m_owner, NULL, (int)soldPrice, 0, 0, 0);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	P3_PACKET_DEAL_RESULT outpacket;
	outpacket.header = HEADER_ZC_PC_SELL_RESULT;
	outpacket.result = (unsigned char)result;
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x004F97CA
// FUNCTION: fn_05630
void CPCItemInventoryMgr::OnExchangeItem(int par1)
{
	P3_PACKET_NPCSERVER_EXCHANGE outpacket;
	outpacket.header = 0x2719;
	const P3_PACKET_EXCHANGE_REQUEST* request = (const P3_PACKET_EXCHANGE_REQUEST*)par1;
	outpacket.npcAID = request->npcAID;
	outpacket.AID = request->AID;
	outpacket.type = 3;
	outpacket.value = 0;
	CCharacterMgr::GetObj()->SendToNPCServer(0xf, (char*)&outpacket);
}

// OFFSET: 0x004F53C6
// FUNCTION: fn_05559
int CPCItemInventoryMgr::GetBodyItemWeightByPercent()
{
	int maxWeight = m_owner->GetBodyMaxItemWeight() > 1 ? m_owner->GetBodyMaxItemWeight() : 1;
	return GetBodyItemWeight() * 100 / maxWeight;
}

// OFFSET: 0x004F576B
// FUNCTION: fn_05574
CITP* CPCItemInventoryMgr::GetITPEquipedWeapon()
{
	return m_equipedItem.GetITPEquipedWeapon();
}

// OFFSET: 0x004F5616
// FUNCTION: fn_05569
short CPCItemInventoryMgr::GetEquipedWeaponType()
{
	CITP* itp = m_equipedItem.GetITPEquipedWeapon();
	return itp == NULL ? 0 : itp->GetClass();
}

// OFFSET: 0x004F5760
// FUNCTION: fn_05573
CITP* CPCItemInventoryMgr::GetITPEquipedArmor()
{
	return m_equipedItem.GetITPEquipedArmor();
}

// OFFSET: 0x0048B4C0
// FUNCTION: fn_03977
std::string CPCItemInventoryMgr::GetStoreName()
{
	return m_storeItem.GetStoreName();
}

// OFFSET: 0x004F6288
// FUNCTION: fn_05604
int CPCItemInventoryMgr::IsStoreOpen()
{
	return m_storeItem.IsOpen();
}

// OFFSET: 0x004F587A
// FUNCTION: fn_05580
std::vector<char> GetMarkingName(const char* name, bool mask)
{
	std::vector<char> result(name, name + 0x18);
	if (!mask)
		return result;
	unsigned int pos = 0;
	for (int i = 0; i < 0x18; ) {
		if (name[i] == 0)
			break;
		pos = (pos << 16) + i;
		if (IsDBCSLeadByte(name[i]))
			i += 2;
		else
			i++;
	}
	int last = pos & 0xffff;
	if (last >= 2) {
		if (IsDBCSLeadByte(name[last])) {
			result[last] = '*';
			result[last + 1] = '*';
			return result;
		}
		result[last] = '*';
	}
	int prev = pos >> 16;
	if (prev >= 2) {
		if (IsDBCSLeadByte(name[prev])) {
			result[prev] = '*';
			result[prev + 1] = '*';
			return result;
		}
		result[prev] = '*';
	}
	return result;
}

// OFFSET: 0x004F5961
// FUNCTION: fn_05581
int CPCItemInventoryMgr::GetPlusPowerOfItem(unsigned long var)
{
	return m_equipedItem.GetPlusPowerOfItem(var);
}

// part 4 (inv40)
extern CItemLog g_itemLog;  // ItemLog.cpp

#pragma pack(push, 1)
struct P4_PACKET_ACK_ADD_ITEM_BODY  // 0xa37, 69 bytes (0x4f810f)
{
	unsigned short header;
	short index;
	short count;
	ITEMID id;
	bool isIdentified;
	bool isDamaged;
	unsigned char refiningLevel;
	int slot[4];
	unsigned long location;
	unsigned char type;
	unsigned char result;
	long hireExpireDate;
	unsigned short bindOnEquip;
	ITEM_RANDOM_OPTION randomOption[MAX_ITEM_RANDOM_OPTION];
	bool isFavorite;
	short viewSprite;
};

struct P4_PACKET_ACK_ADD_ITEM_STORE
{
	unsigned short header;
	short index;
	int count;
	ITEMID id;
	unsigned char type;
	bool isIdentified;
	bool isDamaged;
	unsigned char refiningLevel;
	unsigned char slot[sizeof(EQUIPSLOTINFO)];  // 32 bytes in ASB7
};

struct P4_PACKET_ACK_ADD_ITEM_STORE_V5 : public P4_PACKET_ACK_ADD_ITEM_STORE  // 0xa0a and 0xa0b, 57 bytes, name ours
{
	ITEM_RANDOM_OPTIONS randomOption;
};

struct P4_PACKET_CART_ADD_FAIL
{
	unsigned short header;
	unsigned char result;
};

struct P4_PACKET_SOLDED_RESULT_MCSTORE
{
	unsigned short header;
	short index;
	short count;
};

struct P4_PACKET_LIST_HEADER
{
	unsigned short header;
	unsigned short length;
};
#pragma pack(pop)


// OFFSET: 0x00503E30
// FUNCTION: fn_05716
IVItItem* CPCItemInventoryMgr::UpdateBodyItemCount(ITEMID id, int count, unsigned short log,
	bool isidentified)
{
	CITP* itp = g_itpMgr.GetITP(id);
	if (itp == 0)
		return 0;
	int isCheatPossible = 0;
	if (itp->IsApparel() != 0)
	{
		if (count < 0)
		{
			IVItItem* item = m_bodyItem.SearchItemByID(id, 0);
			if (item != 0)
			{
				if (m_bodyItem.Delete(item->GetIndex()) == 0)
					isCheatPossible = 1;
				m_owner->NotifyDeleteItemFromBody(item->GetIndex(), item->GetCount(), 0);
				{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(log, m_owner, 0, item, 0, item->GetCount(), 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
				}
				if (isCheatPossible != 0)
				{
					char CheatLog[256];
					sprintf_s(CheatLog, sizeof(CheatLog), "**ItemDupe ID** AID: %d , Name :%s ItemName : %s ITID : %d Count :%d ",
						m_owner->GetAccountID(), m_owner->GetCharacterName(), itp->m_name, id, count);
					g_errorLogs.PacketErrorLog(CheatLog, m_owner->m_ip);
					{
						CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
						CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
						if (itemLogDB != NULL)
						{
							if (itemLogDB->SetItemLog(ITEMLOG_DELETE_ERROR, m_owner, 0, item, 0, count, 0, 0, "", 0))
								CAdvancedDBLogMgr::GetObj()->Request(logWork);
						}
					}
					return 0;
				}
				else
				{
					return item;
				}
			}
		}
		else
		{
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(id, 1);
			if (item.get() == NULL)
				return 0;
			if (isidentified == 1)
				item->m_isIdentified = 1;
			IVItItem* added = Add(item, 0, 0, 1, 0);
			if (added != 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(log, m_owner, 0, added, 0, 1, 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
				RefreshItemWeight();
				return added;
			}
			else
			{
				return 0;
			}
		}
	}
	else
	{
		if (count < 0)
		{
			IVItItem* item = m_bodyItem.SearchItemByID(id, 0);
			if (item == 0 || item->GetCount() < -count)
				return 0;
			if (m_bodyItem.Delete(item->GetIndex(), -count) == 0)
				isCheatPossible = 1;
			m_owner->NotifyDeleteItemFromBody(item->GetIndex(), -count, 0);
			{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(log, m_owner, 0, item, 0, count, 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			}
			if (isCheatPossible != 0)
			{
				char CheatLog[256];
				sprintf_s(CheatLog, sizeof(CheatLog), "**ItemDupe ID** AID: %d , Name :%s ItemName : %s ITID : %d Count :%d ",
					m_owner->GetAccountID(), m_owner->GetCharacterName(), itp->m_name, id, count);
				g_errorLogs.PacketErrorLog(CheatLog, m_owner->m_ip);
				{
					CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
					CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
					if (itemLogDB != NULL)
					{
						if (itemLogDB->SetItemLog(ITEMLOG_DELETE_ERROR, m_owner, 0, item, 0, count, 0, 0, "", 0))
							CAdvancedDBLogMgr::GetObj()->Request(logWork);
					}
				}
				return 0;
			}
			else
			{
				return item;
			}
		}
		else
		{
			CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(id, count);
			if (item.get() == NULL)
				return 0;
			if (isidentified == 1)
				item->m_isIdentified = 1;
			IVItItem* added = Add(item, 0, 0, 1, 0);
			if (added != 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(log, m_owner, 0, added, 0, count, 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
				RefreshItemWeight();
				return added;
			}
			else
			{
				return 0;
			}
		}
	}
	return 0;
}

// OFFSET: 0x004F4349
// FUNCTION: fn_05545
int CPCItemInventoryMgr::DeleteItem(unsigned long type, short index, short count)
{
	switch (type)
	{
	case 0:
		return m_bodyItem.Delete(index, count);
	case 1:
		return ((CPCItemInventory&)m_cartItem).Delete(index, count);
	case 2:
		return m_storeItem.Delete(index, count);
	case 3:
		return m_exchangeItem.Delete(index, count);
	case 4:
		return m_equipedItem.Delete(index, count);
	case 5:
		return m_mcStoreItem.Delete(index, count);
	}
	return 0;
}

// OFFSET: 0x004F4341
// FUNCTION: fn_05544
void CPCItemInventoryMgr::DeleteAllBodyItem()
{
	m_bodyItem.DeleteAll();
}

// OFFSET: 0x004F52A0
// FUNCTION: fn_05553
int CPCItemInventoryMgr::GetAttackDistance()
{
	CITP* itp = GetITPEquipedWeapon();
	if (itp == 0)
		return 1;
	return itp->GetAttRange();
}

// OFFSET: 0x004F55FC
// FUNCTION: fn_05567
IVItItem* CPCItemInventoryMgr::GetEquipedArrow()
{
	return m_equipedItem.GetEquipedArrow();
}

// OFFSET: 0x004F810F
// FUNCTION: fn_05611
void CPCItemInventoryMgr::NotifyAckAddItemToBody(unsigned long type, IVItItem* item)
{
	P4_PACKET_ACK_ADD_ITEM_BODY outpacket;
	SecureZeroMemory(&outpacket, sizeof(outpacket));
	outpacket.header = 0xa37;
	outpacket.result = (unsigned char)type;
	if (item != 0)
	{
		outpacket.count = item->m_count;
		outpacket.index = item->m_index;
		CITP* itp = g_itpMgr.GetITP(item->GetID());
		if (itp == 0)
			return;
		if (itp->GetType() == TYPE_QUEST)
			return;
		outpacket.location = itp->GetLocation(m_owner->m_characterInfo.job);
		outpacket.type = (unsigned char)itp->GetType();
		outpacket.id = item->m_ID;
		outpacket.isIdentified = item->m_isIdentified;
		outpacket.hireExpireDate = item->m_hire_expire_date;
		if (itp->m_isBindOnEquip != 0)
			outpacket.bindOnEquip = (item->m_isBind != 0) ? 2 : 1;
		else
			outpacket.bindOnEquip = 0;
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			outpacket.isDamaged = ((IVItEquipItem*)item)->m_isDamaged;
			outpacket.refiningLevel = ((IVItEquipItem*)item)->GetRefiningLevel();
			memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
			*(ITEM_RANDOM_OPTIONS*)outpacket.randomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
		}
		else
		{
			outpacket.isDamaged = 0;
			outpacket.refiningLevel = 0;
			memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
		}
		outpacket.isFavorite = item->m_isFavorite;
		outpacket.viewSprite = itp->GetClass();
	}
	m_owner->ForceSend(sizeof(outpacket), (char*)&outpacket);
}

// ASB7 0x4f9632 (all six callers take the values from one item): what of an equip item
// changed goes out alone, the earlier builds send the whole list again
// OFFSET: 0x004F9632
// FUNCTION: fn_05627
void CPCItemInventoryMgr::NotifyEquipItemInfo(int index, bool isDamaged, short refiningLevel, const EQUIPSLOTINFO& slot, const ITEM_RANDOM_OPTIONS& randomOption)
{
#pragma pack(push, 1)
	struct  // 0xb13, 48 bytes, names ours
	{
		short PacketType;
		short index;
		bool isDamaged;
		short refiningLevel;
		EQUIPSLOTINFO slot;
		ITEM_RANDOM_OPTIONS randomOption;
	} packet;
#pragma pack(pop)
	static_assert(sizeof(packet) == 48, "0xb13");
	packet.PacketType = 0xb13;
	packet.index = index;
	packet.isDamaged = isDamaged;
	packet.refiningLevel = refiningLevel;
	packet.slot = slot;
	packet.randomOption = randomOption;
	m_owner->Send(sizeof(packet), (char*)&packet);
}

// OFFSET: 0x004F8368
// FUNCTION: fn_05613
void CPCItemInventoryMgr::NotifyAckAddItemToStore(IVItItem* item)  // ASB7: 0x4f8368
{
	P4_PACKET_ACK_ADD_ITEM_STORE_V5 outpacket;
	SecureZeroMemory(&outpacket, sizeof(outpacket));
	outpacket.header = 0xa0a;
	if (item != 0)
	{
		outpacket.count = item->m_count;
		outpacket.index = item->m_index;
		outpacket.id = item->m_ID;
		outpacket.isIdentified = item->m_isIdentified;
		CITP* itp = g_itpMgr.GetITP(outpacket.id);
		if (itp != 0)
			outpacket.type = (unsigned char)itp->GetType();
		else
			outpacket.type = 0;
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			outpacket.isDamaged = ((IVItEquipItem*)item)->m_isDamaged;
			outpacket.refiningLevel = ((IVItEquipItem*)item)->GetRefiningLevel();
			memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
			outpacket.randomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
		}
		else
		{
			outpacket.isDamaged = 0;
			outpacket.refiningLevel = 0;
		memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
		}
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
	}
}

// OFFSET: 0x004F825E
// FUNCTION: fn_05612
void CPCItemInventoryMgr::NotifyAckAddItemToCart(unsigned char cause, IVItItem* item)  // ASB7: 0x4f825e
{
	if (item != 0)
	{
		P4_PACKET_ACK_ADD_ITEM_STORE_V5 outpacket;
		SecureZeroMemory(&outpacket, sizeof(outpacket));
		outpacket.header = 0xa0b;
		outpacket.count = item->m_count;
		outpacket.index = item->m_index;
		outpacket.id = item->m_ID;
		outpacket.isIdentified = item->m_isIdentified;
		CITP* itp = g_itpMgr.GetITP(outpacket.id);
		if (itp != 0)
			outpacket.type = (unsigned char)itp->GetType();
		else
			outpacket.type = 0;
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			outpacket.isDamaged = ((IVItEquipItem*)item)->m_isDamaged;
			outpacket.refiningLevel = ((IVItEquipItem*)item)->GetRefiningLevel();
			memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
			outpacket.randomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
		}
		else
		{
			outpacket.isDamaged = 0;
			outpacket.refiningLevel = 0;
		memcpy_s(outpacket.slot, sizeof(outpacket.slot), &item->m_slotInfo, sizeof(outpacket.slot));
		}
		m_owner->Send(sizeof(outpacket), (char*)&outpacket);
	}
	else
	{
		P4_PACKET_CART_ADD_FAIL outpacket;
		outpacket.header = 0x12c;
		outpacket.result = cause;
		m_owner->Send(3, (char*)&outpacket);
	}
}

void CPCItemInventoryMgr::NotifySoldedResultOnMCStore(short index, short count)
{
	P4_PACKET_SOLDED_RESULT_MCSTORE outpacket;
	outpacket.header = HEADER_ZC_DELETEITEM_FROM_MCSTORE;
	outpacket.index = index;
	outpacket.count = count;
	m_owner->Send(6, (char*)&outpacket);
}

// OFFSET: 0x00501624
// FUNCTION: fn_05676
void CPCItemInventoryMgr::RefreshItemWeight()
{
	int percent = GetBodyItemWeightByPercent();
	if (percent >= 90)
	{
		m_owner->SetEffective(EFST_WEIGHTOVER90, 9999, 1, 0, 0, 0);
		m_owner->ResetEffective(EFST_WEIGHTOVER50, 0);
	}
	else if (CGVar::GetObj()->GetRecoverPenaltyOverweight() <= percent)
	{
		m_owner->SetEffective(EFST_WEIGHTOVER50, 9999, 1, 0, 0, 0);
		m_owner->ResetEffective(EFST_WEIGHTOVER90, 0);
	}
	else
	{
		if (m_owner->GetEffective(EFST_WEIGHTOVER50, 0) != 0)
			m_owner->ResetEffective(EFST_WEIGHTOVER50, 0);
		if (m_owner->GetEffective(EFST_WEIGHTOVER90, 0) != 0)
			m_owner->ResetEffective(EFST_WEIGHTOVER90, 0);
	}
	m_owner->NotifyParameter(VAR_WEIGHT, 0);
}


// OFFSET: 0x004FA7D0
// FUNCTION: fn_05640
int CPCItemInventoryMgr::OnNotifyItemIdentifyList()
{
	char buf[1024];
	P4_PACKET_LIST_HEADER outpacket;
	std::vector<CARItemPtr>::iterator begin = m_bodyItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	outpacket.header = 0x177;
	int len = 0;
	for (; begin != end; ++begin)
	{
		IVItItem* item = *begin;
		if (g_itpMgr.GetITP(item->m_ID) != 0 && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM
			&& !item->m_isIdentified)
		{
			int index = (unsigned short)item->m_index;
			memcpy_s(buf + len, sizeof(buf) - len, &index, 2);
			len += 2;
		}
	}
	if (len > 0)
	{
		outpacket.length = len + 4;
		m_owner->Send(4, (char*)&outpacket);
		m_owner->Send(len, buf);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004FA8C6
// FUNCTION: fn_05641
int CPCItemInventoryMgr::OnNotifyMakingArrowList()
{
	unsigned char buf[1024];
	std::map<ITEMID, std::vector<extraITMInfo> > info = g_zoneScript.GetMakingArrowItemInfo();
	int len = 0;
	for (std::map<ITEMID, std::vector<extraITMInfo> >::const_iterator it = info.begin(); it != info.end(); ++it)
	{
		ITEMID id = it->first;
		if (SearchItemByID(0, id) != 0)
		{
			memcpy_s(buf + len, sizeof(buf) - len, &id, sizeof(id));
			len += sizeof(id);
		}
	}
	if (len > 0)
	{
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_DISABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
		P4_PACKET_LIST_HEADER outpacket;
		outpacket.header = 0x1ad;
		outpacket.length = len + 4;
		m_owner->Send(4, (char*)&outpacket);
		m_owner->Send(len, (char*)buf);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004FA9CC
// FUNCTION: fn_05642
int CPCItemInventoryMgr::OnNotifyMakingElementalList()
{
	unsigned char buf[1024];
	std::map<int, std::vector<extraITMInfo> > info = g_zoneScript.GetMakingElementalInfo();
	int count = 0;
	std::map<int, std::vector<extraITMInfo> >::const_iterator it = info.begin();
	while (it != info.end())
	{
		ITEMID ID = it->first;
		std::vector<extraITMInfo> list = it->second;
		for (std::vector<extraITMInfo>::const_iterator e = list.begin(); ; ++e)
		{
			if (e == list.end())
			{
				memcpy_s(buf + count, sizeof(buf) - count, &ID, sizeof(ID));
				count += sizeof(ID);
				break;
			}
			IVItItem* item = SearchItemByID(0, e->id);
			if (item == NULL || item->GetCount() < e->num)
				break;
		}
		++it;
	}
	if (count > 0)
	{
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_DISABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
		P4_PACKET_LIST_HEADER outpacket;
		outpacket.header = 0x1ad;
		outpacket.length = count + 4;
		m_owner->Send(4, (char*)&outpacket);
		m_owner->Send(count, (char*)buf);
		return 1;
	}
	return 0;
}

namespace {

// OFFSET: 0x00502DA7
// FUNCTION: fn_05691
bool SearchBodyItems(CPCBodyItemIV& in_BdoyItem, const CCookingSystem::_StuffList& in_ItemsList)
{
	CCookingSystem::_StuffList::const_iterator it = in_ItemsList.begin();
	for (; it != in_ItemsList.end(); ++it)
	{
		IVItItem* item = in_BdoyItem.SearchItemByID(it->ITID, 0);
		if (item == 0 || it->num > item->m_count)
			return false;
	}
	return true;
}

}


// OFFSET: 0x004FA614
// FUNCTION: fn_05639
int CPCItemInventoryMgr::OnNotifyCookingList()
{
	const std::vector<int> BookItemList = SearchItemByID(0, InstanceCCookingSystem()->GetCookingBookList());
	if (BookItemList.begin() == BookItemList.end())
		return 0;
	std::map<const int, CCookingSystem::_StuffList> CookingList;
	InstanceCCookingSystem()->GetCookingList(BookItemList, CookingList);
	if (CookingList.size() == 0)
		return 0;
	const unsigned int size = sizeof(P4_PACKET_LIST_HEADER) + sizeof(short) + CookingList.size() * sizeof(int);
	unsigned char* buffer = (unsigned char*)_malloca(size);
	if (buffer == NULL)
		return 0;
	NMemoryHelper helper(buffer, (int)size);
	P4_PACKET_LIST_HEADER* header = (P4_PACKET_LIST_HEADER*)helper.Get(sizeof(P4_PACKET_LIST_HEADER));
	header->header = 0x25a;
	*(short*)helper.Get(sizeof(short)) = 1;
	for (std::map<const int, CCookingSystem::_StuffList>::const_iterator it = CookingList.begin(); it != CookingList.end(); ++it)
	{
		if (SearchBodyItems(m_bodyItem, it->second))
			*(int*)helper.Get(sizeof(int)) = it->first;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_DISABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
	header->length = (unsigned short)helper.GetUsedBytes();
	m_owner->Send(header->length, (const char*)header);
	_freea(buffer);
	return 1;
}

#pragma pack(push, 1)
struct P4_REPAIRABLE_ITEM
{
	unsigned short index;
	ITEMID id;
	unsigned char refiningLevel;
	unsigned char slot[sizeof(EQUIPSLOTINFO)];
};
#pragma pack(pop)


// OFFSET: 0x004FAB2C
// FUNCTION: fn_05643
int CPCItemInventoryMgr::OnNotifyRepairItemList(CPC* Operator)
{
	char buf[2048];
	P4_PACKET_LIST_HEADER outpacket;
	std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator();
	int count = 0;
	outpacket.header = 0x1fc;
	int ItemCount = 0;
	for (; it != m_bodyItem.GetDataEndIterator(); ++it)
	{
		IVItEquipItem* item = (IVItEquipItem*)(*it).get();
		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			if (item->m_isIdentified != 0 && item->m_isDamaged != 0 && g_petDefaultValue.IsPetEgg(item->GetID()) == 0)
			{
				P4_REPAIRABLE_ITEM info;
				info.index = item->m_index;
				info.id = item->GetID();
				info.refiningLevel = item->GetRefiningLevel();
				memcpy_s(info.slot, sizeof(info.slot), &item->m_slotInfo, sizeof(info.slot));
				memcpy_s(buf + count, sizeof(buf) - count, &info, sizeof(info));
				count += sizeof(info);
				ItemCount++;
			}
			if (ItemCount >= 70)
				break;
		}
	}
	if (count > 0)
	{
		outpacket.length = count + 4;
		Operator->Send(4, (char*)&outpacket);
		Operator->Send(count, buf);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004F5C43
// FUNCTION: fn_05589
void CPCItemInventoryMgr::IdentifyItem(short index)
{
#pragma pack(push, 1)
	struct
	{
		unsigned short header;
		short index;
		unsigned char result;
	} outpacket;
#pragma pack(pop)
	outpacket.header = 0x179;
	outpacket.index = index;
	outpacket.result = m_bodyItem.IdentifyItem(index) == 0;
	m_owner->Send(5, (char*)&outpacket);
}

// OFFSET: 0x004F5607
// FUNCTION: fn_05568
IVItEquipItem* CPCItemInventoryMgr::GetEquipedItem(unsigned long loc)
{
	return m_equipedItem.GetEquipedItem(loc);
}

// OFFSET: 0x00501BEB
// FUNCTION: fn_05684
void CPCItemInventoryMgr::ReqItemCompositionList(short cardIndex)
{
	char buf[1024];
	P4_PACKET_LIST_HEADER outpacket;
	std::vector<CARItemPtr>::iterator begin = m_bodyItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	outpacket.header = 0x17b;
	IVItItem* cardItem = SearchItem(0, cardIndex);
	if (cardItem == 0)
		return;
	CITP* cardItp = g_itpMgr.GetITP(cardItem->m_ID);
	if (cardItp == 0)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2ec5, 4, timeGetTime());
		return;
	}
	if (cardItp->GetType() != TYPE_CARD)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2ec8, 4, timeGetTime());
		return;
	}
	int count = 0;
	for (; begin != end; ++begin)
	{
		IVItItem* itemInfo = *begin;
		CITP* itp = g_itpMgr.GetITP(itemInfo->m_ID);
		if (itp != 0 && itemInfo->GetType() == INVENTORYITEMTYPE_EQUIPITEM && itemInfo->m_isIdentified != 0
			&& ((IVItEquipItem*)itemInfo)->IsSlotAvailable() != 0 && ((CITPCard*)cardItp)->IsCompositionable(itp) != 0)
		{
			int index = (unsigned short)itemInfo->m_index;
			memcpy_s(buf + count, sizeof(buf) - count, &index, 2);
			count += 2;
		}
	}
	if (count <= 0)
		return;
	outpacket.length = count + 4;
	m_owner->Send(4, (char*)&outpacket);
	m_owner->Send(count, buf);
	m_owner->OnDisableItemMove();
}

// OFFSET: 0x00501A4A
// FUNCTION: fn_05683
void CPCItemInventoryMgr::ReqItemComposition(short cardIndex, short equipIndex)
{
	CARItemPtr cardItem = m_bodyItem.Remove(cardIndex, 1);
	int flag = 0;
	if (cardItem.get() == NULL)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2ef6, 4, timeGetTime());
		return;
	}
	CITP* cardItp = g_itpMgr.GetITP(cardItem->m_ID);
	if (cardItp == NULL)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2efc, 4, timeGetTime());
		return;
	}
	if (cardItp->GetType() != TYPE_CARD)
	{
		m_bodyItem.Add(cardItem, 0, 0);
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2f00, 4, timeGetTime());
		return;
	}
	IVItItem* equipItem = SearchItem(0, equipIndex);
	if (equipItem == NULL)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2f08, 4, timeGetTime());
		return;
	}
	CITP* itp = g_itpMgr.GetITP(equipItem->m_ID);
	if (itp != NULL)
	{
		if (equipItem->IsIdentified() && ((IVItEquipItem*)equipItem)->IsSlotAvailable() != 0
			&& ((CITPCard*)cardItp)->IsCompositionable(itp) != 0)
		{
			((IVItEquipItem*)equipItem)->AddCardToSlot(cardItem->m_ID);
			flag = 1;
		}
		else
			m_bodyItem.Add(cardItem, 0, 0);
	}
#pragma pack(push, 1)
	struct
	{
		unsigned short header;
		short equipIndex;
		short cardIndex;
		unsigned char result;
	} outpacket;
#pragma pack(pop)
	outpacket.header = 0x17d;
	outpacket.cardIndex = cardItem->m_index;
	outpacket.equipIndex = equipIndex;
	if (flag == 0)
		outpacket.result = 1;
	else
		outpacket.result = 0;
	m_owner->Send(sizeof(outpacket), (char*)&outpacket);
}

// OFFSET: 0x004F9B69
// FUNCTION: fn_05632
IVItItem* CPCItemInventoryMgr::OnGetItemSocket(int itemid, int* card)
{
	CITP* itp = g_itpMgr.GetITP(itemid);
	if (itp == 0)
		return 0;
	if (itp->IsApparel() != 0)
	{
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(itemid, 1);
		IVItEquipItem* equipItem = dynamic_cast<IVItEquipItem*>(item.get());
		if (equipItem == 0)
			return 0;
		equipItem->m_isIdentified = true;
		if (equipItem->IsSlotAvailable() != 0)
		{
			for (int i = 0; i < 4; i++)
			{
				CITP* cardItp = g_itpMgr.GetITP(card[i]);
				if (cardItp != 0 && ((CITPCard*)cardItp)->IsCompositionable(itp) != 0)
					equipItem->AddCardToSlot(cardItp->m_ITID);
			}
			IVItItem* added = Add(item, 0, 0, 1, 0);
			if (added != 0)
			{
				CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
				CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
				if (itemLogDB != NULL)
				{
					if (itemLogDB->SetItemLog(ITEMLOG_QUEST_ITEMPLUS, m_owner, 0, added, 0, 1, 0, 0, "", 0))
						CAdvancedDBLogMgr::GetObj()->Request(logWork);
				}
				RefreshItemWeight();
				return added;
			}
		}
	}
	return 0;
}

// OFFSET: 0x004F9D32
// FUNCTION: fn_05633
IVItItem* CPCItemInventoryMgr::OnGetNonSlotItemSocket(ITEMID itemid, int* card, unsigned char ref_lv)
{
	CITP* itp = g_itpMgr.GetITP(itemid);
	if (itp == 0)
		return 0;
	if (itp->IsApparel() != 0)
	{
		CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(itemid, 1);
		IVItEquipItem* equipItem = dynamic_cast<IVItEquipItem*>(item.get());
		if (equipItem == 0)
			return 0;
		equipItem->m_isIdentified = true;
		if (equipItem->m_slotInfo.info[0] == 0xff || equipItem->m_slotInfo.info[0] == 0xfe)
			return 0;
		for (int i = 0; i < 4; i++)
		{
			CITP* cardItp = g_itpMgr.GetITP(card[i]);
			if (cardItp != 0 && ((CITPCard*)cardItp)->IsCompositionable(itp) != 0 && equipItem->m_slotInfo.info[i] == 0)
				equipItem->m_slotInfo.info[i] = cardItp->m_ITID;
		}
		IVItItem* added = Add(item, 0, 0, 0, 0);
		if (added == 0)
			return 0;
		if (added->GetType() == INVENTORYITEMTYPE_EQUIPITEM && ref_lv != 0)
			((IVItEquipItem*)added)->m_refiningLevel = ref_lv;
		NotifyAckAddItemToBody(PICKUP_SUCCEED, added);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_QUEST_ITEMPLUS, m_owner, 0, added, 0, 1, 0, 0, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		RefreshItemWeight();
		return added;
	}
	return 0;
}

// OFFSET: 0x00501D9F
// FUNCTION: fn_05685
void CPCItemInventoryMgr::ReqMakeArrow(const int id)
{
	if (id == -1)
		return;
	if (m_owner->GetCategoryFirstJob() == 0)
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2fe0, 4, timeGetTime());
		return;
	}
	switch (m_owner->GetCategoryFirstJob())
	{
	case JT_ARCHER:
	{
		if (m_owner->m_pcSkill.GetSkill(SKID_AC_MAKINGARROW, 0) == 0)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x2ff2, 4, timeGetTime());
			return;
		}
		std::map<ITEMID, std::vector<extraITMInfo> > info = g_zoneScript.GetMakingArrowItemInfo();
		std::map<ITEMID, std::vector<extraITMInfo> >::iterator it = info.find(id);
		if (it != info.end() && m_owner->ConsumeItem(it->first, 1, 0, 0) != 0)
		{
			std::vector<extraITMInfo>::iterator i = it->second.begin();
			for (; i != it->second.end(); ++i)
			{
				extraITMInfo item = *i;
				m_owner->OnAddItem(item.id, 0, item.num, 0, false, (2));
			}
		}
		break;
	}
	case JT_MAGICIAN:
	{
		std::map<ITEMID, std::vector<extraITMInfo> > info = g_zoneScript.GetMakingElementalInfo();
		std::map<ITEMID, std::vector<extraITMInfo> >::iterator it = info.find(id);
		if (it != info.end())
		{
			std::vector<extraITMInfo> list = it->second;
			bool isConsumed = true;
			std::vector<extraITMInfo>::iterator i = list.begin();
			while (i != list.end())
			{
				if (m_owner->ConsumeItem(i->id, i->num, 0, 0) == 0)
				{
					isConsumed = false;
					break;
				}
				++i;
			}
			if (isConsumed)
				m_owner->OnAddItem(it->first, 0, 1, 0, false, (2));
		}
		break;
	}
	default:
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3037, 4, timeGetTime());
		break;
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_ENABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
}

// OFFSET: 0x00501FE5
// FUNCTION: fn_05686
void CPCItemInventoryMgr::ReqMakeItem(short in_type, ITEMID in_ITID)
{
	if (in_ITID == (ITEMID)-1)
	{
		CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_ENABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
		return;
	}
	if (in_type == 1)
	{
		int CookLevel = InstanceCCookingSystem()->GetCookLevel(in_ITID);
		if (CookLevel <= 0 || CookLevel > 10)
			return;
		const CCookingSystem::_StuffList& list = InstanceCCookingSystem()->GetStuffList(in_ITID);
		if (list.size() != 0 && SearchBodyItems(m_bodyItem, list))
		{
			CCookingSystem::_StuffList::const_iterator it = list.begin();
			for (; it != list.end(); ++it)
				m_owner->ConsumeItem(it->ITID, it->num, 0, 0);
			if (m_owner->IsSucessCooking((short)CookLevel, (short)list.size()) != 0)
			{
				m_owner->OnAddItem(in_ITID, 0, 1, 0, false, 2);
				m_owner->OnShowEffect(0x260);
			}
			else
			{
				const CCookingSystem::_CreatingList& creating = InstanceCCookingSystem()->GetCreateItemList(in_ITID);
				CCookingSystem::_CreatingList::const_iterator c = creating.begin();
				for (; c != creating.end(); ++c)
				{
					if (GetServerRandom(0, 20000) % 1000 < c->Rate)
						m_owner->OnAddItem(c->ITID, 0, c->num, 0, false, 2);
				}
				m_owner->OnShowEffect(0x261);
			}
		}
	}
	CCharacterMgr::GetObj()->SendMsg((CCharacter*)0, m_owner, CM_ENABLEITEMMOVE, 0, 0, 0, MSGpar::CVar());
}

extern CRefiningLog g_refiningLog;  // CProcessMgr.cpp's


// OFFSET: 0x00504628
// FUNCTION: fn_05717
void CPCItemInventoryMgr::UpgradeRefiningLevel(unsigned long loc, int Up)
{
#pragma pack(push, 1)
	struct
	{
		unsigned short header;
		unsigned short result;
		short index;
		short level;
	} outpacket;
#pragma pack(pop)
	IVItEquipItem* equip = m_equipedItem.GetEquipedItem(loc);
	if (equip == 0)
		return;
	int Upgrade = equip->GetRefiningLevel() + Up;
	if (Upgrade > 20)
		Upgrade = 20;
	m_equipedItem.TakeOffEquipItem(loc);
	outpacket.index = equip->m_index;
	equip->m_refiningLevel = (unsigned char)Upgrade;
	outpacket.header = 0x188;
	outpacket.result = 0;
	outpacket.level = (short)Upgrade;
	m_owner->Send(8, (char*)&outpacket);
	OnWearItem(outpacket.index, (WEARLOCATION)loc);
	m_owner->MulticastEffect(3);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
	CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
	if (refiningLogDB != NULL)
	{
		refiningLogDB->SetRefiningLog(m_owner, 1, equip->GetID(), outpacket.level, equip->GetUniqueIdentityNumV2() , 0);
		CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	if (CPC::GetCategorySecondJob(m_owner->m_characterInfo.job) == JT_BLACKSMITH && equip->GetRefiningLevel() >= 10)
	{
		CITP* itp = g_itpMgr.GetITP(equip->m_ID);
		if (itp != 0 && itp->IsWeapon())
		{
			int level = itp->GetItemLevel();
			if (level != 4 && equip->GetMakerGID() == m_owner->GetCharacterID())
				(*CMakerRankMgr::GetObj()).UpdateMakerRank(m_owner, BLACKSMITH_VERSION, level, m_owner->m_makerRankPoint);
		}
	}
	CITP* refinedITP = g_itpMgr.GetITP(equip->m_ID);
	if (refinedITP != NULL)
	{
		if (refinedITP->IsWeapon())
			UpdateAchievement(m_owner, ACHEVENT_REFINING_WEAPON, 1, refinedITP->GetItemLevel(), Upgrade);  // 0x50481b
		else if (4 == refinedITP->GetType())
			UpdateAchievement(m_owner, ACHEVENT_REFINING_ARMOR, 1, Upgrade);  // 0x504843
	}
}

// OFFSET: 0x004F43B0
// FUNCTION: fn_05547
void CPCItemInventoryMgr::DestoryItemOnRefining(unsigned long loc)
{
	IVItItem* const takeOffItem = GetEquipedItem(loc);
	if (takeOffItem == NULL || takeOffItem->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3197,
			"[%s] ( nullptr == cpTakeOffEquipIVItItem ) || ( INVENTORYITEMTYPE_EQUIPITEM != cpTakeOffEquipIVItItem->GetType() )",
			"CPCItemInventoryMgr::DestoryItemOnRefining");
		return;
	}
	m_equipedItem.TakeOffEquipItem(loc);
	m_owner->CheckWeaponState();
	IVItItem* const inventoryItem = m_bodyItem.SearchItemByIndex(takeOffItem->m_index);
	if (inventoryItem == NULL || inventoryItem->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x31a5,
			"[%s] ( nullptr == cpInventoryIVItItem ) || ( INVENTORYITEMTYPE_EQUIPITEM != cpInventoryIVItItem->GetType() )",
			"CPCItemInventoryMgr::DestoryItemOnRefining");
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x31a6, 4, timeGetTime());
		return;
	}
	const int oldLevel = inventoryItem->GetRefiningLevel();
	const int index = inventoryItem->m_index;
	const int ITID = inventoryItem->m_ID;
	static_cast<IVItEquipItem*>(inventoryItem)->m_refiningLevel = 0;
	const unsigned char level = inventoryItem->GetRefiningLevel();
	const __int64 uniqueID = inventoryItem->m_unique_identity_number;
	const int isDeleted = DeleteItem(0, inventoryItem->m_index, 1);
	m_owner->NotifyDeleteItemFromBody((unsigned short)index, 1, 2);
	m_owner->MulticastEffect(2);
	CAdvancedDBLogMgr::GetObj()->SetRefiningLog(m_owner, 0, ITID, isDeleted == 0 ? 1000 : level, uniqueID, oldLevel);
#pragma pack(push, 1)
	struct
	{
		unsigned short header;
		unsigned short result;
		short index;
		short level;
	} packet;
#pragma pack(pop)
	packet.header = 0x188;
	packet.result = 1;
	packet.index = (short)index;
	packet.level = level;
	m_owner->Send(sizeof(packet), (char*)&packet);
	UpdateAchievement(m_owner, ACHEVENT_FAIL_REFINING, 1);  // 0x4f44f8
}

// OFFSET: 0x004F46B2
// FUNCTION: fn_05549
void CPCItemInventoryMgr::DownGradeRefiningLevel(unsigned long loc, int Down)
{
#pragma pack(push, 1)
	struct RefinePacket
	{
		unsigned short header;
		unsigned short result;
		short index;
		short level;
	};
#pragma pack(pop)
	IVItEquipItem* equip = m_equipedItem.GetEquipedItem(loc);
	if (equip != NULL)
	{
		const int result = equip->GetRefiningLevel() - Down;
		const int level = result < 0 ? 0 : result;  // 0x4f46fd
		m_equipedItem.TakeOffEquipItem(loc);
		RefinePacket outpacket = { 0 };
		outpacket.header = 0x188;
		outpacket.result = 2;
		outpacket.index = equip->m_index;
		outpacket.level = (short)(equip->GetRefiningLevel() - Down);
		m_owner->Send(8, (char*)&outpacket);
		equip->m_refiningLevel = (unsigned char)level;
		OnWearItem(outpacket.index, (WEARLOCATION)loc);
		m_owner->MulticastEffect(2);
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CRefiningLogDB"));
		CRefiningLogDB* refiningLogDB = static_cast<CRefiningLogDB*>(logWork.get());
		if (refiningLogDB != NULL)
		{
			refiningLogDB->SetRefiningLog(m_owner, 1, equip->GetID(), outpacket.level, equip->GetUniqueIdentityNumV2() , 0);
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
}

// OFFSET: 0x004F4332
// FUNCTION: fn_05543
void CPCItemInventoryMgr::DeadPenaltyInEquip(int percent)
{
	m_equipedItem.DeadPenalty(percent);  // LTCG reads the only caller's g_deadEquipItemPenalty here
}

// OFFSET: 0x004F5D6B
// FUNCTION: fn_05591
void CPCItemInventoryMgr::InsertEmpeliumItem(ITEMID ITID)
{
	m_tempItemInventory.push_back(ITID);
}


// OFFSET: 0x004F5597
// FUNCTION: fn_05564
int CPCItemInventoryMgr::GetEmpeliumItem()
{
	std::list<ITEMID>::iterator it = m_tempItemInventory.begin();
	if (it != m_tempItemInventory.end())
	{
		it = m_tempItemInventory.erase(it);
		return 1;
	}
	return 0;
}

// OFFSET: 0x004F3A70
// FUNCTION: fn_05537
IVItEquipItem* CPCItemInventoryMgr::ConvertPetEgg(IVItItem* p)
{
	if (p->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return 0;
	if (g_itpMgr.GetITP(p->m_ID) == 0)
		return 0;
	if (g_petDefaultValue.IsPetEgg(p->m_ID) == 0)
		return 0;
	return (IVItEquipItem*)p;
}

// OFFSET: 0x004F3A55
// FUNCTION: fn_05536
IVItEquipItem* CPCItemInventoryMgr::ConvertPet(IVItItem* p)
{
	IVItEquipItem* pet = ConvertPetEgg(p);
	if (pet == 0 || pet->m_isDamaged == 0)
		return 0;
	return pet;
}

// OFFSET: 0x00503690
// FUNCTION: fn_05701
int CPCItemInventoryMgr::SendPetEggList()
{
	char buf[1024];
	if (m_owner->IsPetActive() != 0)
		return 0;
	int len = 0;
	int index;
	std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	for (; it != end; ++it)
	{
		IVItItem* item = *it;
		if (ConvertPetEgg(item) != 0)
		{
			index = (unsigned short)item->m_index;
			memcpy_s(buf + len, sizeof(buf) - len, &index, 2);
			len += 2;
		}
	}
	if (len > 0)
	{
		P4_PACKET_LIST_HEADER packet;
		packet.header = 0x1a6;
		packet.length = len + 4;
		m_owner->Send(4, (char*)&packet);
		m_owner->Send(len, buf);
		return 1;
	}
	return 0;
}

// OFFSET: 0x00502FCE
// FUNCTION: fn_05696
IVItItem* CPCItemInventoryMgr::SearchPet(int dbkey)
{
	std::vector<CARItemPtr>::iterator it = m_bodyItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	for (; it != end; ++it)
	{
		IVItEquipItem* pet = ConvertPet(*it);
		if (pet != 0 && pet->m_unique_identity_number == dbkey)
			return pet;
	}
	return 0;
}

// OFFSET: 0x004F3AAF
// FUNCTION: fn_05538
void CPCItemInventoryMgr::ConvertPetEggToPet(short index)
{
	IVItItem* item = m_bodyItem.SearchItemByIndex(index);
	if (item == 0)
		return;
	IVItEquipItem* pet = ConvertPetEgg(item);
	if (pet != 0 && pet->m_isDamaged == 0)
	{
		pet->m_isDamaged = 1;
		m_owner->CallPet(pet);
	}
}

// OFFSET: 0x004F3AEB
// FUNCTION: fn_05539
int CPCItemInventoryMgr::ConvertPetToPetEgg(int dbkey, int modified)
{
	IVItEquipItem* pet = (IVItEquipItem*)SearchPet(dbkey);
	if (pet == 0)
		return 0;
	pet->m_isDamaged = 0;
	pet->m_slotInfo.info[3] = (ITEMID)modified;
	NotifyEquipItemInfo(pet->GetIndex(), false, ((IVItEquipItem*)pet)->GetRefiningLevel(), pet->m_slotInfo, *(const ITEM_RANDOM_OPTIONS*)pet->m_randomOption);
	const ITEMID ITID = pet->m_ID;
	g_specialItmMgr.SendMsg(ITID, 4, m_owner->GetAccountID(), 0);
	return 1;
}

class CountDamaged
{
public:
	void operator()(IVItItem* p);
	CountDamaged() : m_count(0) {}
	int m_count;
};


// OFFSET: 0x004F1E12
// FUNCTION: fn_05513
void CountDamaged::operator()(IVItItem* p)
{
	if (IsDamagedEquip(p))
		m_count++;
}

// OFFSET: 0x004F557A
// FUNCTION: fn_05563
int CPCItemInventoryMgr::GetDamagedItemNum()
{
	const CountDamaged counter = std::for_each(m_bodyItem.GetDataBeginIterator(), m_bodyItem.GetDataEndIterator(), CountDamaged());
	return counter.m_count;
}

// OFFSET: 0x005019EC
// FUNCTION: fn_05682
void CPCItemInventoryMgr::RepairDamagedItem()
{
	std::for_each(m_bodyItem.GetDataBeginIterator(), m_bodyItem.GetDataEndIterator(), [this](IVItItem* item) {
		if (IsDamagedEquip(item))
		{
			((IVItEquipItem*)item)->m_isDamaged = 0;
			NotifyEquipItemInfo(item->GetIndex(), false, item->GetRefiningLevel(), item->m_slotInfo,
				*(const ITEM_RANDOM_OPTIONS*)item->m_randomOption);
		}
	});
}

#pragma pack(push, 1)
struct P4_PACKET_NOTIFY_ACT
{
	unsigned short header;
	unsigned long srcId;
	unsigned long targetId;
	unsigned long startTime;
	int attackMT;
	int attackedMT;
	short damage;
	short count;
	unsigned char action;
	short leftDamage;
};
#pragma pack(pop)

static __forceinline unsigned short P4_GetItemCount(CItem* item) { return item->GetCount(); }
static __forceinline __int64 P4_GetItemUID(CItem* item) { return item->UniqueID(); }
static __forceinline long P4_GetItemHireExpireDate(CItem* item) { return item->GetHireExpireDate(); }

// OFFSET: 0x005012AA
// FUNCTION: fn_05675
void CPCItemInventoryMgr::RandomDivision(CItem* item)
{
	CITP* itp = g_itpMgr.GetITP(item->GetITID());
	if (itp == 0)
		return;
	int memberNum = (int)m_owner->m_groupMember.size();
	std::list<unsigned long>::iterator iter = m_owner->m_groupMember.begin();
	const int itemWeight = g_itpMgr.GetItemWeight(item->GetITID());
	int weight = itemWeight * P4_GetItemCount(item);
	CPC* memberPC;
	int i = 0;
	for (; i < memberNum; i++, ++iter)
	{
		if (GetServerRandom(0, 20000) % memberNum == 0)
		{
			memberPC = (CPC*)CCharacterMgr::GetObj()->FindCharacter(*iter, 0);
			if (memberPC != 0 && memberPC->IsMyArea(item, 5) != 0
				&& memberPC->GetBodyMaxItemWeight() > memberPC->m_pcitemInventoryMgr.GetBodyItemWeight() + weight)
				break;
		}
	}
	if (i == memberNum)
		memberPC = m_owner;
	CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(item->GetITID(), P4_GetItemCount(item));
	if (newItem == 0)
		return;
	int identifyflag;
	item->GetParameterValue(VAR_ISIDENTIFIED, identifyflag);
	newItem->m_isIdentified = identifyflag != 0;
	newItem->SetUniqueIdentityNumV2(P4_GetItemUID(item));
	newItem->SetHireExpireDate(P4_GetItemHireExpireDate(item));
	{
	newItem->SetRandomOption(item->GetOption());
		int slot1, slot2, slot3, slot4;
		item->GetParameterValue(VAR_ITEM_SLOT1, slot1);
		item->GetParameterValue(VAR_ITEM_SLOT2, slot2);
		item->GetParameterValue(VAR_ITEM_SLOT3, slot3);
		item->GetParameterValue(VAR_ITEM_SLOT4, slot4);
		EQUIPSLOTINFO slotinfo;
		slotinfo.info[0] = (ITEMID)slot1;
		slotinfo.info[1] = (ITEMID)slot2;
		slotinfo.info[2] = (ITEMID)slot3;
		slotinfo.info[3] = (ITEMID)slot4;
		newItem->m_slotInfo = slotinfo;
	}
	if (newItem->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		int isdamaged, refininglevel;
		item->GetParameterValue(VAR_ISDAMAGED, isdamaged);
		item->GetParameterValue(VAR_REFININGLEVEL, refininglevel);
		IVItEquipItem* equipItem = (IVItEquipItem*)newItem.get();
		equipItem->m_isDamaged = isdamaged != 0;
		equipItem->m_refiningLevel = (unsigned char)refininglevel;
	}
	if (memberPC->m_pcitemInventoryMgr.Add(newItem, 0, 0, 1, 0) != 0)
	{
		memberPC->m_pcitemInventoryMgr.NotifyPickUpToParty(newItem);
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_PICKUPITEM, memberPC, 0, newItem, 0, newItem->GetCount(), 0, 0, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
		}
		memberPC->m_pcitemInventoryMgr.RefreshItemWeight();
		{
		P4_PACKET_NOTIFY_ACT outpacket2;
		outpacket2.header = 0x8a;
		outpacket2.startTime = timeGetTime();
		outpacket2.srcId = m_owner->GetAccountID();
		outpacket2.targetId = item->GetAccountID();
		outpacket2.action = ACTION_ITEMPICKUP;
		m_owner->Send(0x1d, (char*)&outpacket2);
		m_owner->MultiCast((char*)&outpacket2, 0x1d);
		}
		CCharacterMgr::GetObj()->RemoveCharacter(item);
	}
	else
		memberPC->m_pcitemInventoryMgr.FreeInventoryItem(newItem);
}

// part 5 (inv40)

// OFFSET: 0x004F6219
// FUNCTION: fn_05602
bool CPCItemInventoryMgr::IsMaxWeight(int item, int count)
{
	CITP* itp = g_itpMgr.GetITP(item);
	if (itp == NULL)
		return false;
	if (TYPE_QUEST == itp->GetType())
		return false;
	int weight = g_itpMgr.GetItemWeight(item) * count;
	return m_owner->GetBodyMaxItemWeight() < GetBodyItemWeight() + weight;
}

// OFFSET: 0x004F367C
// FUNCTION: fn_05530
int CPCItemInventoryMgr::CheckMaxItemCount(int item, int count)
{
	CARItemPtr itemPtr = CRecycleARItemMgr::GetObj()->AllocInventoryItem(item, count);
	IVItItem* aitem = itemPtr.get();
	if (aitem == NULL)
		return 3;
	CITP* itp = g_itpMgr.GetITP(aitem->m_ID);
	if (itp == NULL)
		return 3;
	if (MORE_THAN_30000(count))
		return 3;
	if (g_itpMgr.IsApparel(aitem->m_ID) != 0 && count > 1)
		return 3;
	unsigned short ret = 0;
	const unsigned long itemType = aitem->GetType();
	if (TYPE_QUEST == itp->GetType())
	{
		IVItItem* tItem = m_bodyItem.SearchItemByID(aitem->m_ID, false);
		if (tItem != NULL)
			ret = MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()) ? 3 : 0;
		return ret;
	}
	IVItItem* tItem = NULL;
	if (itemType == INVENTORYITEMTYPE_NORMALITEM || itemType == INVENTORYITEMTYPE_NORMALARROWITEM)
		tItem = m_bodyItem.SearchItemByID_GID(aitem->m_ID, 0);
	if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize())
	{
		if (g_itpMgr.IsApparel(aitem->m_ID) == 0 && tItem != NULL)
			ret = MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()) ? 2 : 0;
		else
			ret = 1;
	}
	else if (tItem != NULL)
		ret = MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()) ? 2 : 0;
	else if (TYPE_ARROW == itp->GetType() || TYPE_AMMO == itp->GetType() || TYPE_THROWWEAPON == itp->GetType()
		|| TYPE_CANNONBALL == itp->GetType())
	{
		IVItItem* arrow = GetEquipedArrow();
		if (arrow != NULL && aitem->m_ID == arrow->m_ID && MORE_THAN_30000(arrow->GetCount() + aitem->GetCount()))
			ret = 2;
	}
	return ret;
}

// OFFSET: 0x004F5FF9
// FUNCTION: fn_05600
int CPCItemInventoryMgr::IsInventoryRemainCount(int item, int count)
{
	unsigned short ret = 0;
	CARItemPtr itemPtr = CRecycleARItemMgr::GetObj()->AllocInventoryItem(item, count);
	IVItItem* aitem = itemPtr.get();
	if (aitem == NULL)
		return 0;
	CITP* itp = g_itpMgr.GetITP(aitem->GetID());
	if (itp == NULL)
		return 0;
	if (MORE_THAN_30000(count))
		return 2;
	const unsigned long itemType = aitem->GetType();
	if (TYPE_QUEST == itp->GetType())
	{
		IVItItem* tItem = m_bodyItem.SearchItemByID(aitem->GetID(), false);
		if (tItem != NULL)
			ret = MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()) ? 2 : 1;
		else
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x34ca,
				"CPCItemInventoryMgr::IsInventoryRemainCount TYPE_QUEST  not Item");
		return ret;
	}
	const unsigned long gid = aitem->GetMakerGID();
	IVItItem* tItem = NULL;
	if (itemType == INVENTORYITEMTYPE_NORMALITEM || itemType == INVENTORYITEMTYPE_NORMALARROWITEM)
	{
		if (m_bodyItem.IsAlreadyExist(aitem) != 0)
			tItem = m_bodyItem.SearchItemByID_GID(aitem->GetID(), gid);
	}
	ret = 1;
	const int size = m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize();
	if (m_owner->GetBodyMaxItemSize() <= size)
	{
		if (g_itpMgr.IsApparel(aitem->GetID()) == 0 && tItem != NULL)
			ret = MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()) ? 2 : 1;
		else
			ret = 2;
	}
	else if (g_itpMgr.IsApparel(aitem->GetID()) == 0)
	{
		if (tItem != NULL && MORE_THAN_30000(tItem->GetCount() + aitem->GetCount()))
			ret = 2;
	}
	else if (m_owner->GetBodyMaxItemSize() < count + size)
		ret = 2;
	if (ret == 1 && IsMaxWeight(item, count) == true)
		ret = 3;
	return ret;
}

int CPCItemInventoryMgr::isAddBodyItem(int weigth, int count)
{
	if (m_owner->GetBodyMaxItemWeight() < GetBodyItemWeight() + weigth)
		return 3;
	if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + count)
		return 9;
	return 0;
}

// OFFSET: 0x005049E2
// FUNCTION: fn_05724
bool CPCItemInventoryMgr::isAddBodyCashItem(int item, int count)
{
	const int weight = g_itpMgr.GetItemWeight(item) * count;
	if (m_owner->GetBodyMaxItemWeight() >= weight + GetBodyItemWeight())
	{
		if (m_owner->GetBodyMaxItemSize() > m_exchangeItem.GetSize() + m_equipedItem.GetSize() + m_bodyItem.GetSize() + count)
			return true;
	}
	return false;
}

namespace
{
#pragma pack(push, 1)
	struct P5_PACKET_LIST_HEADER
	{
		short header;
		short length;
	};
	// one weapon of ZC_NOTIFY_WEAPONITEMLIST
	struct P5_PACKET_REPAIRABLE_ITEM
	{
		short index;
		ITEMID ITID;
		unsigned char refiningLevel;
		EQUIPSLOTINFO slot;
	};
#pragma pack(pop)
}


// OFFSET: 0x004FAC75
// FUNCTION: fn_05644
int CPCItemInventoryMgr::OnNotifyWeaponItemList()
{
	P5_PACKET_LIST_HEADER outpacket;
	char buf[2048];
	std::vector<CARItemPtr>::iterator begin = m_bodyItem.GetDataBeginIterator();
	std::vector<CARItemPtr>::iterator end = m_bodyItem.GetDataEndIterator();
	outpacket.header = HEADER_ZC_NOTIFY_WEAPONITEMLIST;
	int len = 0;
	for (; begin != end; ++begin)
	{
		IVItEquipItem* item = static_cast<IVItEquipItem*>((*begin).get());
		if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
			continue;
		CITP* itp = g_itpMgr.GetITP(item->GetID());
		if (itp == 0)
			continue;
		if (!itp->IsWeapon())
			continue;
		if (item->m_isIdentified != 0 && g_petDefaultValue.IsPetEgg(item->GetID()) == 0 && itp->IsRefinable() != 0
			&& item->GetRefiningLevel() != 10)
		{
			P5_PACKET_REPAIRABLE_ITEM info;
			info.index = item->m_index;
			info.ITID = item->m_ID;
			info.refiningLevel = item->GetRefiningLevel();
			memcpy_s(&info.slot, sizeof(info.slot), &item->m_slotInfo, sizeof(item->m_slotInfo));
			memcpy_s(buf + len, sizeof(buf) - len, &info, sizeof(info));
			len += sizeof(info);
		}
		if (len >= 99)
			break;
	}
	if (len > 0)
	{
		outpacket.length = len + 4;
		m_owner->Send(4, (const char*)&outpacket);
		m_owner->Send(len, buf);
		return 1;
	}
	return 0;
}


int CPCItemInventoryMgr::PutMailBinaryItem(char* ItemBuffer, int ItemLen)
{
	Request request;
	request.par1 = (int)ItemBuffer;
	request.par2 = ItemLen;
	request.SetID(0);
	PASERRET::enumError ret = Parse(&request, true, false, true);
	if (ret != PASERRET::ERROR_NONE)
	{
		if (ret != PASERRET::ERROR_ADD)
			m_owner->AddErrorCnt("PCItemInventoryMgr.cpp", 0x2265, 4, timeGetTime());
		return 0;
	}
	RefreshItemWeight();
	return 1;
}

// OFFSET: 0x004F2CEC
// FUNCTION: fn_05522
IVItItem* CPCItemInventoryMgr::BuyCashPointItem(ITEMID in_ITID)
{
	if (g_itpMgr.GetITP(in_ITID) == 0)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x360d, "BuyCashPointItem => itp = NULL AID(%d)",
			m_owner->GetAccountID());
		return 0;
	}
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return 0;
	item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
	item->m_isIdentified = true;
	IVItItem* added = Add(item, 0, 0, 1, 0);
	if (added != 0)
		RefreshItemWeight();
	return added;
}

namespace
{
	// VAR_WEAPON and VAR_ACCESSORY of the script variable enum (ZoneEnums.h has no entry for them yet)
	const unsigned short P5_ITEM_DB_VERSION = 6;  // the last item DB version the readers take (0x4ff862)
	const int P5_VAR_WEAPON = 77;
	const int P5_VAR_ACCESSORY = 78;
}

// OFFSET: 0x0050011C
// FUNCTION: fn_05670
PASERRET CPCItemInventoryMgr::ParseV4_INVENTORYITEMTYPE_NORMALITEM(ITEMID in_ITID, int in_AddType,
	int in_IBDataVer, CReadBufferAddapter& io_ReadBuffer, bool in_bNotify)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return PASERRET(PASERRET::ERROR_CRITICAL_MEMORY_ALLOC, 0);
	if (item->GetType() != INVENTORYITEMTYPE_NORMALITEM)
		return PASERRET(PASERRET::ERROR_CRITICAL_MISMATCH_TYPE, 0);
	switch (in_IBDataVer)
	{
	case 1:
	{
		IVItNormalItemData data;
		memset(&data, 0, sizeof(data));
		memcpy_s(&data, sizeof(data), io_ReadBuffer.Get(5), 5);
		item->CopyFromParData(&data);
		break;
	}
	case 2:
	case 3:
	{
		IVItNormalItemData data;
		memset(&data, 0, sizeof(data));
		memcpy_s(&data, sizeof(data), io_ReadBuffer.Get(sizeof(data)), sizeof(data));
		item->CopyFromParData(&data);
		break;
	}
	default:
		if (!item->LoadItem(io_ReadBuffer, in_IBDataVer))
			return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
		break;
	}
	if (in_AddType == 0)
	{
		if (m_bodyItem.Add(item, 0, 1) == 0)
			return PASERRET(PASERRET::ERROR_ADD, 0);
		if (in_bNotify == true)
			NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	}
	else
	{
		item->m_isFavorite = false;  // only the body keeps the mark
		if (Add(item, in_AddType, 0, 0, 1) == 0)
			return PASERRET(PASERRET::ERROR_ADD, 0);
	}
	return PASERRET(PASERRET::ERROR_NONE, 0);
}

// OFFSET: 0x004FFF30
// FUNCTION: fn_05669
PASERRET CPCItemInventoryMgr::ParseV4_INVENTORYITEMTYPE_NORMALARROWITEM(ITEMID in_ITID, int in_AddType,
	int in_IBDataVer, CReadBufferAddapter& io_ReadBuffer, bool in_bNotify)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return PASERRET(PASERRET::ERROR_CRITICAL_MEMORY_ALLOC, 0);
	if (item->GetType() != INVENTORYITEMTYPE_NORMALARROWITEM)
		return PASERRET(PASERRET::ERROR_CRITICAL_MISMATCH_TYPE, 0);
	switch (in_IBDataVer)
	{
	case 1:
	case 2:
	case 3:
	{
		IVItNormalArrowItemData data;
		memset(&data, 0, sizeof(data));
		memcpy_s(&data, sizeof(data), io_ReadBuffer.Get(sizeof(data)), sizeof(data));
		item->CopyFromParData(&data);
		break;
	}
	default:
		if (!item->LoadItem(io_ReadBuffer, in_IBDataVer))
			return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
		break;
	}
	if (item->GetWearState() == 0x8000 && in_AddType == 0)
	{
		WEARLOCATION Pos = 0x8000;
		if (m_equipedItem.IsEquipable(Pos, item, 1) != 0)
		{
			m_bodyItem.Add(item, 0, 1);
			m_equipedItem.Add(m_bodyItem.Remove(item->GetIndex(), item->GetCount()), 0x8000, 1);
			return PASERRET(PASERRET::ERROR_NONE, 0);
		}
	}
	if (in_AddType == 0)
	{
		if (m_bodyItem.Add(item, 0, 1) == 0)
			return PASERRET(PASERRET::ERROR_ADD, 0);
		if (in_bNotify == true)
			NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	}
	else
	{
		item->m_isFavorite = false;  // only the body keeps the mark
		Add(item, in_AddType, 0, 0, 1);
	}
	return PASERRET(PASERRET::ERROR_NONE, 0);
}

// OFFSET: 0x004FFBAF
// FUNCTION: fn_05668
PASERRET CPCItemInventoryMgr::ParseV4_INVENTORYITEMTYPE_EQUIPITEM(ITEMID in_ITID, int in_AddType,
	int in_IBDataVer, CReadBufferAddapter& io_ReadBuffer, bool in_bNotify)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return PASERRET(PASERRET::ERROR_CRITICAL_MEMORY_ALLOC, 0);
	if (item->GetType() != INVENTORYITEMTYPE_EQUIPITEM)
		return PASERRET(PASERRET::ERROR_CRITICAL_MISMATCH_TYPE, 0);
	switch (in_IBDataVer)
	{
	case 1:
	case 2:
	case 3:
	{
		IVItEquipItemData data;
		memset(&data, 0, sizeof(data));
		memcpy_s(&data, sizeof(data), io_ReadBuffer.Get(sizeof(data)), sizeof(data));
		item->m_count = 1;
		item->CopyFromParData(&data);
		if (0 == item->GetUniqueIdentityNumV2())
			item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
		break;
	}
	default:
		if (!item->LoadItem(io_ReadBuffer, in_IBDataVer))
			return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
		break;
	}
	WEARLOCATION WearState = item->GetWearState();
	if (WearState != 0 && in_AddType == 0)
	{
		if (m_equipedItem.IsEquipable(WearState, item, 1) != 0)
		{
			if (m_bodyItem.Add(item, 0, 1) == 0)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x374f,
					"EquipItem Parsing_Error(1) AID:%d", m_owner->GetAccountID());
			if (m_equipedItem.Add(m_bodyItem.Remove(item->GetIndex(), item->GetCount()), WearState, 1) == 0)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3754,
					"EquipItem Parsing_Error(2) AID:%d", m_owner->GetAccountID());
		}
		else
		{
			item->SetWearState(0);
			if (m_bodyItem.Add(item, 0, 1) == 0)
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3765,
					"EquipItem Parsing_Error(3) AID:%d", m_owner->GetAccountID());
		}
		return PASERRET(PASERRET::ERROR_NONE, 0);
	}
	if (g_petDefaultValue.IsPetEgg(item->GetID()) != 0)
	{
		Check_PetNameModified((int)item->GetUniqueIdentityNumV2(), &item->m_slotInfo);
		if (static_cast<IVItEquipItem*>(item.get())->m_isDamaged != 0)
		{
			m_owner->CallPet(static_cast<IVItEquipItem*>(item.get()));
			m_owner->SetInstantVar(CInstantVar::CALLED_PET_EGG, item->GetID());  // 0x4ffe41
		}
	}
	if (in_AddType == 0)
	{
		if (m_bodyItem.Add(item, 0, 1) == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3780,
				"EquipItem Parsing_Error(4) AID:%d", m_owner->GetAccountID());
			return PASERRET(PASERRET::ERROR_ADD, 0);
		}
		if (in_bNotify == true)
			NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	}
	else
	{
		item->m_isFavorite = false;  // only the body keeps the mark
		if (Add(item, in_AddType, 0, 0, 1) == 0)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x378e,
				"EquipItem Parsing_Error(5) AID:%d", m_owner->GetAccountID());
	}
	return PASERRET(PASERRET::ERROR_NONE, 0);
}

// OFFSET: 0x00500277
// FUNCTION: fn_05671
PASERRET CPCItemInventoryMgr::ParseV4_INVENTORYITEMTYPE_QUESTITEM(ITEMID in_ITID, int in_AddType,
	int in_IBDataVer, CReadBufferAddapter& io_ReadBuffer, bool in_bNotify)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return PASERRET(PASERRET::ERROR_CRITICAL_MEMORY_ALLOC, 0);
	if (item->GetType() != INVENTORYITEMTYPE_QUESTITEM)
		return PASERRET(PASERRET::ERROR_CRITICAL_MISMATCH_TYPE, 0);
	switch (in_IBDataVer)
	{
	case 1:
	{
		IVItNormalItemData NormalItemData;
		memset(&NormalItemData, 0, sizeof(NormalItemData));
		memcpy_s(&NormalItemData, sizeof(NormalItemData), io_ReadBuffer.Get(5), 5);
		IVItQuestItemData data;
		memset(&data, 0, sizeof(data));
		data.ITID = NormalItemData.ITID;
		data.count = NormalItemData.count;
		item->CopyFromParData(&data);
		break;
	}
	case 2:
	{
		IVItNormalItemData NormalItemData;
		memset(&NormalItemData, 0, sizeof(NormalItemData));
		memcpy_s(&NormalItemData, sizeof(NormalItemData), io_ReadBuffer.Get(sizeof(NormalItemData)), sizeof(NormalItemData));
		IVItQuestItemData data;
		memset(&data, 0, sizeof(data));
		data.ITID = NormalItemData.ITID;
		data.count = NormalItemData.count;
		item->CopyFromParData(&data);
		break;
	}
	case 3:
	{
		IVItQuestItemData data;
		memset(&data, 0, sizeof(data));
		memcpy_s(&data, sizeof(data), io_ReadBuffer.Get(sizeof(data)), sizeof(data));
		item->CopyFromParData(&data);
		break;
	}
	default:
		if (!item->LoadItem(io_ReadBuffer, in_IBDataVer))
		return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
		break;
	}
	if (in_AddType == 0)
		m_bodyItem.Add(item, 0, 1);
	else
		Add(item, in_AddType, 0, 0, 1);
	return PASERRET(PASERRET::ERROR_NONE, 0);
}

// OFFSET: 0x004FFA40
// FUNCTION: fn_05667
PASERRET CPCItemInventoryMgr::ParseV4_INVENTORYITEMTYPE_CASHPOINTITEM(ITEMID in_ITID, int in_AddType,
	int in_IBDataVer, CReadBufferAddapter& io_ReadBuffer, bool in_bNotify)
{
	CARItemPtr item = CRecycleARItemMgr::GetObj()->AllocInventoryItem(in_ITID, 1);
	if (item.get() == NULL)
		return PASERRET(PASERRET::ERROR_CRITICAL_MEMORY_ALLOC, 0);
	if (item->GetType() != INVENTORYITEMTYPE_CASHPOINTITEM)
		return PASERRET(PASERRET::ERROR_CRITICAL_MISMATCH_TYPE, 0);
	switch (in_IBDataVer)
	{
	case 1:
	case 2:
	case 3:
		return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
	default:
		if (!item->LoadItem(io_ReadBuffer, in_IBDataVer))
			return PASERRET(PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION, 0);
		break;
	}
	if (in_AddType == 0)
	{
		if (m_bodyItem.Add(item, 0, 1) == 0)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3823,
				"CashPointItem Parsing_Error(4) AID:%d", m_owner->GetAccountID());
			return PASERRET(PASERRET::ERROR_ADD, 0);
		}
		if (in_bNotify == true)
			NotifyAckAddItemToBody(PICKUP_SUCCEED, item);
	}
	else
	{
		item->m_isFavorite = false;  // only the body keeps the mark
		if (Add(item, in_AddType, 0, 0, 1) == 0)
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x3831,
				"CashPointItem Parsing_Error(5) AID:%d", m_owner->GetAccountID());
	}
	return PASERRET(PASERRET::ERROR_NONE, 0);
}

// OFFSET: 0x004FF7E3
// FUNCTION: fn_05666
PASERRET::enumError CPCItemInventoryMgr::ParseV4(Request* in_pRequest, bool in_bNotify, bool in_bUseZip,
	bool in_bUseItemType)
{
	unsigned long AddType;
	switch (in_pRequest->GetID())
	{
	case 0:
		m_owner->UpdateParameterValue(P5_VAR_WEAPON, 0);
		m_owner->UpdateParameterValue(P5_VAR_ACCESSORY, 0);
		AddType = 0;
		break;
	case 1:
		AddType = 2;
		break;
	case 2:
		AddType = 1;
		break;
	case 0x16:
		AddType = 10;
		break;
	default:
		return PASERRET::ERROR_CRITICAL_UNKNOWN_PASING_TYPE;
	}
	const unsigned short version = *reinterpret_cast<const unsigned short*>(in_pRequest->par1);
	const unsigned char* data = reinterpret_cast<const unsigned char*>(in_pRequest->par1) + 2;
	int bytes = in_pRequest->par2 - 2;
	if (version < 1 || version > P5_ITEM_DB_VERSION)
	{
		NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 14433,
			"item parsing: invalid versioninfo %d, AID:%d,GID:%d,AddType:%d", version, m_owner->GetAccountID(),
			m_owner->GetCharacterID(), AddType);
		return PASERRET::ERROR_CRITICAL_UNKNOWN_VERSION;
	}
	CReadBufferAddapter ReadBuffer(data, bytes);
	while (ReadBuffer.GetReadBytes() < ReadBuffer.GetDataBytes())
	{
		if (in_bUseItemType == true)
			ReadBuffer.Get(2);
		ITEMID ITID = CItemDBViewITID()(ReadBuffer, version);
		PASERRET ret;
		switch (g_itpMgr.GetInventoryItemType(ITID))
		{
		case INVENTORYITEMTYPE_NORMALITEM:
			ret = ParseV4_INVENTORYITEMTYPE_NORMALITEM(ITID, AddType, version, ReadBuffer, in_bNotify);
			break;
		case INVENTORYITEMTYPE_NORMALARROWITEM:
			ret = ParseV4_INVENTORYITEMTYPE_NORMALARROWITEM(ITID, AddType, version, ReadBuffer, in_bNotify);
			break;
		case INVENTORYITEMTYPE_EQUIPITEM:
			ret = ParseV4_INVENTORYITEMTYPE_EQUIPITEM(ITID, AddType, version, ReadBuffer, in_bNotify);
			break;
		case INVENTORYITEMTYPE_QUESTITEM:
			ret = ParseV4_INVENTORYITEMTYPE_QUESTITEM(ITID, AddType, version, ReadBuffer, in_bNotify);
			break;
		case INVENTORYITEMTYPE_CASHPOINTITEM:
			ret = ParseV4_INVENTORYITEMTYPE_CASHPOINTITEM(ITID, AddType, version, ReadBuffer, in_bNotify);
			break;
		default:
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 14499,
				"Error unknown Inventory Item Type  ITID=%d", ITID);
			return PASERRET::ERROR_CRITICAL_NOTEXIST_TYPE;
		}
		if (ret.m_error != PASERRET::ERROR_NONE)
			return ret.m_error;
	}
	return PASERRET::ERROR_NONE;
}

// OFFSET: 0x004FF1F2
// FUNCTION: fn_05660
PASERRET::enumError CPCItemInventoryMgr::Parse(Request* in_pRequest, bool in_bNotify, bool in_bUseZip,
	bool in_bUseItemType)
{
	return ParseV4(in_pRequest, in_bNotify, in_bUseZip, in_bUseItemType);
}

// OFFSET: 0x00502F64
// FUNCTION: fn_05695
IVItItem* CPCItemInventoryMgr::SearchItemByUniqueIdentityNum(enumInventoryType in_InventoryType, __int64 in_UID)
{
	switch (in_InventoryType)
	{
	case BODY:
		return m_bodyItem.SearchItemByUniqueIdentityNum(in_UID);
	case CART:
		return m_cartItem.SearchItemByUniqueIdentityNum(in_UID);
	case STORE:
		return m_storeItem.SearchItemByUniqueIdentityNum(in_UID);
	case EXCHANGE:
		return m_exchangeItem.SearchItemByUniqueIdentityNum(in_UID);
	case EQUIPMENT:
		return m_equipedItem.SearchItemByUniqueIdentityNum(in_UID);
	case MCSTORE:
		return m_mcStoreItem.SearchItemByUniqueIdentityNum(in_UID);
	case AUCTION:
		return m_AuctionItem.SearchItemByUniqueIdentityNum(in_UID);
	}
	return 0;
}

// OFFSET: 0x004F5C2E
// FUNCTION: fn_05588
void CPCItemInventoryMgr::HireItemCheckAdd(enumInventoryType in_InventoryType, IVItItem* in_pItem)
{
	m_owner->m_HireItemCtrl.RequestAdd(in_InventoryType, in_pItem);
}

extern CItemLog g_itemLog;  // ItemLog.cpp

namespace
{
#pragma pack(push, 1)
	struct P5_PACKET_ZC_CASH_ITEM_DELETE
	{
		short header;
		short index;
		ITEMID ITID;
	};
#pragma pack(pop)
}


// OFFSET: 0x004FA1C4
// FUNCTION: fn_05635
void CPCItemInventoryMgr::OnHireItemReturn(short in_Index)
{
	IVItItem* pItem = m_bodyItem.SearchItemByIndex(in_Index);
	if (pItem == 0)
		return;
	ITEMID ITID = pItem->GetID();
	const long HireExpireData = pItem->GetHireExpireDate();
	const long now = _time32(0);
	if (HireExpireData <= 0 || HireExpireData > now)
		return;
	if (g_itpMgr.GetITP(pItem->GetID()) == 0)
		return;
	CARItemPtr removed = m_bodyItem.Remove(pItem->GetIndex(), pItem->GetCount());
	if (removed.get() == NULL)
		return;
	if (IsSwapEquipItem((unsigned short)in_Index, false))
		RemoveSwapEquip(in_Index);
	CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
	CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
	if (itemLogDB != NULL)
	{
		if (itemLogDB->SetItemLog(ITEMLOG_CASH_AUTO_DELETE, m_owner, 0, removed, 0, removed->GetCount(), 0, 0, "", 0))
			CAdvancedDBLogMgr::GetObj()->Request(logWork);
	}
	P5_PACKET_ZC_CASH_ITEM_DELETE packet;
	packet.header = HEADER_ZC_CASH_ITEM_DELETE;
	packet.ITID = ITID;
	packet.index = in_Index;
	m_owner->Send(sizeof(packet), (const char*)&packet);
	CFontShopMgr::GetObj()->Expire(m_owner, ITID);
	if (ITID == 0x314e && m_owner->GetEffective(EFST_ALL_RIDING, 0) != 0 && m_owner->GetItemCount(0x314e) <= 0)
		m_owner->ResetEffective(EFST_ALL_RIDING, 0);
}


namespace
{
#pragma pack(push, 1)
	// ZC_ITEM_PICKUP_PARTY
	struct P5_PACKET_ZC_ITEM_PICKUP_PARTY
	{
		short PacketType;
		unsigned long AID;
		ITEMID ITID;
		unsigned char IsIdentified;
		unsigned char IsDamaged;
		unsigned char RefiningLevel;
		EQUIPSLOTINFO slot;
		unsigned short location;
		unsigned char type;
	};
#pragma pack(pop)
}


// OFFSET: 0x004F908F
// FUNCTION: fn_05623
void CPCItemInventoryMgr::NotifyPickUpToParty(IVItItem* item)
{
	if (m_owner->m_characterInfo.GroupID == 0 || item == 0)
		return;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == 0 || !itp->IsPickUpNotifyParty())
		return;
	P5_PACKET_ZC_ITEM_PICKUP_PARTY outpacket;
	outpacket.PacketType = HEADER_ZC_ITEM_PICKUP_PARTY;
	outpacket.AID = m_owner->GetAccountID();
	outpacket.ITID = item->m_ID;
	outpacket.IsIdentified = item->m_isIdentified;
	outpacket.location = itp->GetLocation(m_owner->m_characterInfo.job);
	outpacket.type = (unsigned char)itp->GetType();
	outpacket.slot = item->m_slotInfo;
	outpacket.IsDamaged = 0;
	outpacket.RefiningLevel = 0;
	if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
	{
		outpacket.IsDamaged = static_cast<IVItEquipItem*>(item)->m_isDamaged;
		outpacket.RefiningLevel = static_cast<IVItEquipItem*>(item)->GetRefiningLevel();
	}
	m_owner->SendPacketToPartyInMap(sizeof(outpacket), (char*)&outpacket, true);
}

int CPCItemInventoryMgr::GetBlacksmithPlusAttackPower(int position)
{
	int power = 0;
	IVItEquipItem* item = GetEquipedItem(position);
	if (item != 0 && item->m_slotInfo.info[0] == 0xff)
	{
		power = (item->m_slotInfo.info[1] >> 8) & 0xff;
		if (power == 15)
			power = 40;
	}
	return power;
}

// OFFSET: 0x004F52B2
// FUNCTION: fn_05554
bool CPCItemInventoryMgr::GetBlacksmithWeaponProperty(int position, int& weaponProperty)
{
	weaponProperty = 0;
	IVItEquipItem* item = GetEquipedItem(position);
	if (item != 0 && item->m_slotInfo.info[0] == 0xff)
	{
		weaponProperty = item->m_slotInfo.info[1] & 0xff;
		return true;
	}
	return false;
}

// the head of the item list packets; the items follow
#pragma pack(push, 1)
struct PACKET_ZC_INVENTORY_ITEMLIST_NORMAL_V5
{
	short PacketType;
	short PacketLength;
};
struct PACKET_ZC_INVENTORY_ITEMLIST_EQUIP_V5
{
	short PacketType;
	short PacketLength;
};
struct PACKET_ZC_CART_ITEMLIST_NORMAL_V5
{
	short PacketType;
	short PacketLength;
};
struct PACKET_ZC_CART_ITEMLIST_EQUIP_V5
{
	short PacketType;
	short PacketLength;
};
struct PACKET_ZC_STORE_ITEMLIST_NORMAL_V5
{
	short PacketType;
	short PacketLength;
	char storeName[24];
};
struct PACKET_ZC_STORE_ITEMLIST_EQUIP_V5
{
	short PacketType;
	short PacketLength;
	char storeName[24];
};
struct PACKET_ZC_GUILDSTORE_ITEMLIST_NORMAL
{
	short PacketType;
	short PacketLength;
	char storeName[24];
};
struct PACKET_ZC_GUILDSTORE_ITEMLIST_EQUIP
{
	short PacketType;
	short PacketLength;
	char storeName[24];
};
#pragma pack(pop)

// ASB6 0x4b3614: one packet per list, and the store's have its name in front and go out when empty too. Case 8 is
// the guild storage.
// OFFSET: 0x004F5776
// FUNCTION: fn_05575
void CPCItemInventoryMgr::GetBodyItemList(std::vector<unsigned char>& out_NormalList, std::vector<unsigned char>& out_EquipList)
{
	m_bodyItem.GetAllNormalItemInfoWithBinaryFormat3(out_NormalList);
	m_equipedItem.GetAllNormalItemInfoWithBinaryFormat3(out_NormalList);
	m_bodyItem.GetAllEquipedItemInfoWithBinaryFormat3(out_EquipList );
	m_equipedItem.GetAllEquipedItemInfoWithBinaryFormat3(out_EquipList );
}

namespace
{
	// 0x4f1b6b: the items of the cart or a storage, at most 100 to a packet and one packet each 100 ms, then the count.
	// EFST 0x120 is on until the end; name ours
	class CTask_GetAll_ItemList : public ActorScheduler::CTask
	{
		const std::vector<unsigned char> m_NormalList;
		const std::vector<unsigned char> m_EquipList;
		int m_Pos;
		int m_Step;
		const int m_Type;
		const int m_WaitID;
	public:
		// OFFSET: 0x004F18E5
		// FUNCTION: fn_05506
		CTask_GetAll_ItemList(const int in_Type, const int in_WaitID, const std::vector<unsigned char>& in_NormalList,
			const std::vector<unsigned char>& in_EquipList)
			: CTask(136, timeGetTime()), m_NormalList(in_NormalList), m_EquipList(in_EquipList), m_Pos(0), m_Step(0),
			  m_Type(in_Type), m_WaitID(in_WaitID)
		{
		}
		// OFFSET: 0x004F1ACF
		// FUNCTION: fn_05510
		virtual ~CTask_GetAll_ItemList()
		{
		}
		// OFFSET: 0x004F1B6B
		// FUNCTION: fn_05512
		virtual bool operator()(CActor* in_cpActor)
		{
			if (in_cpActor->GetType() != PC_TYPE)
				return true;
			CPC* cpPC = (CPC*)in_cpActor;
			if (!cpPC->m_isValid)
				return true;
			if (m_Step == 0)
			{
				const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 100 * 35;
				unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
				if (Buffer != NULL)
				{
					NMemoryHelper Helper(Buffer, BufferSize);
					P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
					const int MaxSize = 100 * ITEMLIST_NORMAL_SIZE;
					const int Left = m_NormalList.size() - m_Pos;
					const int Size = Left > MaxSize ? MaxSize : Left;
					Packet->PacketType = 0xb09;
					Packet->type = (unsigned char)m_Type;
					if (Size > 0)
						memcpy_s(Helper.Get(Size), Size, &m_NormalList[m_Pos], Size);
					Packet->PacketLength = (short)Helper.GetUsedBytes();
					cpPC->Send(Packet->PacketLength, (char*)Packet);
					if (Left <= MaxSize)
					{
						m_Step = 1;
						m_Pos = 0;
					}
					else
						m_Pos += Size;
					_freea(Buffer);
				}
			}
			else if (m_Step == 1)
			{
				const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 100 * 68;
				unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
				if (Buffer != NULL)
				{
					NMemoryHelper Helper(Buffer, BufferSize);
					P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
					const int MaxSize = 100 * ITEMLIST_EQUIP_SIZE;
					const int Left = m_EquipList.size() - m_Pos;
					const int Size = Left > MaxSize ? MaxSize : Left;
					Packet->PacketType = 0xb0a;
					Packet->type = (unsigned char)m_Type;
					if (Size > 0)
						memcpy_s(Helper.Get(Size), Size, &m_EquipList[m_Pos], Size);
					Packet->PacketLength = (short)Helper.GetUsedBytes();
					cpPC->Send(Packet->PacketLength, (char*)Packet);
					if (Left <= MaxSize)
					{
						m_Step = 2;
						m_Pos = 0;
					}
					else
						m_Pos += Size;
					_freea(Buffer);
				}
			}
			else if (m_Step == 2)
			{
				P7_PACKET_ITEMLIST_END Packet;
				Packet.PacketType = 0xb0b;
				Packet.type = (unsigned char)m_Type;
				Packet.flag = 0;
				cpPC->Send(sizeof(Packet), (char*)&Packet);
				if (m_Type == ITEMLIST_STORE)
				{
					cpPC->m_pcitemInventoryMgr.NotifyStoreItemCountInfo(2);
					cpPC->m_pcitemInventoryMgr.UpdateAchievementOnStoreOpen();
				}
				else if (m_Type == ITEMLIST_GUILDSTORE)
					cpPC->m_pcitemInventoryMgr.NotifyStoreItemCountInfo(8);
				cpPC->ResetEffective(EFST_NOACTION_WAIT, m_WaitID);
				return true;
			}
			else
			{
				P7_PACKET_ITEMLIST_END Packet;
				Packet.PacketType = 0xb0b;
				Packet.type = (unsigned char)m_Type;
				Packet.flag = 1;
				cpPC->Send(sizeof(Packet), (char*)&Packet);
				cpPC->ResetEffective(EFST_NOACTION_WAIT, m_WaitID);
				return true;
			}
			m_Time = timeGetTime() + 100;
			return false;
		}
	};
}

// OFFSET: 0x004F3667
// FUNCTION: fn_05529
void CPCItemInventoryMgr::UpdateAchievementOnStoreOpen()
{
	m_storeItem.UpdateAchievementOnOpen(m_owner->m_achievementMgr);
}

// 0x4f8566: only the start of the list; the items follow by CTask_SendItemList
// OFFSET: 0x004F8566
// FUNCTION: fn_05617
void CPCItemInventoryMgr::NotifyItemInfo(unsigned long in_Type)
{
	switch (in_Type)
	{
	case 1:
	{
		P7_PACKET_ITEMLIST Packet;
		Packet.type = ITEMLIST_CART;
		Packet.PacketType = 0xb08;
		Packet.PacketLength = sizeof(Packet);
		m_owner->Send(sizeof(Packet), (char*)&Packet);

		const int WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
		m_owner->SetEffective(EFST_NOACTION_WAIT, 40000, WaitID, timeGetTime(), 0, 0);
		std::vector<unsigned char> NormalList;
		std::vector<unsigned char> EquipList;
		m_cartItem.GetAllNormalItemInfoWithBinaryFormat3(NormalList);
		m_cartItem.GetAllEquipedItemInfoWithBinaryFormat3(EquipList );
		m_owner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
			new (std::nothrow) CTask_GetAll_ItemList(ITEMLIST_CART, WaitID, NormalList, EquipList)));
		break;
	}
	case 2:
	{
		const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 24;
		unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
		if (Buffer != NULL)
		{
			NMemoryHelper Helper(Buffer, BufferSize);
			P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
			Packet->PacketType = 0xb08;
			Packet->type = ITEMLIST_STORE;
			const int NameLength = m_storeItem.GetStoreName().size();
			memcpy_s(Helper.Get(NameLength), NameLength, m_storeItem.GetStoreName().c_str(), NameLength);
			Packet->PacketLength = (short)Helper.GetUsedBytes();
			m_owner->Send(Packet->PacketLength, (char*)Packet);

			const int WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
			m_owner->SetEffective(EFST_NOACTION_WAIT, 40000, WaitID, timeGetTime(), 0, 0);
			std::vector<unsigned char> NormalList;
			std::vector<unsigned char> EquipList;
			m_storeItem.GetAllNormalItemInfoWithBinaryFormat3(NormalList);
			m_storeItem.GetAllEquipedItemInfoWithBinaryFormat3(EquipList );
			m_owner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
				new (std::nothrow) CTask_GetAll_ItemList(ITEMLIST_STORE, WaitID, NormalList, EquipList)));
			_freea(Buffer);
		}
		break;
	}
	case 8:
	{
		const int BufferSize = sizeof(P7_PACKET_ITEMLIST) + 24;
		unsigned char* Buffer = (unsigned char*)_malloca(BufferSize);
		if (Buffer != NULL)
		{
			NMemoryHelper Helper(Buffer, BufferSize);
			P7_PACKET_ITEMLIST* Packet = (P7_PACKET_ITEMLIST*)Helper.Get(sizeof(P7_PACKET_ITEMLIST));
			Packet->PacketType = 0xb08;
			Packet->type = ITEMLIST_GUILDSTORE;
			const int NameLength = m_storeItem.GetStoreName().size();
			memcpy_s(Helper.Get(NameLength), NameLength, m_storeItem.GetStoreName().c_str(), NameLength);
			Packet->PacketLength = (short)Helper.GetUsedBytes();
			m_owner->Send(Packet->PacketLength, (char*)Packet);

			const int WaitID = CAsyncWorkIdentityMgr::GetObj()->GetID();
			m_owner->SetEffective(EFST_NOACTION_WAIT, 40000, WaitID, timeGetTime(), 0, 0);
			std::vector<unsigned char> NormalList;
			std::vector<unsigned char> EquipList;
			m_storeItem.GetAllNormalItemInfoWithBinaryFormat3(NormalList);
			m_storeItem.GetAllEquipedItemInfoWithBinaryFormat3(EquipList );
			m_owner->InsertSchedule(std::tr1::shared_ptr<ActorScheduler::CTask>(
				new (std::nothrow) CTask_GetAll_ItemList(ITEMLIST_GUILDSTORE, WaitID, NormalList, EquipList)));
			_freea(Buffer);
		}
		break;
	}
	}
}

// OFFSET: 0x004F5F16
// FUNCTION: fn_05598
bool CPCItemInventoryMgr::IsEnable_UseItem(ITEMID ITID)
{
	if (CCheckUseItemList::GetObj()->IsLimited_Create(ITID) == true && (GetBodyItemWeightByPercent() >= 70
		|| m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize()
		|| m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + 10))
	{
		NotifyAckAddItemToBody(8, 0);  // 0x4f5fc7: one answer for all three
		return false;
	}
	return true;
}


// OFFSET: 0x004F38AF
// FUNCTION: fn_05531
bool CPCItemInventoryMgr::Check_PetNameModified(int dbkey, EQUIPSLOTINFO* slotInfo)
{
	unsigned long GID = 0;
	PET_PROPERTY property;
	property.dbkey = dbkey;
	if (InstanceCPetDB()->Get_WithGID(&property, GID) == true)
	{
		slotInfo->info[3] = (ITEMID)property.modified;
		return true;
	}
	return false;
}

// OFFSET: 0x0050392C
// FUNCTION: fn_05707
void CPCItemInventoryMgr::SetItemPartyInMap(int npcAID, int ITID, int count)
{
	UpdateBodyItemCount(ITID, count, 9, false);
}

// part 6 (inv40)

extern CChangeMaterialLog g_ChagneMaterialLog;

// OFFSET: 0x004F3013
// FUNCTION: fn_05528
void CPCItemInventoryMgr::ChangeMaterial(const std::vector<std::pair<int, int> >& in_MaterialList)
{
	bool ImportantMaterialItem = false;
	bool ImportantProductItem = false;
	std::vector<CChangeMaterialMgrStuff::lcItem> Materials;
	for (std::vector<std::pair<int, int> >::const_iterator iter = in_MaterialList.begin(); iter != in_MaterialList.end();
		++iter)
	{
		const int ItemIdx = iter->first;
		const int ItemCnt = iter->second;
		IVItItem* cpItem = m_bodyItem.SearchItemByIndex((short)ItemIdx);
		if (cpItem == NULL || cpItem->GetCount() < ItemCnt)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16014, 4, timeGetTime());
			return;
		}
		if (IsSwapEquipItem((unsigned short)ItemIdx, true))
			return;
		if (cpItem->m_isIdentified == false)
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_FAIL_MATERIAL_IDENTITY);
			return;
		}
		Materials.push_back(CChangeMaterialMgrStuff::lcItem(cpItem->GetID(), ItemCnt));
		if (g_importantItem.IsImportantItem(cpItem->GetID()))
			ImportantMaterialItem = true;
	}

	std::pair<int, std::vector<CChangeMaterialMgrStuff::lcItem> > ret = CChangeMaterialMgr::m_cpSelf->ChangeMaterial(Materials);
	switch (ret.first)
	{
	case 0:
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_RECIPE_NOTEXIST);
		return;
	case 1:
	{
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CChangeMaterialLogDB"));
			CChangeMaterialLogDB* materialLogDB = static_cast<CChangeMaterialLogDB*>(logWork.get());
			if (materialLogDB != NULL && ImportantMaterialItem && materialLogDB->SetChangeMaterialLog(1, m_owner, NULL, 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		for (std::vector<std::pair<int, int> >::const_iterator iter = in_MaterialList.begin();
			iter != in_MaterialList.end(); ++iter)
		{
			const int ItemIdx = iter->first;
			const int ItemCnt = iter->second;
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CChangeMaterialLogDB"));
			CChangeMaterialLogDB* materialLogDB = static_cast<CChangeMaterialLogDB*>(logWork.get());
			if (materialLogDB != NULL && ImportantMaterialItem && materialLogDB->SetChangeMaterialLog(2, m_owner, m_bodyItem.SearchItemByIndex((short)ItemIdx), ItemCnt))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			DeleteItem(0, (short)ItemIdx, (short)ItemCnt);
			m_owner->NotifyDeleteItemFromBody((unsigned short)ItemIdx, (short)ItemCnt, 3);
		}
		RefreshItemWeight();
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_FAIL_MATERIAL_DESTROY);
		break;
	}
	case 2:
	{
		const std::vector<CChangeMaterialMgrStuff::lcItem>& Products = ret.second;
		int ProductWeight = 0;
		int ProductKindCnt = 0;
		for (std::vector<CChangeMaterialMgrStuff::lcItem>::const_iterator iter = Products.begin(); iter != Products.end();
			++iter)
		{
			ProductWeight += (short)g_itpMgr.GetItemWeight((ITEMID)iter->m_ID) * iter->m_Cnt;
			ProductKindCnt++;
			if (g_importantItem.IsImportantItem(iter->m_ID))
				ImportantProductItem = true;
		}
		if (GetBodyItemWeightByPercent() >= 90 || m_owner->GetBodyMaxItemWeight() <= m_owner->m_pcitemInventoryMgr.GetBodyItemWeight() + ProductWeight)
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_INVENTORY_WEIGHT_OVER);
			return;
		}
		if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + ProductKindCnt)
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_INVENTORY_KINDCNT_OVER);
			return;
		}
		{
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CChangeMaterialLogDB"));
			CChangeMaterialLogDB* materialLogDB = static_cast<CChangeMaterialLogDB*>(logWork.get());
			if (materialLogDB != NULL && (ImportantMaterialItem || ImportantProductItem) && materialLogDB->SetChangeMaterialLog(0, m_owner, NULL, 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		for (std::vector<std::pair<int, int> >::const_iterator iter = in_MaterialList.begin();
			iter != in_MaterialList.end(); ++iter)
		{
			const int ItemIdx = iter->first;
			const int ItemCnt = iter->second;
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CChangeMaterialLogDB"));
			CChangeMaterialLogDB* materialLogDB = static_cast<CChangeMaterialLogDB*>(logWork.get());
			if (materialLogDB != NULL && (ImportantMaterialItem || ImportantProductItem) && materialLogDB->SetChangeMaterialLog(2, m_owner, m_bodyItem.SearchItemByIndex((short)ItemIdx), ItemCnt))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
			DeleteItem(0, (short)ItemIdx, (short)ItemCnt);
			m_owner->NotifyDeleteItemFromBody((unsigned short)ItemIdx, (short)ItemCnt, 3);
		}
		for (std::vector<CChangeMaterialMgrStuff::lcItem>::const_iterator iter = Products.begin(); iter != Products.end();
			++iter)
		{
			IVItItem* item = m_owner->OnAddItem(iter->m_ID, 0, iter->m_Cnt, 0, false, 2);
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CChangeMaterialLogDB"));
			CChangeMaterialLogDB* materialLogDB = static_cast<CChangeMaterialLogDB*>(logWork.get());
			if (materialLogDB != NULL && (ImportantMaterialItem || ImportantProductItem) && materialLogDB->SetChangeMaterialLog(3, m_owner, item, iter->m_Cnt))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
		RefreshItemWeight();
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_CHANGEMATERIAL, MSI_SKILL_SUCCESS);
		break;
	}
	}
}

// GN_MIX_COOKING_operation, GN_MAKEBOMB_operation and GN_S_PHARMACY_operation: the Geneticist's manufacture skills
// (the recipes are CGenetic3rd2SkillDataMgr's). The tail of the three is the same: the weight and slot checks, the
// materials consumed, the product added.
// OFFSET: 0x004F4B33
// FUNCTION: fn_05551
void CPCItemInventoryMgr::GN_MIX_COOKING_operation(int in_ProductItemID)
{
	static CSkillTypeInfo* cpSK_GN_MIX_COOKING = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_MIX_COOKING);

	int GN_MIX_COOKING_Level = m_owner->GetInstantVar(CInstantVar::GN_MIX_COOKING_SPELL_LEVEL);
	int MaterialMultiplyFactor = static_cast<SK_GN_MIX_COOKING*>(cpSK_GN_MIX_COOKING)->GetMultiplyFactor(GN_MIX_COOKING_Level);
	const CGenetic3rd2SkillDataMgr::MIXCOOKING_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetMixCookingBook();
	CGenetic3rd2SkillDataMgr::MIXCOOKING_BOOK::const_iterator bookIter =
		book.find(in_ProductItemID);
	if (bookIter == book.end())
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16228, 4, timeGetTime());
		return;
	}
	const CGenetic3rd2SkillDataMgrStuff::lcMixCookingRecipe& recipe = bookIter->second;
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
	{
		IVItItem* item = SearchItemByID(0, (ITEMID)matIter->m_ID);
		if (item == NULL || item->GetCount() < matIter->m_Cnt * MaterialMultiplyFactor)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16238, 4, timeGetTime());
			return;
		}
	}

	int myJobLevel = 0;
	int myDex = 0;
	int myLuk = 0;
	m_owner->GetParameterValue(VAR_JOBLEVEL, myJobLevel);
	m_owner->GetParameterValue(VAR_DEX, myDex);
	m_owner->GetParameterValue(VAR_LUK, myLuk);
	int power = (int)(myLuk * 0.5 + myJobLevel * 0.25 + myDex / 3.0);
	int rnd = GetServerRandom(30, 150) + recipe.m_DifficultFactor;
	int ProductMultiplyFactor = 0;
	if (GN_MIX_COOKING_Level == 1)
	{
		ProductMultiplyFactor = (power >= rnd);
	}
	else if (GN_MIX_COOKING_Level >= 2)
	{
		int diff = power - rnd;
		if (diff >= 30)
			ProductMultiplyFactor = GetServerRandom(10, 12);
		else if (diff >= 10)
			ProductMultiplyFactor = 10;
		else if (diff >= -10)
			ProductMultiplyFactor = 8;
		else if (diff >= -30)
			ProductMultiplyFactor = 5;
	}

	const CGenetic3rd2SkillDataMgrStuff::lcItem& product = recipe.m_Product;
	const int productWeight = g_itpMgr.GetItemWeight(product.m_ID) * product.m_Cnt * ProductMultiplyFactor;
	if (GetBodyItemWeightByPercent() < 90 && m_owner->GetBodyMaxItemWeight() > productWeight + GetBodyItemWeight())
	{
		if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + 1)
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MIX_COOKING, MSI_SKILL_INVENTORY_KINDCNT_OVER);
			return;
		}
	}
	else
	{
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MIX_COOKING, MSI_SKILL_INVENTORY_WEIGHT_OVER);
		return;
	}
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
		m_owner->ConsumeItem((ITEMID)matIter->m_ID, matIter->m_Cnt * MaterialMultiplyFactor, NULL, 0);

	if (ProductMultiplyFactor > 0)
	{
		m_owner->OnAddItem(product.m_ID, 0, product.m_Cnt * ProductMultiplyFactor, 0, false, 2);
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MIX_COOKING, MSI_SKILL_SUCCESS);
		return;
	}

	int CompensationMutiplyFactor = 1;
	if (GN_MIX_COOKING_Level != 1)
		CompensationMutiplyFactor = GetServerRandom(5, 10);
	const CGenetic3rd2SkillDataMgr::MIXCOOKING_COMPENSATION_NOTE& note =
		InstanceCGenetic3rd2SkillDataMgr()->GetMixCookingCompensationNote();
	int permill = GetServerRandom(0, 20000) % 1000;
	int threshold = 1000;
	for (CGenetic3rd2SkillDataMgr::MIXCOOKING_COMPENSATION_NOTE::const_iterator it = note.begin(); it != note.end(); ++it)
	{
		threshold -= it->m_PermillRandomFactor;
		if (threshold < 0)
			threshold = 0;
		if (threshold < permill)
		{
			m_owner->OnAddItem(it->m_ID, 0, it->m_Cnt * CompensationMutiplyFactor, 0, false, 2);  // 0x4f4eaf
			break;
		}
	}
	SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MIX_COOKING, MSI_SKILL_FAIL);
}

// OFFSET: 0x004F47EF
// FUNCTION: fn_05550
void CPCItemInventoryMgr::GN_MAKEBOMB_operation(int in_ProductItemID)
{
	static CSkillTypeInfo* cpSK_GN_MAKEBOMB = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_MAKEBOMB);

	int GN_MAKEBOMB_Level = m_owner->GetInstantVar(CInstantVar::GN_MAKEBOMB_SPELL_LEVEL);
	int MaterialMultiplyFactor = static_cast<SK_GN_MAKEBOMB*>(cpSK_GN_MAKEBOMB)->GetMultiplyFactor(GN_MAKEBOMB_Level);
	const CGenetic3rd2SkillDataMgr::BOMB_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetBombBook();
	CGenetic3rd2SkillDataMgr::BOMB_BOOK::const_iterator bookIter =
		book.find(in_ProductItemID);
	if (bookIter == book.end())
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16348, 4, timeGetTime());
		return;
	}
	const CGenetic3rd2SkillDataMgrStuff::lcBombRecipe& recipe = bookIter->second;
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
	{
		IVItItem* item = SearchItemByID(0, (ITEMID)matIter->m_ID);
		if (item == NULL || item->GetCount() < matIter->m_Cnt * MaterialMultiplyFactor)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16358, 4, timeGetTime());
			return;
		}
	}

	int myLuk = 0;
	int myJobLevel = 0;
	int myDex = 0;
	m_owner->GetParameterValue(VAR_LUK, myLuk);
	m_owner->GetParameterValue(VAR_JOBLEVEL, myJobLevel);
	m_owner->GetParameterValue(VAR_DEX, myDex);
	int power = (int)(myJobLevel * 0.25 + myLuk * 0.5 + myDex / 3.0);
	int rnd = GetServerRandom(30, 150) + recipe.m_DifficultFactor;
	int ProductMultiplyFactor = 0;
	if (GN_MAKEBOMB_Level == 1)
	{
		ProductMultiplyFactor = (power >= rnd);
	}
	else if (GN_MAKEBOMB_Level >= 2)
	{
		int diff = power - rnd;
		if (diff >= 30)
			ProductMultiplyFactor = GetServerRandom(10, 12);
		else if (diff >= 10)
			ProductMultiplyFactor = 10;
		else if (diff >= -10)
			ProductMultiplyFactor = 8;
		else if (diff >= -30)
			ProductMultiplyFactor = 5;
	}

	const CGenetic3rd2SkillDataMgrStuff::lcItem& product = recipe.m_Product;
	if (ProductMultiplyFactor > 0)
	{
		const int productWeight = g_itpMgr.GetItemWeight(product.m_ID) * product.m_Cnt * ProductMultiplyFactor;
		if (GetBodyItemWeightByPercent() < 90 && m_owner->GetBodyMaxItemWeight() > productWeight + GetBodyItemWeight())
		{
			if (m_owner->GetBodyMaxItemSize() <= m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + 1)
			{
				SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MAKEBOMB, MSI_SKILL_INVENTORY_KINDCNT_OVER);
				return;
			}
		}
		else
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MAKEBOMB, MSI_SKILL_INVENTORY_WEIGHT_OVER);
			return;
		}
	}
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
		m_owner->ConsumeItem((ITEMID)matIter->m_ID, matIter->m_Cnt * MaterialMultiplyFactor, NULL, 0);

	if (ProductMultiplyFactor > 0)
	{
		m_owner->OnAddItem(product.m_ID, 0, product.m_Cnt * ProductMultiplyFactor, 0, false, 2);
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MAKEBOMB, MSI_SKILL_SUCCESS);
	}
	else
	{
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_MAKEBOMB, MSI_SKILL_FAIL_MATERIAL_DESTROY);
	}
}

// OFFSET: 0x004F4F1F
// FUNCTION: fn_05552
void CPCItemInventoryMgr::GN_S_PHARMACY_operation(int in_ProductItemID)
{
	static CSkillTypeInfo* cpSK_GN_S_PHARMACY = g_skillTypeInfoMgr.SearchSkillTypeInfo(SKID_GN_S_PHARMACY);

	int GN_S_PHARMACY_Level = m_owner->GetInstantVar(CInstantVar::GN_S_PHARMACY_SPELL_LEVEL);
	const CGenetic3rd2SkillDataMgr::PHARMACY_BOOK& book = InstanceCGenetic3rd2SkillDataMgr()->GetPharmacyBook();
	CGenetic3rd2SkillDataMgr::PHARMACY_BOOK::const_iterator bookIter = book.find(in_ProductItemID);
	if (bookIter == book.end())
	{
		m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16456, 4, timeGetTime());
		return;
	}
	const CGenetic3rd2SkillDataMgrStuff::lcPharmacyRecipe& recipe = bookIter->second;
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
	{
		IVItItem* item = SearchItemByID(0, (ITEMID)matIter->m_ID);
		if (item == NULL || item->GetCount() < matIter->m_Cnt)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 16466, 4, timeGetTime());
			return;
		}
	}

	int myLevel = 0;
	int myJobLevel = 0;
	int myDex = 0;
	int myInt = 0;
	int myLuk = 0;
	m_owner->GetParameterValue(VAR_INT, myInt);
	m_owner->GetParameterValue(VAR_LUK, myLuk);
	m_owner->GetParameterValue(VAR_DEX, myDex);
	m_owner->GetParameterValue(VAR_CLEVEL, myLevel);
	m_owner->GetParameterValue(VAR_JOBLEVEL, myJobLevel);
	int lvlLearningPotion = m_owner->GetSkillLevel(SKID_AM_LEARNINGPOTION, 0);
	int lvlFullProtection = m_owner->GetSkillLevel(SKID_CR_FULLPROTECTION, 0);
	const int randBase = GetServerRandom(30, 150);
	const int randProtection = GetServerRandom(6, 10);
	const int learning = (lvlLearningPotion - 20) * 5;
	int rand_instruct = learning + randBase + randProtection * lvlFullProtection + myDex / 2 + myLuk + myInt + myJobLevel + myLevel;
	const int manufactureFactor = static_cast<SK_GN_S_PHARMACY*>(cpSK_GN_S_PHARMACY)->GetStandardManufactureFactor(GN_S_PHARMACY_Level);
	const int standardFactor = recipe.m_DifficultFactor + manufactureFactor;
	int ProductCnt = static_cast<SK_GN_S_PHARMACY*>(cpSK_GN_S_PHARMACY)->GetProductCnt(GN_S_PHARMACY_Level);
	rand_instruct -= standardFactor;
	if (rand_instruct < 400)
	{
		if (rand_instruct >= 300)
			ProductCnt -= 3;
		else if (rand_instruct >= 100)
			ProductCnt -= 4;
		else if (rand_instruct >= 1)
			ProductCnt -= 5;
		else
			ProductCnt -= 6;
	}

	if (ProductCnt > 0)
	{
		const int productWeight = (short)g_itpMgr.GetItemWeight((ITEMID)recipe.m_Product.m_ID) * ProductCnt;
		if (GetBodyItemWeightByPercent() < 90 && m_owner->GetBodyMaxItemWeight() > productWeight + GetBodyItemWeight())
		{
			if (m_owner->GetBodyMaxItemSize() <= m_exchangeItem.GetSize() + m_equipedItem.GetSize() + m_bodyItem.GetSize() + 1)
			{
				SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_S_PHARMACY, MSI_SKILL_INVENTORY_KINDCNT_OVER);
				return;
			}
		}
		else
		{
			SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_S_PHARMACY, MSI_SKILL_INVENTORY_WEIGHT_OVER);
			return;
		}
	}
	for (std::vector<CGenetic3rd2SkillDataMgrStuff::lcItem>::const_iterator matIter = recipe.m_Materials.begin();
		matIter != recipe.m_Materials.end(); ++matIter)
		m_owner->ConsumeItem((ITEMID)matIter->m_ID, matIter->m_Cnt, NULL, 0);

	if (ProductCnt > 0)
	{
		m_owner->OnAddItem(recipe.m_Product.m_ID, 0, ProductCnt, 0, false, 2);
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_S_PHARMACY, MSI_SKILL_SUCCESS);
	}
	else
	{
		SendPacket_ZC_MSG_SKILL(m_owner, SKID_GN_S_PHARMACY, MSI_SKILL_FAIL_MATERIAL_DESTROY);
	}
}

// OFFSET: 0x004F5FDF
// FUNCTION: fn_05599
bool CPCItemInventoryMgr::IsHaveBodyItem(ITEMID in_ITID, bool in_bIdentified)
{
	return m_bodyItem.SearchItemByID(in_ITID, in_bIdentified) != NULL ? true : false;
}

// OFFSET: 0x004F5E51
// FUNCTION: fn_05594
bool CPCItemInventoryMgr::IsBodyItemEmpty()
{
	return m_exchangeItem.GetSize() + m_equipedItem.GetSize() + m_bodyItem.GetSize() == 0;
}

// OFFSET: 0x004F5631
// FUNCTION: fn_05570
short CPCItemInventoryMgr::GetEquipeditemLocation(short in_Index)
{
	IVItItem* item = m_equipedItem.SearchItemByIndex(in_Index);
	if (item == NULL)
		return 0;
	short loc = 0;
	{
		switch ((WEARLOCATION)m_equipedItem.GetLocation(item))
		{
		case LOCATION_HEAD:
			loc = 1;
			break;
		case LOCATION_RARM:
			loc = 4;
			break;
		case LOCATION_ROBE:
			loc = 5;
			break;
		case LOCATION_ACCESSORY1:
			loc = 7;
			break;
		case LOCATION_BODY:
			loc = 2;
			break;
		case LOCATION_LARM:
			loc = 3;
			break;
		case LOCATION_SHOES:
			loc = 6;
			break;
		case LOCATION_ACCESSORY2:
			loc = 8;
			break;
		case LOCATION_HEAD2:
			loc = 10;
			break;
		case LOCATION_HEAD3:
			loc = 11;
			break;
		case LOCATION_COSTUME_HEAD2: loc = 0x14; break;
		case LOCATION_COSTUME_HEAD3: loc = 0x15; break;
		case LOCATION_COSTUME_HEAD: loc = 0x16; break;
		case LOCATION_COSTUME_ROBE: loc = 0x17; break;
		case LOCATION_ARMOR_SHADOW: loc = 0x1e; break;
		case LOCATION_WEAPON_SHADOW: loc = 0x1f; break;
		case LOCATION_SHIELD_SHADOW: loc = 0x20; break;
		case LOCATION_SHOES_SHADOW: loc = 0x21; break;
		case LOCATION_R_ACCESSORY_SHADOW: loc = 0x22; break;
		case LOCATION_L_ACCESSORY_SHADOW: loc = 0x23; break;
		}
	}
	return loc;
}

// OFFSET: 0x004F627A
// FUNCTION: fn_05603
bool CPCItemInventoryMgr::IsPossibleTradeItem(ITEMID in_ITID)
{
	return g_BuyingStoreItemList.IsPossibleTradeItem(in_ITID);
}

#pragma pack(push, 1)
// the use item answer (ZC_USE_ITEM_ACK, base build PDB layout)
struct P6_PACKET_ZC_USE_ITEM_ACK
{
	short PacketType;
	unsigned short index;
	ITEMID id;  // the base never sets it
	unsigned long AID;
	short count;
	bool result;
};
#pragma pack(pop)

// ASB7 0x4f9f1e, name ours: gives the content of a package item the player doesn't have (the script command
// ConsumePackageItem). 0: given, 1: no places, 2: too heavy, 3: refused by IsUnPackItem
// OFFSET: 0x004F9F1E
// FUNCTION: fn_05634
int CPCItemInventoryMgr::ConsumePackageItem(int ITID, int type, unsigned long)
{
	if (m_owner->GetBodyMaxItemSize() < NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetMaxItem(ITID) + m_equipedItem.GetSize()
		+ m_exchangeItem.GetSize() + m_bodyItem.GetSize())
	{
		NotifyAckAddItemToBody(PICKUP_OVERCOUNT, NULL);
		return 1;
	}
	if (m_owner->GetBodyMaxItemWeight() < NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetMaxWeight(ITID) + GetBodyItemWeight())
	{
		NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
		return 2;
	}
	int AddItemType = (type == 0x12) ? 9 : 8;
	NEO_PACKAGEITEM::CPseudoRandom random = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetRandom();
	{
		std::vector<NEO_PACKAGEITEM::ProvideItem> list = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->UnPack_PackageItem(ITID, random);
		if (IsUnPackItem(list))
		{
			for (std::vector<NEO_PACKAGEITEM::ProvideItem>::iterator it = list.begin(); it != list.end(); ++it)
			{
				IVItItem* item = m_owner->OnAddItem(it->ITID, AddItemType, it->Cnt, it->HireHour, it->bGUID || it->HireHour, 2);
				if (item != NULL && it->bBroadcasting)
				{
					CVarLenPacketPtr<PACKET_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN, 0x18> packet;
					packet->PacketType = HEADER_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN;
					packet->type = 0;
					packet->ITID = it->ITID;
					const bool isMask = CGVar::GetObj()->m_bIsMaskPlayerNameBSI;
					std::vector<char> charmarkname =
						GetMarkingName(m_owner->m_characterInfo.characterName, isMask);
					unsigned char charmarknamelength = (unsigned char)charmarkname.size();
					packet.add(&charmarknamelength, 1);
					packet.add((unsigned char*)&charmarkname[0], charmarknamelength);
					int BoxItemID = ITID;
					unsigned char BoxItemIDLength = sizeof(BoxItemID);
					packet.add(&BoxItemIDLength, 1);
					packet.add((unsigned char*)&BoxItemID, sizeof(BoxItemID));
					packet->PacketLength = (short)packet.size();
					C2InterServerClient::GetObj()->Send(packet->PacketLength, packet);
				}
				NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->UpdatePackageItem(ITID, list);
				NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->SetRandom(random);
			}
			return 0;
		}
		else
		{
			goto fail_unpack;
		}
	}
fail_unpack:
	return 3;
}

// OFFSET: 0x004FE71E
// FUNCTION: fn_05657
void CPCItemInventoryMgr::OnUsePackageItem(int index, int ITID, int type, unsigned long AID, IVItItem* const pitem)
{
	if (pitem == NULL)
		return;

	P6_PACKET_ZC_USE_ITEM_ACK outpacket;
	outpacket.PacketType = HEADER_ZC_USE_ITEM_ACK2;
	outpacket.index = (unsigned short)index;
	outpacket.AID = AID;
	outpacket.count = pitem->GetCount();
	outpacket.result = false;

	CPCEquipedItemIV& equipedItem = m_equipedItem;
	CPCBodyItemIV& bodyItem = m_bodyItem;
	const int MaxSize = m_owner->GetBodyMaxItemSize();
	int count = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetMaxItem(ITID);
	count += equipedItem.GetSize();
	count += m_exchangeItem.GetSize();
	if (MaxSize < count + bodyItem.GetSize())
	{
		NotifyAckAddItemToBody(PICKUP_OVERCOUNT, NULL);
		m_owner->Send(sizeof(outpacket), (const char*)&outpacket);
		return;
	}
	if (m_owner->GetBodyMaxItemWeight() < NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetMaxWeight(ITID) + GetBodyItemWeight())
	{
		NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
		m_owner->Send(sizeof(outpacket), (const char*)&outpacket);
		return;
	}

	int AddItemType = (type == 0x12) ? 9 : 8;
	// m_Random2 (+0x0 of the singleton, private): the generator is advanced on a copy and stored back at the end
	NEO_PACKAGEITEM::CPseudoRandom random = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->GetRandom();
	std::vector<NEO_PACKAGEITEM::ProvideItem> list = NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->UnPack_PackageItem(ITID, random);
	if (IsUnPackItem(list) && m_bodyItem.Delete((short)index, 1) != 0)
	{
		outpacket.count--;
		outpacket.result = true;
		for (std::vector<NEO_PACKAGEITEM::ProvideItem>::iterator it = list.begin(); it != list.end(); ++it)
		{
			bool bUID = (it->bGUID != false || it->HireHour != 0);
			IVItItem* item = m_owner->OnAddItem(it->ITID, AddItemType, it->Cnt, it->HireHour, bUID, 2);  // hours
			if (item != NULL && it->bBroadcasting)
			{
				CVarLenPacketPtr<PACKET_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN, 0x18> packet;
				packet->PacketType = HEADER_ZI_BROADCASTING_SPECIAL_ITEM_OBTAIN;
				packet->type = 0;
				packet->ITID = (ITEMID)it->ITID;
				bool isMask = CGVar::GetObj()->m_bIsMaskPlayerNameBSI;
				std::vector<char> charmarkname = GetMarkingName(m_owner->m_characterInfo.characterName, isMask);
				unsigned char charmarknamelength = (unsigned char)charmarkname.size();
				packet.add(&charmarknamelength, 1);
				packet.add((unsigned char*)&charmarkname[0], charmarknamelength);
				int BoxItemID = (ITEMID)ITID;
				unsigned char BoxItemIDLength = sizeof(ITEMID);
				packet.add(&BoxItemIDLength, 1);
				packet.add((unsigned char*)&BoxItemID, sizeof(ITEMID));
				packet->PacketLength = (short)packet.size();
				C2InterServerClient::GetObj()->Send(packet->PacketLength, packet);
			}
		}
		NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->UpdatePackageItem((ITEMID)ITID, list);
		NEO_PACKAGEITEM::CActualNeoPackageItem::GetObj()->SetRandom(random);
		AEGIS_ADDITEMLOG(2, m_owner, NULL, pitem, 0, 1, 0, "", 0);
	}
	m_owner->Send(sizeof(outpacket), (const char*)&outpacket);
}

// OFFSET: 0x004F6311
// FUNCTION: fn_05607
bool CPCItemInventoryMgr::IsUnPackItem(const std::vector<NEO_PACKAGEITEM::ProvideItem>& in_list)
{
	int weight = 0;
	for (std::vector<NEO_PACKAGEITEM::ProvideItem>::const_iterator it = in_list.begin(); it != in_list.end(); ++it)
		weight += (short)g_itpMgr.GetItemWeight((ITEMID)it->ITID) * it->Cnt;
	if (m_owner->GetBodyMaxItemWeight() < GetBodyItemWeight() + weight)
	{
		NotifyAckAddItemToBody(PICKUP_OVERWEIGHT, NULL);
		return false;
	}

	{
		int KindCnt = 0;
		std::map<int, int> SumCnt;
		for (std::vector<NEO_PACKAGEITEM::ProvideItem>::const_iterator it = in_list.begin(); it != in_list.end(); ++it)
		{
			if (it->bGUID != false || it->HireHour != 0)
			{
				KindCnt++;
				continue;
			}
			IVItItem* item = m_bodyItem.SearchItem((ITEMID)it->ITID, 0, 0);
			if (item == NULL)
			{
				KindCnt++;
				continue;
			}
			unsigned long itemType = item->GetType();
			if (itemType != 1 && itemType != 2)
			{
				KindCnt++;
				continue;
			}
			const short count = item->GetCount();
			if ((unsigned int)(SumCnt[it->ITID] + count + it->Cnt) > 30000)
			{
				NotifyAckAddItemToBody(PICKUP_OVERCOUNT_ONEITEM, NULL);
				return false;
			}
			SumCnt[it->ITID] += it->Cnt;
		}
		if (m_owner->GetBodyMaxItemSize() < m_equipedItem.GetSize() + m_exchangeItem.GetSize() + m_bodyItem.GetSize() + KindCnt)
		{
			NotifyAckAddItemToBody(PICKUP_OVERCOUNT, NULL);
			return false;
		}
	}
	for (std::vector<NEO_PACKAGEITEM::ProvideItem>::const_iterator it = in_list.begin(); it != in_list.end(); ++it)

	{
		if (!CPCPreventDuplicateUseItemMgr::GetObj()->IsPossible(m_owner, it->ITID))
		{
			m_owner->SendZCMsg(0xaf3);
			return false;
		}
	}
	{
		std::map<int, int> SumCnt;
		for (std::vector<NEO_PACKAGEITEM::ProvideItem>::const_iterator it = in_list.begin(); it != in_list.end(); ++it)
		{
			if (it->bGUID == false && it->HireHour == 0)
			{
				int runeItemMaxCount = g_runeItemInfo.GetRuneItemMaxCount(it->ITID);
				if (runeItemMaxCount != 0)
				{
					int runecount = 0;
				GetJustBodyItemCount((ITEMID)it->ITID, runecount);
				if (it->Cnt + SumCnt[it->ITID] + runecount > runeItemMaxCount)
					{
						NotifyAckAddItemToBody(PICKUP_MAXCOUNT_LIMIT, NULL);
						return false;
					}
					SumCnt[it->ITID] += it->Cnt;
				}
			}
		}
	}
	return true;
}

// the buying store (CPCBuyingStore m_BuyingStore, +0x2e4: its entry in the search store list SSI is type 1)
#pragma pack(push, 1)
struct PRODUCTINFO_IN_BUYING_STORE
{
	ITEMID ITID;
	short count;
	int price;
};

// CZ_REQ_OPEN_BUYING_STORE: the items follow the name
struct PACKET_CZ_REQ_OPEN_BUYING_STORE
{
	short PacketType;
	short PacketLength;
	unsigned long limitZeny;
	unsigned char isPublic;
	char storeName[80];
	PRODUCTINFO_IN_BUYING_STORE product[5];
};

struct P6_PACKET_ZC_BUYING_STORE_BOUGHT  // 0x9e6, name ours
{
	short PacketType;
	ITEMID ITID;
	short count;
	int zeny;  // without the tax
	int limitZeny;
	unsigned long sellerGID;
	int time;
};
// an item of CZ_REQ_TRADE_BUYING_STORE (12 bytes of header: the type and length, the store owner's AID and the store ID)
struct P6_TRADE_BUYING_STORE_ITEM
{
	short index;
	ITEMID ITID;
	short count;
};

struct P6_PACKET_ZC_FAILED_OPEN_BUYING_STORE_TO_BUYER
{
	short PacketType;
	short result;
	int weight;
};

struct P6_PACKET_ZC_FAILED_TRADE_BUYING_STORE_TO_SELLER
{
	short PacketType;
	short result;
	ITEMID ITID;
};

struct P6_PACKET_ZC_FAILED_TRADE_BUYING_STORE_TO_BUYER
{
	short PacketType;
	short result;
};

struct P6_PACKET_ZC_MYITEMLIST_BUYING_STORE
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	int limitMoney;
};

struct P6_PACKET_ZC_ACK_ITEMLIST_BUYING_STORE
{
	short PacketType;
	short PacketLength;
	unsigned long AID;
	unsigned long storeID;
	int limitMoney;
};

struct P6_PACKET_ZC_BUYING_STORE_ENTRY
{
	short PacketType;
	unsigned long AID;
	char storeName[80];
};

struct P6_PACKET_ZC_DISAPPEAR_BUYING_STORE_ENTRY
{
	short PacketType;
	unsigned long AID;
};

struct P6_PACKET_ZC_UPDATE_ITEM_FROM_BUYING_STORE
{
	short PacketType;
	ITEMID ITID;
	short count;
	int limitMoney;
};

struct P6_PACKET_ZC_ITEM_DELETE_BUYING_STORE
{
	short PacketType;
	short index;
	short count;
	int price;
};
#pragma pack(pop)

extern CItemLog g_itemLog;
  // ItemLog.cpp

static __forceinline void P6_SendMsgPacket(unsigned long in_AID, const void* in_pPacket, int in_Len)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_AID, CM_SEND_PACKET, in_Len, (int)in_pPacket, 0, MSGpar::CVar());
}

static __forceinline void P6_SendMsgOwner(CPC* in_owner, const void* in_pPacket, int in_Len)
{
	CCharacterMgr::GetObj()->SendMsg(NULL, in_owner->GetAccountID(), CM_SEND_PACKET, in_Len, (int)in_pPacket, 0, MSGpar::CVar());
}

// OFFSET: 0x004FF035
// FUNCTION: fn_05659
void CPCItemInventoryMgr::OpenBuyingStore(const PACKET_CZ_REQ_OPEN_BUYING_STORE* pPacketInfo,
	std::vector<const PRODUCTINFO_IN_BUYING_STORE*>& vList)
{
	for (std::vector<const PRODUCTINFO_IN_BUYING_STORE*>::iterator store_it = vList.begin(); store_it != vList.end();
		++store_it)
	{
		const PRODUCTINFO_IN_BUYING_STORE* product = *store_it;
		if (!m_BuyingStore.SetItem(product->ITID, product->price, product->count,
				(unsigned char)g_itpMgr.GetInventoryItemType(product->ITID)))
		{
			m_BuyingStore.Reset();
			m_owner->m_lockCounter--;
			m_owner->ResetEffective(EFST_STOP, 0);
			SendFailedOpenBuyingStore(1, 0);
			return;
		}
	}

	m_BuyingStore.CreateStore(pPacketInfo->storeName, pPacketInfo->limitZeny);
	for (CPCBuyingStore::vITEMLIST::const_iterator it = m_BuyingStore.List_begin(); it != m_BuyingStore.List_end();)
	{
		CITP* itp = g_itpMgr.GetITP(it->ITID);
		if (itp == NULL)
			continue;
		STORE_SEARCH2::CData in_NewData;
		{
			STORE_SEARCH2::CData* data = &in_NewData;
			data->AID = m_owner->GetAccountID();
			data->StoreName.assign(pPacketInfo->storeName);
			data->price = it->price;
			data->ITID = it->ITID;
			data->ItemType = (unsigned char)itp->GetType();
			data->count = it->count;
			data->x = (short)m_owner->m_pathInfo.m_moveInfo.xPos;
			data->y = (short)m_owner->m_pathInfo.m_moveInfo.yPos;
			data->SSI_ID = m_BuyingStore.GetSSI_ID(it->ITID);
			STORE_SEARCH2::CStoreSearchMgr2::GetObj()->InsertBuyingStore(m_owner->GetMapID(), in_NewData);
			++it; // only here in base: an unknown item or a failed new repeats the same entry
		}
	}
	SendMyItemListBuyingStore();
	MutiCast_NotifyBuyingStoreEntry();
}

// OFFSET: 0x005035D4
// FUNCTION: fn_05700
void CPCItemInventoryMgr::SendMyItemListBuyingStore()
{
	P6_PACKET_ZC_MYITEMLIST_BUYING_STORE outpacket = { 0 };
	outpacket.PacketType = HEADER_ZC_MYITEMLIST_BUYING_STORE;
	outpacket.AID = m_owner->GetAccountID();
	outpacket.limitMoney = m_BuyingStore.GetLimitMoney();
	int cnt = m_BuyingStore.GetListSize();
	outpacket.PacketLength = (short)(cnt * sizeof(BUYING_STORE_ITEMLIST) + sizeof(outpacket));
	P6_SendMsgOwner(m_owner, &outpacket, sizeof(outpacket));
	P6_SendMsgOwner(m_owner, &*m_BuyingStore.List_begin(), cnt * sizeof(BUYING_STORE_ITEMLIST));
}

// OFFSET: 0x004F8A3D
// FUNCTION: fn_05618
void CPCItemInventoryMgr::NotifyItemInfoInBuyingStore(unsigned long reciveAID)
{
	if (!m_BuyingStore.IsStoreOpen())
	{
		SendFailedOpenBuyingStore(9, 0);
		return;
	}
	P6_PACKET_ZC_ACK_ITEMLIST_BUYING_STORE packet = { 0 };
	packet.PacketType = HEADER_ZC_ACK_ITEMLIST_BUYING_STORE;
	packet.AID = m_owner->GetAccountID();
	packet.storeID = m_BuyingStore.GetID();
	packet.limitMoney = m_BuyingStore.GetLimitMoney();
	int cnt = m_BuyingStore.GetListSize();
	packet.PacketLength = (short)(cnt * sizeof(BUYING_STORE_ITEMLIST) + sizeof(packet));
	P6_SendMsgPacket(reciveAID, &packet, sizeof(packet));
	CCharacterMgr::GetObj()->SendMsg(NULL, reciveAID, CM_SEND_PACKET, cnt * sizeof(BUYING_STORE_ITEMLIST),
		(int)&*m_BuyingStore.List_begin(), 0, MSGpar::CVar());
}

// OFFSET: 0x005033EE
// FUNCTION: fn_05698
void CPCItemInventoryMgr::SendFailedOpenBuyingStore(int result, int weight)
{
	P6_PACKET_ZC_FAILED_OPEN_BUYING_STORE_TO_BUYER packet = {0};
	packet.PacketType = HEADER_ZC_FAILED_OPEN_BUYING_STORE_TO_BUYER;
	packet.result = (short)result;
	packet.weight = weight;
	P6_SendMsgOwner(m_owner, &packet, sizeof(packet));
}

// OFFSET: 0x005038BC
// FUNCTION: fn_05705
void CPCItemInventoryMgr::SendtoSeller_FailedTradeBuyingStore(int result, ITEMID ITID)
{
	P6_PACKET_ZC_FAILED_TRADE_BUYING_STORE_TO_SELLER packet = {0};
	packet.PacketType = HEADER_ZC_FAILED_TRADE_BUYING_STORE_TO_SELLER;
	packet.result = (short)result;
	packet.ITID = ITID;
	P6_SendMsgOwner(m_owner, &packet, sizeof(packet));
}

// OFFSET: 0x0050387A
// FUNCTION: fn_05704
void CPCItemInventoryMgr::SendtoBuyer_FailedTradeBuyingStore(int result)
{
	P6_PACKET_ZC_FAILED_TRADE_BUYING_STORE_TO_BUYER packet = {0};
	packet.PacketType = HEADER_ZC_FAILED_TRADE_BUYING_STORE_TO_BUYER;
	packet.result = (short)result;
	P6_SendMsgOwner(m_owner, &packet, sizeof(packet));
}

// inline in the base build (the 2010 PDB has its name)

// OFFSET: 0x004F38FD
// FUNCTION: fn_05532
void CPCItemInventoryMgr::CloseBuyingStore()
{
	if (m_BuyingStore.IsStoreOpen())
	{
		m_owner->m_lockCounter--;
		m_owner->ResetEffective(EFST_STOP, 0);
		m_BuyingStore.Reset();
		NotifyDisappearBuyingStoreEntry();
		CPC* pc = m_owner;
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteBuyingStore(pc->GetMapID(),
			pc->GetAccountID());
	}
}

// OFFSET: 0x004F2DBA
// FUNCTION: fn_05523
void CPCItemInventoryMgr::CancelBuyingStore()
{
	if (m_BuyingStore.IsStoreOpen())
	{
		m_BuyingStore.Reset();
		NotifyDisappearBuyingStoreEntry();
		m_owner->ResetEffective(EFST_STOP, 0);
		CPC* pc = m_owner;
		STORE_SEARCH2::CStoreSearchMgr2::GetObj()->DeleteBuyingStore(pc->GetMapID(),
			pc->GetAccountID());
	}
}

// OFFSET: 0x004F809E
// FUNCTION: fn_05610
void CPCItemInventoryMgr::MutiCast_NotifyBuyingStoreEntry()
{
	P6_PACKET_ZC_BUYING_STORE_ENTRY outpacket;
	memset(&outpacket.AID, 0, sizeof(outpacket.AID) + sizeof(outpacket.storeName));
	outpacket.PacketType = HEADER_ZC_BUYING_STORE_ENTRY;
	outpacket.AID = m_owner->GetAccountID();
	memcpy_s(outpacket.storeName, sizeof(outpacket.storeName), m_BuyingStore.GetStoreName(), sizeof(outpacket.storeName));
	m_owner->MultiCast((char*)&outpacket, sizeof(outpacket));
}

// OFFSET: 0x004F852D
// FUNCTION: fn_05616
void CPCItemInventoryMgr::NotifyDisappearBuyingStoreEntry()
{
	P6_PACKET_ZC_DISAPPEAR_BUYING_STORE_ENTRY outpacket = { 0 };
	outpacket.PacketType = HEADER_ZC_DISAPPEAR_BUYING_STORE_ENTRY;
	outpacket.AID = m_owner->GetAccountID();
	m_owner->MultiCast((char*)&outpacket, sizeof(outpacket));
}

// OFFSET: 0x004F8450
// FUNCTION: fn_05614
void CPCItemInventoryMgr::NotifyByingStoreEntry(unsigned long AID)
{
	P6_PACKET_ZC_BUYING_STORE_ENTRY outpacket;
	memset(&outpacket.AID, 0, sizeof(outpacket.AID) + sizeof(outpacket.storeName));
	outpacket.PacketType = HEADER_ZC_BUYING_STORE_ENTRY;
	outpacket.AID = m_owner->GetAccountID();
	memcpy_s(outpacket.storeName, sizeof(outpacket.storeName), m_BuyingStore.GetStoreName(), sizeof(outpacket.storeName));
	P6_SendMsgPacket(AID, &outpacket, sizeof(outpacket));
}

// OFFSET: 0x00502183
// FUNCTION: fn_05687
void CPCItemInventoryMgr::ReqTradeBuyingStore(const char* pData, int len)
{
	// the buyer (the store's owner), his store ID and the items the seller (this) offers him, after a 12 bytes header
	CPC* pStorePC = static_cast<CPC*>(CCharacterMgr::GetObj()->FindCharacter(*(unsigned long*)(pData + 4), 0));
	if (pStorePC == NULL || !pStorePC->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen()
		|| *(unsigned long*)(pData + 8) != pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetID())
	{
		SendtoSeller_FailedTradeBuyingStore(5, 0);
		return;
	}
	const P6_TRADE_BUYING_STORE_ITEM* pItems = (const P6_TRADE_BUYING_STORE_ITEM*)(pData + 12);
	int cnt = (len - 12) / (int)sizeof(P6_TRADE_BUYING_STORE_ITEM);
	if (0 >= cnt || cnt > pStorePC->m_MaxItemCnt_BuyingStore)
	{
		SendtoSeller_FailedTradeBuyingStore(5, 0);
		return;
	}

	__int64 nTotalPay2 = 0;
	for (int i = 0; i < cnt; i++)
	{
		const P6_TRADE_BUYING_STORE_ITEM* pItem = &pItems[i];
		if (pItem == NULL)
			return;
		if (!IsPossibleTradeItem(pItem->ITID))
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x455c, 4, timeGetTime());
			return;
		}
		const __int64 pay = pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetPrice(pItem->ITID);
		if (pay <= 0)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4563, 4, timeGetTime());
			return;
		}
		const __int64 nPay = pItem->count * pay;
		const __int64 nPayTax = CStoreAssistantTax()(pay) * pItem->count;
		nTotalPay2 += nPay + nPayTax;
	}
	if (nTotalPay2 > (__int64)pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetLimitMoney() || nTotalPay2 > (__int64)pStorePC->m_characterInfo.money)
	{
		SendtoSeller_FailedTradeBuyingStore(7, 0);
		return;
	}

	__int64 nTotalPayment2 = 0;
	__int64 nTotalTax = 0;
	for (int i = 0; i < cnt; i++)
	{
		const P6_TRADE_BUYING_STORE_ITEM* pItem = &pItems[i];
		if (pItem == NULL)
			return;
		IVItItem* item = SearchItem(0, pItem->index);
		if (item == NULL || 0 >= item->GetCount() || item->GetID() != pItem->ITID || item->GetCount() < pItem->count)
		{
			m_owner->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventorymgr.cpp", 0x4591, 4, timeGetTime());
			return;
		}
		if (IsSwapEquipItem(pItem->index, true))
			return;
		const std::pair<int, short> store_iteminfo = pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetPriceAndCnt(pItem->ITID);
		const __int64 StorePC_price = store_iteminfo.first;
		const short StorePC_count = store_iteminfo.second;
		const unsigned long SSI_ID = pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetSSI_ID(pItem->ITID);
		if ((StorePC_price == -1 && StorePC_count == -1) || pItem->count > StorePC_count)
		{
			SendtoSeller_FailedTradeBuyingStore(6, pItem->ITID);
			continue;
		}
		const __int64 nPayment2 = pItem->count * StorePC_price;
		const __int64 nTax = CStoreAssistantTax()(StorePC_price) * pItem->count;
		const __int64 nPayWithTax = nPayment2 + nTax;
		if ((__int64)pStorePC->m_characterInfo.money < nPayWithTax
			|| (__int64)m_owner->m_characterInfo.money + nPayment2 > 0x7fffffff
			|| (__int64)pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetLimitMoney() < nPayWithTax)
		{
			SendtoSeller_FailedTradeBuyingStore(5, 0);
			return;
		}
		const short itemIndex = item->GetIndex();
		CARItemPtr RemoveItem = Remove(0, item->GetIndex(), pItem->count);
		if (RemoveItem.get() != NULL)
		{
			if (pStorePC->m_pcitemInventoryMgr.Add(RemoveItem, 0, 0, 1, 0) != NULL)
			{
				RemoveItem->m_isFavorite = false;
				m_owner->AddMoney((int)nPayment2);
				pStorePC->DeleteMoney((int)nPayWithTax);
				pStorePC->m_pcitemInventoryMgr.RefreshItemWeight();
				RefreshItemWeight();
				pStorePC->m_pcitemInventoryMgr.m_BuyingStore.SubItmeCount(pItem->ITID, pItem->count);
				pStorePC->m_pcitemInventoryMgr.m_BuyingStore.SubLimitMoney((int)nPayWithTax);
				nTotalPayment2 += nPayment2;
				nTotalTax += nTax;

				P6_PACKET_ZC_BUYING_STORE_BOUGHT bought = { 0 };
				bought.PacketType = 0x9e6;
				bought.ITID = pItem->ITID;
				bought.count = pItem->count;
				bought.zeny = (int)nPayment2;
				bought.limitZeny = pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetLimitMoney() <= 0 ? 0 : pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetLimitMoney();
				bought.sellerGID = m_owner->GetCharacterID();
				bought.time = (int)time(NULL);
				pStorePC->Send(sizeof(bought), (char*)&bought);

				P6_PACKET_ZC_ITEM_DELETE_BUYING_STORE disappear_packet;
				disappear_packet.PacketType = HEADER_ZC_ITEM_DELETE_BUYING_STORE;
				disappear_packet.index = itemIndex;
				disappear_packet.count = pItem->count;
				disappear_packet.price = (int)StorePC_price;
				P6_SendMsgOwner(m_owner, &disappear_packet, sizeof(disappear_packet));

				STORE_SEARCH2::CStoreSearchMgr2::GetObj()->UpdateBuyingStore(m_owner->GetMapID(), SSI_ID,
					StorePC_count - pItem->count);
				AEGIS_ADDITEMLOG(ITEMLOG_TRADE_ITEM_BUYING_STORE, m_owner, pStorePC, RemoveItem, (int)nPayment2,
					RemoveItem->GetCount(), 0, "", 0);
				if (nTax > 0)
					AEGIS_ADDITEMLOG(ITEMLOG_STORE_TAX, m_owner, pStorePC, RemoveItem, (int)nTax, RemoveItem->GetCount(), 0, "", 0);
			}
			else
				Add(RemoveItem, 0, 0, 1, 0);
		}
	}
	AEGIS_ADDITEMLOG(ITEMLOG_TRADE_ITEM_BUYING_STORE, m_owner, pStorePC, NULL, (int)nTotalPayment2, 0, 0, "", 0);
	if (nTotalTax > 0)
		AEGIS_ADDITEMLOG(ITEMLOG_STORE_TAX, m_owner, pStorePC, NULL, (int)nTotalTax, 0, 0, "", 0);
	if (pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetListSize() <= 0)
	{
		pStorePC->m_pcitemInventoryMgr.SendtoBuyer_FailedTradeBuyingStore(4);
		pStorePC->m_pcitemInventoryMgr.CloseBuyingStore();
	}
	else if (!pStorePC->m_pcitemInventoryMgr.m_BuyingStore.IsTradeBuyingStore(pStorePC->m_characterInfo.money) || pStorePC->m_pcitemInventoryMgr.m_BuyingStore.GetLimitMoney() <= 0)
	{
		pStorePC->m_pcitemInventoryMgr.SendtoBuyer_FailedTradeBuyingStore(3);
		pStorePC->m_pcitemInventoryMgr.CloseBuyingStore();
	}
}

namespace {
// result 0: merged (the index and count of the merged item), 1: not possible, 2: more than 30000
// OFFSET: 0x00503846
// FUNCTION: fn_05703
void SendZC_ACK_MERGE_ITEM(CPC& in_pc, int in_Result, unsigned short in_itemIndex, unsigned short in_itemCount)
{
#pragma pack(push, 1)
	struct
	{
		short PacketType;
		unsigned short itemIndex;
		unsigned short itemCount;
		unsigned char result;
	} outPacket = { 0 };
#pragma pack(pop)
	outPacket.PacketType = HEADER_ZC_ACK_MERGE_ITEM;
	outPacket.result = (unsigned char)in_Result;
	outPacket.itemIndex = in_itemIndex;
	outPacket.itemCount = in_itemCount;
	in_pc.Send(sizeof(outPacket), (const char*)&outPacket);
}
}


// OFFSET: 0x00503437
// FUNCTION: fn_05699
void CPCItemInventoryMgr::SendMergeItemOpen()
{
	CPC& pc = *m_owner;
	if (pc.m_pcitemInventoryMgr.IsStoreOpen() != 0 || m_owner->m_pcitemInventoryMgr.IsMCStoreOpen() != 0
		|| m_owner->m_pcitemInventoryMgr.m_BuyingStore.IsStoreOpen() || m_owner->m_isGuildStoreOpen || m_owner->m_lockCounter > 0)
		return;
	std::vector<short> ItemIndexList = m_bodyItem.GetIsMergeItemList();
	if (ItemIndexList.empty())
	{
		m_owner->SendZCMsg(MSI_NOT_EXIST_MERGE_ITEM);
		return;
	}
	int nPacketDataSzie = (int)ItemIndexList.size() * 2;
	const int nPacketSize = nPacketDataSzie + 4;
	unsigned char* buffer = (unsigned char*)_malloca(nPacketSize);
	NMemoryHelper mHelper(buffer, nPacketSize);
	unsigned char* pZC_MERGE_ITEM_OPEN = mHelper.Get(4);
	if (nPacketDataSzie > 0)
	{
		memcpy_s(mHelper.Get(nPacketDataSzie), nPacketDataSzie, &ItemIndexList[0], nPacketDataSzie);
	}
	*(short*)pZC_MERGE_ITEM_OPEN = 0x96d;
	*(short*)(pZC_MERGE_ITEM_OPEN + 2) = (short)mHelper.GetUsedBytes();
	m_owner->Send(*(short*)(pZC_MERGE_ITEM_OPEN + 2), (const char*)pZC_MERGE_ITEM_OPEN);
	if (buffer != NULL)
		_freea(buffer);
	m_owner->m_lockCounter++;
	m_owner->m_InstantVar(CInstantVar::OPEN_MERGE_ITEM, 1);
}

// OFFSET: 0x004F65A3
// FUNCTION: fn_05608
void CPCItemInventoryMgr::MergeItem(const std::vector<short>& in_MergeItemList)
{
	IVItItem* pBeMergedItem = NULL;
	for (std::vector<short>::const_iterator iter = in_MergeItemList.begin(); iter != in_MergeItemList.end(); ++iter)
	{
		IVItItem* pitem = m_bodyItem.SearchItemByIndex(*iter);
		if (pitem == NULL)
			return;
		if (0 != pitem->GetUniqueIdentityNumV2())
		{
			pBeMergedItem = pitem;
			break;
		}
	}
	if (pBeMergedItem == NULL)
		return;
	ITEMID ITID = pBeMergedItem->GetID();
	CITP* itp = g_itpMgr.GetITP(ITID);
	if (itp == NULL)
		return;
	int ItemWeight = itp->m_weight;
	std::vector<IVItItem*> MergeItemList;
	__int64 MergeCount = 0;
	for (std::vector<short>::const_iterator iter = in_MergeItemList.begin(); iter != in_MergeItemList.end(); ++iter)
	{
		IVItItem* pitem = m_bodyItem.SearchItemByIndex(*iter);
		if (pitem == NULL)
		{
			SendZC_ACK_MERGE_ITEM(*m_owner, 1, 0, 0);
			return;
		}
		if (ITID != pitem->GetID() || g_runeItemInfo.GetRuneItemMaxCount(pitem->GetID()) > 0
			|| !(pitem->GetType() == INVENTORYITEMTYPE_NORMALITEM || pitem->GetType() == INVENTORYITEMTYPE_NORMALARROWITEM)
			|| pitem->m_hire_expire_date > 0 || g_NotDisappearAfterUsingItemList.IsPartOfItemList(pitem->GetID())
			|| 0 >= pitem->GetCount())
		{
			SendZC_ACK_MERGE_ITEM(*m_owner, 1, 0, 0);
			return;
		}
		if (pBeMergedItem->GetIndex() != pitem->GetIndex())
			MergeItemList.push_back(pitem);
		MergeCount += pitem->GetCount();
	}
	if (MergeCount > 0x7530)
	{
		SendZC_ACK_MERGE_ITEM(*m_owner, 2, 0, 0);
		return;
	}

	__int64 newUID = CUIDGenerator::GetObj()->Get();
	int totalItemCnt = 0;
	for (std::vector<IVItItem*>::iterator iter = MergeItemList.begin(); iter != MergeItemList.end(); ++iter)
	{
		IVItItem* pitem = *iter;
		short MergeItemIndex = pitem->GetIndex();
		if (m_bodyItem.Delete(MergeItemIndex) != 0)
		{
			short MergeItemCount = pitem->GetCount();
			totalItemCnt += MergeItemCount;
			CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
			CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
			if (itemLogDB != NULL)
			{
				if (itemLogDB->SetItemLog(ITEMLOG_MERGEITEM, m_owner, NULL, pitem, 0, MergeItemCount, 0, newUID, "", 0))
					CAdvancedDBLogMgr::GetObj()->Request(logWork);
			}
			m_owner->NotifyDeleteItemFromBody((unsigned short)MergeItemIndex, MergeItemCount, 0);
		}
	}
	if (totalItemCnt <= 0)
	{
		SendZC_ACK_MERGE_ITEM(*m_owner, 1, 0, 0);
		return;
	}
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_MERGEITEM, m_owner, NULL, pBeMergedItem, 0, pBeMergedItem->GetCount(), 0, newUID, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	pBeMergedItem->SetCount(pBeMergedItem->GetCount() + (short)totalItemCnt);
	m_bodyItem.PlusWeight(totalItemCnt * ItemWeight);
	RefreshItemWeight();
	{
		CLogDBWorkPtr logWork = CAdvancedDBLogMgr::GetObj()->GetWork(std::string("CItemLogDB"));
		CItemLogDB* itemLogDB = static_cast<CItemLogDB*>(logWork.get());
		if (itemLogDB != NULL)
		{
			if (itemLogDB->SetItemLog(ITEMLOG_RESULT_MERGEDITEM, m_owner, NULL, pBeMergedItem, 0, pBeMergedItem->GetCount(), 0, newUID, "", 0))
				CAdvancedDBLogMgr::GetObj()->Request(logWork);
		}
	}
	SendZC_ACK_MERGE_ITEM(*m_owner, 0, pBeMergedItem->GetIndex(), pBeMergedItem->GetCount());
}
#include "PCItemInventoryMgrNpcAsb7.inl"
#include "PCItemInventoryMgrSwapAsb7.inl"
#include "PCItemInventoryMgrMailAsb7.inl"
#include "PCItemInventoryMgrRefiningAsb7.inl"

// CZoneScript's two accessors the cut places in this unit (copies of the making lists)
// OFFSET: 0x004F580E
// FUNCTION: fn_05578
std::map<int, std::vector<extraITMInfo> > CZoneScript::GetMakingArrowItemInfo()
{
	return m_makingArrowInfo;
}
// OFFSET: 0x004F5844
// FUNCTION: fn_05579
std::map<int, std::vector<extraITMInfo> > CZoneScript::GetMakingElementalInfo()
{
	return m_makingElementalInfo;
}


// OFFSET: 0x004F2FDE
// FUNCTION: fn_05526
void CPCItemInventoryMgr::CloseRefiningUI()
{
	m_owner->ResetEffective(EFST_OPEN_REFINING_UI, 0);
	m_owner->m_openWindows &= ~CPC::OPENWINDOW_REFINING;
}
#include "PCStore.h"

// ASB6 0x652889, 0x6528b3, 0x6528ba
CPCStore::CPCStore() : m_isTakeOnly(false)
{
}

CPCStore::~CPCStore()
{
}

#include "TimeEventNotifyAsb6.inl"  // its one event is the arrow check
