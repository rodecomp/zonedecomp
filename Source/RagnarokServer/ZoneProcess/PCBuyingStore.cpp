// CPCBuyingStore (PCBuyingStore.cpp): see PCBuyingStore.h. DeleteExtraInfo has no code in the base build.
#include "PCBuyingStore.h"
#include <string.h>
#include "SSIMgr.h"

extern "C" int __cdecl _memcpy_s(void* destination, size_t destinationSize, const void* source, size_t sourceSize);

unsigned long CPCBuyingStore::m_GeratorID;

// OFFSET: 0x0052E8B1
// FUNCTION: fn_06353
CPCBuyingStore::CPCBuyingStore()
{
	Init();
}

// OFFSET: 0x0052E8EC
// FUNCTION: fn_06354
CPCBuyingStore::~CPCBuyingStore()
{
}

// OFFSET: 0x0052EA0F
// FUNCTION: fn_06359
void CPCBuyingStore::Init()
{
	Reset();
}

// OFFSET: 0x0052EA39
// FUNCTION: fn_06361
void CPCBuyingStore::Reset()
{
	m_ItemList.clear();
	memset(m_StoreName, 0, sizeof(m_StoreName));
	m_isStoreOpen = false;
	m_ID = 0;
	m_nLimitMoney = 0;
}

// an item to buy, once per ITID; its SSI_ID for the search store item list
// OFFSET: 0x0052EA60
// FUNCTION: fn_06362
bool CPCBuyingStore::SetItem(const ITEMID ITID, const int price, const short count, const unsigned char type)
{
	for (vITEMLIST::iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
	{
		if (iter->ITID == ITID)
			return false;
	}

	m_ItemList.push_back(BUYING_STORE_ITEMLIST(ITID, price, count, type));
	m_item_extraInfo[ITID].SSI_ID = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GeneratorSSI_ID();
	return true;
}

// OFFSET: 0x0052E941
// FUNCTION: fn_06355
void CPCBuyingStore::CreateStore(const char* storeName, const int nMoney)
{
	m_isStoreOpen = true;
	_memcpy_s(m_StoreName, sizeof(m_StoreName), storeName, sizeof(m_StoreName) - 1);
	m_StoreName[sizeof(m_StoreName) - 1] = '\0';
	m_nLimitMoney = nMoney;
	m_ID = ++m_GeratorID;
}

// bought: the item's count less, out of the list when none is left to buy
// OFFSET: 0x0052EAD0
// FUNCTION: fn_06363
void CPCBuyingStore::SubItmeCount(const ITEMID ITID, const int subcount)
{
	vITEMLIST::iterator iter = m_ItemList.begin();
	while (iter != m_ItemList.end())
	{
		if (iter->ITID == ITID)
		{
			iter->count -= subcount;
			if (iter->count <= 0)
			{
				iter = m_ItemList.erase(iter);
				continue;
			}
		}
		++iter;
	}
}

// OFFSET: 0x0052E9A1
// FUNCTION: fn_06357
const std::pair<int, short> CPCBuyingStore::GetPriceAndCnt(const ITEMID ITID) const
{
	for (vITEMLIST::const_iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
	{
		if (iter->ITID == ITID)
			return std::pair<int, short>(iter->price, iter->count);
	}
	return std::pair<int, short>(-1, -1);
}

// whether the money buys any of the items
// OFFSET: 0x0052EA14
// FUNCTION: fn_06360
const bool CPCBuyingStore::IsTradeBuyingStore(const int money)
{
	for (vITEMLIST::iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
	{
		if (money >= iter->price)
			return true;
	}
	return false;
}

// OFFSET: 0x0052E97B
// FUNCTION: fn_06356
const int CPCBuyingStore::GetPrice(const ITEMID ITID) const
{
	for (vITEMLIST::const_iterator iter = m_ItemList.begin(); iter != m_ItemList.end(); ++iter)
	{
		if (iter->ITID == ITID)
			return iter->price;
	}
	return 0;
}

// OFFSET: 0x0052E9E0
// FUNCTION: fn_06358
const unsigned int CPCBuyingStore::GetSSI_ID(const ITEMID ITID)
{
	std::map<ITEMID, BUYINGSTORE_ITEMEXTRA_INFO>::iterator iter = m_item_extraInfo.find(ITID);
	if (m_item_extraInfo.end() == iter)
		return 0;
	return iter->second.SSI_ID;
}
