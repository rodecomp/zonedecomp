// STORE_SEARCH2 (StoreSearch2.h): the search store of ASB6, included by SSIMgr.cpp behind AEGIS_ASB6. Target:
// 0x66f55e-0x673721.
#include "StoreSearch2.h"
#include <algorithm>
#include <malloc.h>

namespace STORE_SEARCH2
{

// OFFSET: 0x0042955C
// FUNCTION: fn_01333
void CData::Clear()
{
	SSI_ID = 0;
	AID = 0;
	StoreName.clear();
	x = 0;
	y = 0;
	price = 0;
	ITID = 0;
	ItemType = 0;
	count = 0;
	refiningLevel = 0;
	CardSlot.info[0] = 0;
	CardSlot.info[1] = 0;
	CardSlot.info[2] = 0;
	CardSlot.info[3] = 0;
	SecureZeroMemory(randomOption, sizeof(randomOption));
	m_unknown68 = 0;
	m_unknown70 = 0;
}

// OFFSET: 0x0073FD93
// FUNCTION: fn_21019
ResultItemInfo CData::ToResultItemInfo() const
{
	ResultItemInfo info;
	info.SSI_ID = SSI_ID;
	info.AID = AID;
	info.price = price;
	info.CardSlot = CardSlot;
	info.ITID = ITID;
	info.ItemType = ItemType;
	info.count = count;
	info.refiningLevel = refiningLevel;
	memcpy_s(info.StoreName, sizeof(info.StoreName), StoreName.c_str(), __min(sizeof(info.StoreName), StoreName.size()));
	info.StoreName[__min(sizeof(info.StoreName) - 1, StoreName.size())] = '\0';
	*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(info.randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(randomOption);
	return info;
}

// OFFSET: 0x0073FD04
// FUNCTION: fn_21018
CData& CData::operator=(const CData& other)
{
	SSI_ID = other.SSI_ID;
	AID = other.AID;
	StoreName = other.StoreName;
	x = other.x;
	y = other.y;
	price = other.price;
	ITID = other.ITID;
	ItemType = other.ItemType;
	count = other.count;
	refiningLevel = other.refiningLevel;
	CardSlot = other.CardSlot;
	*reinterpret_cast<ITEM_RANDOM_OPTIONS*>(randomOption) = *reinterpret_cast<const ITEM_RANDOM_OPTIONS*>(other.randomOption);
	m_unknown68 = other.m_unknown68;
	m_unknown70 = other.m_unknown70;
	return *this;
}

// OFFSET: 0x007405A8
// FUNCTION: fn_21050
CRequestData::CRequestData()
{
	Clear();
}

// OFFSET: 0x007405EB
// FUNCTION: fn_21051
CRequestData::~CRequestData()
{
}

// OFFSET: 0x00740662
// FUNCTION: fn_21053
void CRequestData::Clear()
{
	ITIDList.clear();
	CardList.clear();
	MaxPrice = 0;
	MinPrice = 0;
	ReqAID = 0;
	StoreType = 0;
	MapID = 0;
	SearchType = 0;
}

// OFFSET: 0x00740747
// FUNCTION: fn_21056
void CRequestData::InsertITIDList(const ITEMID* in_pITIDList, int in_ITIDCount)
{
	ITIDList.insert(ITIDList.end(), in_pITIDList, in_pITIDList + in_ITIDCount);
}

// OFFSET: 0x00740726
// FUNCTION: fn_21055
void CRequestData::InsertCardList(const ITEMID* in_pCardList, int in_CardCount)
{
	CardList.insert(CardList.end(), in_pCardList, in_pCardList + in_CardCount);
}

// OFFSET: 0x00740683
// FUNCTION: fn_21054
bool CRequestData::Set(unsigned int in_MaxPrice, unsigned int in_MinPrice, unsigned int in_ReqAID,
	unsigned char in_StoreType, unsigned int in_MapID, const ITEMID* in_pITIDList, unsigned char in_ITIDCount,
	const ITEMID* in_pCardList, unsigned char in_CardCount)
{
	SearchType = 0;
	ReqAID = in_ReqAID;
	StoreType = in_StoreType;
	MaxPrice = in_MaxPrice;
	MinPrice = in_MinPrice;
	MapID = in_MapID;
	if (in_ITIDCount > 0 && in_pITIDList != NULL)
	{
		InsertITIDList(in_pITIDList, in_ITIDCount);
		SearchType |= SEARCH_ITEM;
		if (in_MaxPrice != 0 || in_MinPrice != 0)
		{
			SearchType |= SEARCH_PRICE;
			if (in_MaxPrice != 0 && in_MinPrice == 0)
				SearchType |= SEARCH_PRICE_MAX;
			else if (in_MinPrice != 0 && in_MaxPrice == 0)
				SearchType |= SEARCH_PRICE_MIN;
			else
				SearchType |= SEARCH_PRICE_BOTH;
		}
		if (in_CardCount > 0 && in_pCardList != NULL)
		{
			InsertCardList(in_pCardList, in_CardCount);
			SearchType |= SEARCH_CARD;
		}
		return true;
	}
	return false;
}
}
