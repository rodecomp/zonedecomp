// CPCItemInventory: a character's item list. Stackable items (normal, arrow, quest; normal items unless apparel or
// cash point items) merge into an item already there with the same ITID, maker and unique number; others become a
// new item from the owner's factory. The binary formats are the ZC_*_ITEMLIST3 packets' items.
#include "AegisChanges.h"
#include "stdafx.h"
#include <winsock2.h>
#include "PCItemInventory.h"
#include <string.h>
#include "IVItItem.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "PC.h"
#include "MapRes.h"
#include "PCItemInventoryMgr.h"
#include "UIDGenerator.h"
#include "NCriticalErrorLog.h"

#define g_characterMgr (*CCharacterMgr::GetObj())

extern CITPMgr g_itpMgr;

#pragma pack(push, 1)
struct PACKET_ZC_NORMAL_ITEMLIST3
{
	short PacketType;
	short Length;

	struct ITEM
	{
		short index;
		ITEMID ITID;
		unsigned char type;
		bool IsIdentified;
		short count;
		unsigned short WearState;
		EQUIPSLOTINFO slot;
		long HireExpireDate;
	};
};

struct EQUIPMENTITEM_EXTRAINFO2
{
	short index;
	ITEMID ITID;
	unsigned char type;
	bool IsIdentified;
	unsigned short location;
	unsigned short WearState;
	bool IsDamaged;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO slot;
	long HireExpireDate;
};

struct EQUIPMENTITEM_EXTRAINFO3 : public EQUIPMENTITEM_EXTRAINFO2
{
	unsigned short bindOnEquipType;
};

struct EQUIPMENTITEM_EXTRAINFO301 : public EQUIPMENTITEM_EXTRAINFO3
{
	unsigned short wItemSpriteNumber;
};

// the records of 0xb09 (34 bytes, 0x5325eb) and 0xb0a (67 bytes, 0x532338): item numbers and card slots of 4 bytes and
// an equipment's random options. The names of the ASB6 records are kept, the functions below fill both.
struct NORMALITEM_EXTRAINFO_V5
{
	short index;
	ITEMID ITID;
	unsigned char type;
	short count;
	unsigned long WearState;
	EQUIPSLOTINFO slot;
	long HireExpireDate;
	unsigned char IsIdentified : 1;
	unsigned char IsFavorite : 1;
};

struct EQUIPMENTITEM_EXTRAINFO_V5
{
	short index;
	ITEMID ITID;
	unsigned char type;
	unsigned long location;
	unsigned long WearState;
	unsigned char RefiningLevel;
	EQUIPSLOTINFO slot;  // +0x10
	long HireExpireDate;
	unsigned short bindOnEquipType;
	unsigned short wItemSpriteNumber;
	unsigned char RandomOptionCount;  // +0x28: the exe leaves it 0; name ours
	ITEM_RANDOM_OPTION RandomOption[MAX_ITEM_RANDOM_OPTION];
	unsigned char IsIdentified : 1;  // +0x42
	unsigned char IsDamaged : 1;
	unsigned char IsFavorite : 1;
};
#pragma pack(pop)

// INLINED
static inline CARItemPtr EmptyItemPtr()
{
	return CARItemPtr(NULL);
}

// OFFSET: 0x00531F98
// FUNCTION: fn_06436
CPCItemInventory::CPCItemInventory() : m_owner(NULL)
{
}

// OFFSET: 0x00531FD1
// FUNCTION: fn_06437
CPCItemInventory::~CPCItemInventory()
{
}

// OFFSET: 0x0053289A
// FUNCTION: fn_06448
void CPCItemInventory::Init()
{
	m_indexIncrement = 1;
	m_weight = 0;
	m_itemData.clear();
	m_owner = NULL;
}

// FOLDED: fn_06440
void CPCItemInventory::Reset()
{
	m_itemData.clear();
	m_weight = 0;
}

// OFFSET: 0x005321AA
// FUNCTION: fn_06440
void CPCItemInventory::Clear()
{
	m_itemData.clear();
	m_weight = 0;
}

// OFFSET: 0x00532047
// FUNCTION: fn_06439
IVItItem* CPCItemInventory::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	IVItItem* result = NULL;
	if (item.get() != NULL && 0 < item->GetCount())
	{
		const unsigned long type = item->GetType();
		const ITEMID ITID = item->GetID();
		const int weight = g_itpMgr.GetItemWeight(ITID) * item->GetCount();
		const unsigned long makerGID = item->GetMakerGID();
		const __int64 UID = item->GetUniqueIdentityNumV2();
		switch (type)
		{
		case INVENTORYITEMTYPE_ITEM:
			break;
		case INVENTORYITEMTYPE_NORMALITEM:
		case INVENTORYITEMTYPE_NORMALARROWITEM:
		case INVENTORYITEMTYPE_EQUIPITEM:
		case INVENTORYITEMTYPE_QUESTITEM:
		case INVENTORYITEMTYPE_CASHPOINTITEM:
			break;
		case INVENTORYITEMTYPE_MONEYITEM:
		case INVENTORYITEMTYPE_SKILL:
		case INVENTORYITEMTYPE_UNNONE:
			return result;
		default:
			return result;
		}
		this->SendNotifyQuest();
		if (type == INVENTORYITEMTYPE_NORMALITEM || type == INVENTORYITEMTYPE_NORMALARROWITEM || type == INVENTORYITEMTYPE_QUESTITEM)
		{
			if (this->IsAlreadyExist(item.get()))
			{
				IVItItem* const existItem = this->SearchItem(ITID, makerGID, UID);
				if (existItem != NULL)
				{
					result = existItem;
					existItem->m_count += item->GetCount();
					m_weight += weight;
					item->SetIndex(existItem->GetIndex());
					return result;
				}
			}
		}
		m_weight += weight;
		if (isIndexChangable)
			item->SetIndex(++m_indexIncrement);
		if (type == INVENTORYITEMTYPE_EQUIPITEM || type == INVENTORYITEMTYPE_CASHPOINTITEM)
		{
			if (0 == UID)
				item->SetUniqueIdentityNumV2(CUIDGenerator::GetObj()->Get());
		}
		m_itemData.push_back(item);
		result = item.get();
	}
	return result;
}

// OFFSET: 0x005328B6
// FUNCTION: fn_06449
int CPCItemInventory::IsAlreadyExist(IVItItem* item)
{
	return this->SearchItem(item->m_ID, item->GetMakerGID(), item->m_unique_identity_number) != NULL;
}

// OFFSET: 0x00532C84
// FUNCTION: fn_06456
IVItItem* CPCItemInventory::SearchItemByUniqueIdentityNum(const __int64 in_UID)
{
	if (0 != in_UID)
	{
		for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
		{
			if (in_UID == (*iter)->m_unique_identity_number)
				return *iter;
		}
	}
	return NULL;
}

// OFFSET: 0x00532C57
// FUNCTION: fn_06455
IVItItem* CPCItemInventory::SearchItemByIndex(short index)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_index == index)
			return item;
	}
	return NULL;
}

// OFFSET: 0x00532BDE
// FUNCTION: fn_06453
IVItItem* CPCItemInventory::SearchItemByID(ITEMID ITID, bool in_IsIdentified)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_ID == ITID)
		{
			if (in_IsIdentified == false)
				return item;
			if (in_IsIdentified == true && item->m_isIdentified == true)
				return item;
		}
	}
	return NULL;
}

// OFFSET: 0x00532B91
// FUNCTION: fn_06452
IVItItem* CPCItemInventory::SearchItem(ITEMID ITID, unsigned long GID, const __int64 in_UID)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_ID == ITID && item->GetMakerGID() == GID && item->m_unique_identity_number == in_UID)
			return item;
	}
	return NULL;
}

// OFFSET: 0x00532C1C
// FUNCTION: fn_06454
IVItItem* CPCItemInventory::SearchItemByID_GID(ITEMID ITID, unsigned long GID)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_ID == ITID && item->GetMakerGID() == GID)
			return item;
	}
	return NULL;
}

// OFFSET: 0x005321BB
// FUNCTION: fn_06441
int CPCItemInventory::Delete(short index)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_index == index)
		{
			const short count = item->m_count;
			this->MinusWeight(g_itpMgr.GetItemWeight(item->m_ID) * count);
			m_owner->FreeInventoryItem(item);
			m_itemData.erase(iter);
			this->SendNotifyQuest();
			return 1;
		}
	}
	return 0;
}

// OFFSET: 0x005322C7
// FUNCTION: fn_06443
void CPCItemInventory::DeleteAll()
{
	std::vector<CARItemPtr>::iterator iter = m_itemData.begin();
	while (iter != m_itemData.end())
	{
		IVItItem* item = *iter;
		if (item != NULL && g_itpMgr.GetInventoryItemType(item->m_ID) != INVENTORYITEMTYPE_QUESTITEM)
		{
			const short count = item->m_count;
			this->MinusWeight(g_itpMgr.GetItemWeight(item->m_ID) * count);
			m_owner->FreeInventoryItem(item);
			iter = m_itemData.erase(iter);
		}
		else
			++iter;
	}
}

// OFFSET: 0x00532224
// FUNCTION: fn_06442
int CPCItemInventory::Delete(short index, short count)
{
	if (count < 0)
		return 0;

	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item->m_index != index)
			continue;

		if (item->m_count == count)
		{
			const ITEMID ITID = item->m_ID;
			this->MinusWeight(g_itpMgr.GetItemWeight(ITID) * count);
			m_owner->FreeInventoryItem(item);
			m_itemData.erase(iter);
			this->SendNotifyQuest();
			return 1;
		}
		if (item->m_count <= count)
			return 0;
		const ITEMID ITID = item->m_ID;
		this->MinusWeight(g_itpMgr.GetItemWeight(ITID) * count);
		item->m_count -= count;
		this->SendNotifyQuest();
		return 1;
	}
	return 0;
}

// OFFSET: 0x005328F1
// FUNCTION: fn_06451
CARItemPtr CPCItemInventory::Remove(short index, short count)
{
	if (m_owner->m_owner != NULL && count > 0)
	{
		this->SendNotifyQuest();
		for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
		{
			CARItemPtr item = *iter;
			const short itemIndex = item->GetIndex();
			const ITEMID ITID = item->GetID();
			if (index == itemIndex)
			{
				if (count == item->GetCount())
				{
					m_itemData.erase(iter);
					this->MinusWeight(g_itpMgr.GetItemWeight(ITID) * count);
					return item;
				}
				else if (count < item->GetCount())
				{
					this->MinusWeight(g_itpMgr.GetItemWeight(ITID) * count);
					item->SetCount(item->GetCount() - count);
					CARItemPtr newItem = CRecycleARItemMgr::GetObj()->AllocInventoryItem(ITID, count);
					if (newItem.get() != NULL)
					{
						newItem->m_slotInfo = item->m_slotInfo;
						newItem->SetIndex(index);
						newItem->SetUniqueIdentityNumV2(item->GetUniqueIdentityNumV2());
						newItem->SetHireExpireDate(item->GetHireExpireDate());
						newItem->m_isFavorite = item->m_isFavorite;
						return newItem;
					}
				}
				else
				{
					CPC* const pc = m_owner->m_owner;
					pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 604, 1, timeGetTime());
					CPC* const owner = m_owner->m_owner;
					NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 606,
						"Item_Remove_Error(1) AID(%d), CallIndex(%d), ItemIndex(%d), ItemID(%d), Count(%d)",
						owner->GetAccountID(), index, item->GetIndex(), ITID, count);
					return CARItemPtr();
				}
			}
		}
	}
	CPC* const pc = m_owner->m_owner;
	pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 615, 1, timeGetTime());
	NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 616,
		"Item_Remove_Error(2) AID(%d), CallIndex(%d), Count(%d)",
		m_owner->m_owner != NULL ? m_owner->m_owner->GetAccountID() : 0, index, count);
	return EmptyItemPtr();
}

// OFFSET: 0x005328DE
// FUNCTION: fn_06450
void CPCItemInventory::MinusWeight(int weight)
{
	m_weight -= weight;
	if (m_weight < 0)
		m_weight = 0;
}

// OFFSET: 0x005325B9
// FUNCTION: fn_06445
void CPCItemInventory::GetAllItemWithDBFormat(CItemDBFmtBuffer& io_ItemDBFmtBuffer, const bool in_bSetItemType)
{
	for (std::vector<CARItemPtr>::iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item != NULL && (int)item->m_ID > 0)
			item->SaveItem(io_ItemDBFmtBuffer, in_bSetItemType);
	}
}

// OFFSET: 0x005327EB
// FUNCTION: fn_06447
CARItemPtr CPCItemInventory::GetFirstItem()
{
	std::vector<CARItemPtr>::iterator iter = m_itemData.begin();
	if (iter != m_itemData.end())
	{
		CARItemPtr item = *iter;
		this->MinusWeight(g_itpMgr.GetItemWeight(item->GetID()) * item->GetCount());
		m_itemData.erase(iter);
		return item;
	}
	return EmptyItemPtr();
}

// OFFSET: 0x005325EB
// FUNCTION: fn_06446
void CPCItemInventory::GetAllNormalItemInfoWithBinaryFormat3(std::vector<unsigned char>& io_vecBuffer) const
{
	if (m_owner == NULL)
		return;
	CPC* pc = m_owner->m_owner;
	if (pc == NULL)
		return;

	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 947, "found m_itemData container is NULL AID(%d) GID(%d) num=%d",
				pc->GetAccountID(), pc->GetCharacterID(), m_itemData.size());
			pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 952, 4, timeGetTime());
			return;
		}

		switch (item->GetType())
		{
		case INVENTORYITEMTYPE_NORMALITEM:
		case INVENTORYITEMTYPE_NORMALARROWITEM:
		case INVENTORYITEMTYPE_CASHPOINTITEM:
		{
			CITP* itp = g_itpMgr.GetITP(item->m_ID);
			if (itp == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 965, "found itp is NULL itid(%d), AID(%d) GID(%d)",
					item->GetID(), pc->GetAccountID(), pc->GetCharacterID());
				pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 970, 4, timeGetTime());
				return;
			}

			NORMALITEM_EXTRAINFO_V5 NotifyItem = { 0 };
			NotifyItem.ITID = item->m_ID;
			NotifyItem.index = item->m_index;
			NotifyItem.type = (unsigned char)itp->GetType();
			NotifyItem.count = item->m_count;
			NotifyItem.slot = item->m_slotInfo;
			NotifyItem.HireExpireDate = item->m_hire_expire_date;
			NotifyItem.IsIdentified = item->IsIdentified();
			NotifyItem.IsFavorite = item->m_isFavorite;
			NotifyItem.WearState = (itp->GetType() == TYPE_ARROW || itp->GetType() == TYPE_AMMO || itp->GetType() == TYPE_THROWWEAPON
				|| itp->GetType() == TYPE_CANNONBALL) ? 0x8000 : 0;
			io_vecBuffer.insert(io_vecBuffer.end(), (unsigned char*)&NotifyItem,
				(unsigned char*)&NotifyItem + sizeof(NotifyItem));
			break;
		}
		}
	}
}

// OFFSET: 0x00532338
// FUNCTION: fn_06444
void CPCItemInventory::GetAllEquipedItemInfoWithBinaryFormat3(std::vector<unsigned char>& io_vecBuffer) const
{
	if (m_owner == NULL)
		return;
	CPC* pc = m_owner->m_owner;
	if (pc == NULL)
		return;

	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* item = *iter;
		if (item == NULL)
		{
			NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1157, "found m_itemData container is NULL AID(%d) GID(%d) num=%d",
				pc->GetAccountID(), pc->GetCharacterID(), m_itemData.size());
			pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1161, 4, timeGetTime());
			return;
		}

		if (item->GetType() == INVENTORYITEMTYPE_EQUIPITEM)
		{
			CITP* itp = g_itpMgr.GetITP(item->GetID());
			if (itp == NULL)
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1173, "found itp is NULL itid(%d), AID(%d) GID(%d)",
					item->GetID(), pc->GetAccountID(), pc->GetCharacterID());
				pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1177, 4, timeGetTime());
				return;
			}

			EQUIPMENTITEM_EXTRAINFO_V5 NotifyItem = { 0 };
			NotifyItem.wItemSpriteNumber = itp->GetClass();
			NotifyItem.ITID = item->GetID();
			NotifyItem.RefiningLevel = item->GetRefiningLevel();
			NotifyItem.type = (unsigned char)itp->GetType();
			NotifyItem.index = item->GetIndex();
			NotifyItem.WearState = item->GetWearState();
			NotifyItem.slot = item->m_slotInfo;
			const long hire = item->GetHireExpireDate();
			const bool isFavorite = item->m_isFavorite;
			NotifyItem.HireExpireDate = hire;
			NotifyItem.bindOnEquipType = 0;
			const bool isDamaged = static_cast<IVItEquipItem*>(item)->m_isDamaged;
			const bool isIdentified = item->m_isIdentified;
			NotifyItem.IsIdentified = isIdentified;
			NotifyItem.IsDamaged = isDamaged;
			NotifyItem.IsFavorite = isFavorite;
			if (item->HasRandomOption())
				*(ITEM_RANDOM_OPTIONS*)NotifyItem.RandomOption = *(const ITEM_RANDOM_OPTIONS*)item->m_randomOption;
			if (!itp->IsApparel())
			{
				NCriticalErrorLog::GetObj()->WriteFmt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1237, "found itp is NULL itid(%d), AID(%d) GID(%d)",
					item->GetID(), pc->GetAccountID(), pc->GetCharacterID());
				pc->AddErrorCnt("d:\\taiwan\\20200323(episode171)\\ragnarokserver\\zoneprocess\\pciteminventory.cpp", 1241, 4, timeGetTime());
				return;
			}
			Request reqJob;
			reqJob.SetID(6);
			reqJob.par1 = 19;
			m_owner->OnMediatorRequest(&reqJob);
			NotifyItem.location = itp->GetLocation((short)reqJob.par2);
			if (itp->m_isBindOnEquip == true)
				NotifyItem.bindOnEquipType = item->m_isBind ? 2 : 1;
			io_vecBuffer.insert(io_vecBuffer.end(), (unsigned char*)&NotifyItem,
				(unsigned char*)&NotifyItem + sizeof(NotifyItem));
		}
	}
}

// OFFSET: 0x00532CBF
// FUNCTION: fn_06457
void CPCItemInventory::SendNotifyQuest()
{
	if (m_owner == NULL)
		return;
	CPC* pc = m_owner->m_owner;
	if (pc == NULL)
		return;
	CMapRes* mapRes = pc->m_mapRes;
	if (mapRes != NULL)
		mapRes->Insert_QuestArlimiCheck(pc->GetAccountID());
}

