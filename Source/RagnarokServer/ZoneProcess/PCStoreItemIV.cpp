// CPCStoreItemIV: the storage's items (base build: PCStoreItemIV.obj).
#include "PC.h"  // before the others: winsock2.h
#include "PCStoreItemIV.h"
#include "AegisChanges.h"
#include "PCItemInventoryMgr.h"
#include <set>
#include "ITPMgr.h"
#include "CITP.h"

#pragma pack(push, 1)
struct PACKET_STORE_UPDATE
{
	short header;
	short index;
	int count;
};
#pragma pack(pop)


// OFFSET: 0x00533281
// FUNCTION: fn_06474
CPCStoreItemIV::CPCStoreItemIV()
{
	m_storeNumber = 1;
}

// FOLDED: fn_01172
int CPCStoreItemIV::IsOpen()
{
	return m_isStoreOpen;
}

// OFFSET: 0x005332C6
// FUNCTION: fn_06475
CPCStoreItemIV::~CPCStoreItemIV()
{
}

// OFFSET: 0x005334A4
// FUNCTION: fn_06480
void CPCStoreItemIV::Init()
{
	m_isStoreOpen = 0;
	m_storeNumber = 1;
	m_storeName.clear();
	CPCItemInventory::Init();
}

// FOLDED: fn_06370
int CPCStoreItemIV::Delete(short index, short count)
{
	if (CPCItemInventory::Delete(index, count))
	{
		PACKET_STORE_UPDATE packet;
		packet.header = 0xf6;
		packet.index = index;
		packet.count = count;
		Request request;
		request.SetID(9);
		request.par1 = 8;
		request.par2 = (int)&packet;
		m_owner->OnMediatorRequest(&request);
		return 1;
	}
	return 0;
}

// OFFSET: 0x005334C5
// FUNCTION: fn_06481
CARItemPtr CPCStoreItemIV::Remove(short index, short count)
{
	CARItemPtr item = CPCItemInventory::Remove(index, count);
	if ((item).get() != NULL)
	{
		PACKET_STORE_UPDATE packet;
		packet.header = 0xf6;
		packet.index = index;
		packet.count = count;
		Request request;
		request.SetID(9);
		request.par1 = 8;
		request.par2 = (int)&packet;
		m_owner->OnMediatorRequest(&request);
	}
	return item;
}

// OFFSET: 0x0053353C
// FUNCTION: fn_06482
void CPCStoreItemIV::Reset()
{
	m_storeNumber = 1;
	m_storeName.clear();
	m_isStoreOpen = 0;
	CPCItemInventory::Reset();
}

// OFFSET: 0x0053333C
// FUNCTION: fn_06477
void CPCStoreItemIV::UpdateAchievementOnOpen(CPCAchievementMgr& in_List) const
{
	std::set<int> kinds;
	int cards = 0;
	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		IVItItem* const item = (*iter).get();
		kinds.insert(item->GetID());
		if (g_itpMgr.IsCard(item->GetID()))
			++cards;
		if (30000 <= item->GetCount())
			CAchievementMgr::GetObj()->Update(in_List, ACHEVENT_LIMIT_ITEM_IN_STORE, 1, item->GetID());
	}
	CAchievementMgr::GetObj()->Update(in_List, ACHEVENT_CARD_IN_STORE, 1, cards);
	CAchievementMgr::GetObj()->Update(in_List, ACHEVENT_ITEM_IN_STORE, 1, kinds.size());
}

// OFFSET: 0x0053340B
// FUNCTION: fn_06478
int CPCStoreItemIV::GetCardCount() const
{
	int count = 0;
	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
	{
		if (g_itpMgr.IsCard((*iter)->GetID()))
			++count;
	}
	return count;
}

// OFFSET: 0x0053343A
// FUNCTION: fn_06479
int CPCStoreItemIV::GetKindCount() const
{
	std::set<int> kinds;
	for (std::vector<CARItemPtr>::const_iterator iter = m_itemData.begin(); iter != m_itemData.end(); ++iter)
		kinds.insert((*iter)->GetID());
	return kinds.size();
}
