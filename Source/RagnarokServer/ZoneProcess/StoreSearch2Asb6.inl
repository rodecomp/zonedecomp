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

// OFFSET: 0x0073FA8D
// FUNCTION: fn_21009
CSerachedData2::CSerachedData2()
{
}

// OFFSET: 0x0073FCA0
// FUNCTION: fn_21017
CSerachedData2::~CSerachedData2()
{
}

// OFFSET: 0x00740107
// FUNCTION: fn_21029
void CSerachedData2::InsertData(unsigned int in_AID, const std::vector<CData>& in_List)
{
	m_List[in_AID].clear();
	m_List[in_AID].assign(in_List.begin(), in_List.end());
}

// OFFSET: 0x0073FFE3
// FUNCTION: fn_21027
std::vector<ResultItemInfo> CSerachedData2::SearchData(unsigned int in_AID , int in_Count)
{
	std::vector<ResultItemInfo> result;
	std::map<unsigned int, std::vector<CData> >::iterator found = m_List.find(in_AID);
	if (m_List.end() == found)
		return result;
	std::vector<CData>& list = found->second;
	std::vector<CData>::iterator iter;
	for (int i = 1; i <= in_Count; i++)
	{
		iter = list.begin();
		if (iter == list.end())
			break;
		result.push_back(iter->ToResultItemInfo());
		list.erase(iter);
	}
	return result;
}

// in every searcher's results
// OFFSET: 0x0073FEA2
// FUNCTION: fn_21022
void CSerachedData2::DeleteBySSI_ID(unsigned int in_SSI_ID)
{
	for (std::map<unsigned int, std::vector<CData> >::iterator list = m_List.begin(); list != m_List.end(); ++list)
	{
		std::vector<CData>::iterator iter = list->second.begin();
		while (iter != list->second.end())
		{
			if (in_SSI_ID == iter->SSI_ID)
				iter = list->second.erase(iter);
			else
				++iter;
		}
	}
}

// OFFSET: 0x0073FF4F
// FUNCTION: fn_21025
void CSerachedData2::DeleteByAID(unsigned int in_AID)
{
	for (std::map<unsigned int, std::vector<CData> >::iterator list = m_List.begin(); list != m_List.end(); ++list)
	{
		std::vector<CData>::iterator iter = list->second.begin();
		while (iter != list->second.end())
		{
			if (in_AID == iter->AID)
				iter = list->second.erase(iter);
			else
				++iter;
		}
	}
}

// OFFSET: 0x0073FEFB
// FUNCTION: fn_21023
void CSerachedData2::DeleteDataFromReqAID(unsigned int in_AID)
{
	std::map<unsigned int, std::vector<CData> >::iterator found = m_List.find(in_AID);
	if (m_List.end() == found)
		return;
	found->second.clear();
	m_List.erase(found);
}

// OFFSET: 0x0073FF3C
// FUNCTION: fn_21024
void CSerachedData2::DeleteSearchInfo(unsigned int in_AID)
{
	m_SearchingInfoList.erase(in_AID);
}

// OFFSET: 0x0073FFA8
// FUNCTION: fn_21026
int CSerachedData2::GetCurSearchingDataCnt(unsigned int in_AID)
{
	std::map<unsigned int, std::vector<CData> >::iterator found = m_List.find(in_AID);
	if (m_List.end() == found)
		return 0;
	return (int)found->second.size();
}

// OFFSET: 0x007400D7
// FUNCTION: fn_21028
unsigned char CSerachedData2::GetSearchingStoretype(unsigned int in_AID)
{
	std::map<unsigned int, SearchingInfo>::const_iterator found = m_SearchingInfoList.find(in_AID);
	if (m_SearchingInfoList.end() == found)
		return STORE_TYPE_NONE;
	return found->second.StoreType;
}

// Target: an insert. A searcher who searches again keeps the first search's store type and time until the search
// window closes (DeleteSearchInfo).
// OFFSET: 0x00740198
// FUNCTION: fn_21031
void CSerachedData2::SetSearchingInfo(unsigned int in_AID, unsigned char in_StoreType)
{
	SearchingInfo info;
	info.Time = timeGetTime() + 2000;
	info.StoreType = in_StoreType;
	m_SearchingInfoList[in_AID] = info;  // 0x7401bf: ASB7 also replaces the store type and time of an earlier search
}

// OFFSET: 0x0074015A
// FUNCTION: fn_21030
bool CSerachedData2::PossibleTime(unsigned int in_AID)
{
	std::map<unsigned int, SearchingInfo>::const_iterator found = m_SearchingInfoList.find(in_AID);
	if (m_SearchingInfoList.end() == found)
		return true;
	if (found->second.Time > timeGetTime())
		return false;
	return true;
}

// OFFSET: 0x007401D6
// FUNCTION: fn_21032
void CSerachedData2::Sort(unsigned int in_AID)
{
	std::map<unsigned int, std::vector<CData> >::iterator found = m_List.find(in_AID);
	if (m_List.end() == found)
		return;
	std::sort(found->second.begin(), found->second.end(), _Pred_Sort);
}

// OFFSET: 0x00740F84
// FUNCTION: fn_21074
CStoreSearchData2::CStoreSearchData2()
{
}

// OFFSET: 0x007411BA
// FUNCTION: fn_21082
CStoreSearchData2::~CStoreSearchData2()
{
}

// OFFSET: 0x007412AE
// FUNCTION: fn_21085
void CStoreSearchData2::InsertMCStore(int in_MapID, const CData& in_Data)
{
	m_MCStoreList[in_MapID].insert(std::make_pair(in_Data.ITID, in_Data));
}

// OFFSET: 0x00741240
// FUNCTION: fn_21084
void CStoreSearchData2::InsertBuyingStore(int in_MapID, const CData& in_Data)
{
	m_BuyingStoreList[in_MapID].insert(std::make_pair(in_Data.ITID, in_Data));
}

// OFFSET: 0x007419E7
// FUNCTION: fn_21095
void CStoreSearchData2::UpdateMCStore(int in_MapID, unsigned int in_SSI_ID, short in_Count)
{
	const MAPLIST::iterator map = m_MCStoreList.find(in_MapID);
	if (m_MCStoreList.end() == map)
		return;
	ITEMLIST& list = map->second;
	const ITEMLIST::iterator end = list.end();
	for (ITEMLIST::iterator iter = list.begin(); iter != end; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
		{
			if (0 < in_Count)
				iter->second.count = in_Count;
			else
				list.erase(iter);
			break;
		}
	}
}

// OFFSET: 0x00741976
// FUNCTION: fn_21094
void CStoreSearchData2::UpdateBuyingStore(int in_MapID, unsigned int in_SSI_ID, short in_Count)
{
	const MAPLIST::iterator map = m_BuyingStoreList.find(in_MapID);
	if (m_BuyingStoreList.end() == map)
		return;
	ITEMLIST& list = map->second;
	const ITEMLIST::iterator end = list.end();
	for (ITEMLIST::iterator iter = list.begin(); iter != end; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
		{
			if (0 < in_Count)
				iter->second.count = in_Count;
			else
				list.erase(iter);
			break;
		}
	}
}

// OFFSET: 0x00741380
// FUNCTION: fn_21087
void CStoreSearchData2::DeleteMCStore(int in_MapID, unsigned int in_AID)
{
	const MAPLIST::iterator map = m_MCStoreList.find(in_MapID);
	if (m_MCStoreList.end() == map)
		return;
	ITEMLIST& list = map->second;
	ITEMLIST::iterator iter = list.begin();
	while (iter != list.end())
	{
		if (in_AID == iter->second.AID)
			iter = list.erase(iter);
		else
			++iter;
	}
}

// OFFSET: 0x0074131C
// FUNCTION: fn_21086
void CStoreSearchData2::DeleteBuyingStore(int in_MapID, unsigned int in_AID)
{
	const MAPLIST::iterator map = m_BuyingStoreList.find(in_MapID);
	if (m_BuyingStoreList.end() == map)
		return;
	ITEMLIST& list = map->second;
	ITEMLIST::iterator iter = list.begin();
	while (iter != list.end())
	{
		if (in_AID == iter->second.AID)
			iter = list.erase(iter);
		else
			++iter;
	}
}

// OFFSET: 0x00741466
// FUNCTION: fn_21089
CData CStoreSearchData2::GetMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	const MAPLIST::iterator map = m_MCStoreList.find(in_MapID);
	if (m_MCStoreList.end() == map)
		return CData();
	const std::pair<ITEMLIST::const_iterator, ITEMLIST::const_iterator> range = map->second.equal_range(in_ITID);
	for (ITEMLIST::const_iterator iter = range.first; iter != range.second; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
			return iter->second;
	}
	return CData();
}

// OFFSET: 0x007414FF
// FUNCTION: fn_21090
tagPOINTS CStoreSearchData2::GetMCStorePos(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	tagPOINTS pos;
	pos.x = -1;
	pos.y = -1;
	const MAPLIST::iterator map = m_MCStoreList.find(in_MapID);
	if (m_MCStoreList.end() == map)
		return pos;
	const std::pair<ITEMLIST::const_iterator, ITEMLIST::const_iterator> range = map->second.equal_range(in_ITID);
	for (ITEMLIST::const_iterator iter = range.first; iter != range.second; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
		{
			pos.x = iter->second.x;
			pos.y = iter->second.y;
			return pos;
		}
	}
	return pos;
}

// OFFSET: 0x007413E4
// FUNCTION: fn_21088
tagPOINTS CStoreSearchData2::GetBuyingStorePos(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	tagPOINTS pos;
	pos.x = -1;
	pos.y = -1;
	const MAPLIST::iterator map = m_BuyingStoreList.find(in_MapID);
	if (m_BuyingStoreList.end() == map)
		return pos;
	const std::pair<ITEMLIST::iterator, ITEMLIST::iterator> range = map->second.equal_range(in_ITID);
	for (ITEMLIST::iterator iter = range.first; iter != range.second; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
		{
			pos.x = iter->second.x;
			pos.y = iter->second.y;
			return pos;
		}
	}
	return pos;
}

// OFFSET: 0x007415E5
// FUNCTION: fn_21092
bool CStoreSearchData2::IsExistMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	const MAPLIST::iterator map = m_MCStoreList.find(in_MapID);
	if (m_MCStoreList.end() == map)
		return false;
	const std::pair<ITEMLIST::iterator, ITEMLIST::iterator> range = map->second.equal_range(in_ITID);
	for (ITEMLIST::iterator iter = range.first; iter != range.second; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
			return true;
	}
	return false;
}

// OFFSET: 0x00741581
// FUNCTION: fn_21091
bool CStoreSearchData2::IsExistBuyingStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	const MAPLIST::iterator map = m_BuyingStoreList.find(in_MapID);
	if (m_BuyingStoreList.end() == map)
		return false;
	const std::pair<ITEMLIST::iterator, ITEMLIST::iterator> range = map->second.equal_range(in_ITID);
	for (ITEMLIST::iterator iter = range.first; iter != range.second; ++iter)
	{
		if (in_SSI_ID == iter->second.SSI_ID)
			return true;
	}
	return false;
}

// The items of the wanted ITIDs, in the ITIDs' order. An item with two of the wanted cards is found twice, as in the
// target.
// OFFSET: 0x00741649
// FUNCTION: fn_21093
std::vector<CData> CStoreSearchData2::Search(const CRequestData& in_Request)
{
	std::vector<CData> result;
	MAPLIST::iterator map;
	if (in_Request.StoreType == STORE_TYPE_VENDING)
	{
		map = m_MCStoreList.find(in_Request.MapID);
		if (m_MCStoreList.end() == map)
			return result;
	}
	else if (in_Request.StoreType == STORE_TYPE_BUYING)
	{
		map = m_BuyingStoreList.find(in_Request.MapID);
		if (m_BuyingStoreList.end() == map)
			return result;
	}
	else
	{
		return result;
	}

	for (std::vector<ITEMID>::const_iterator ITID = in_Request.ITIDList.begin();
		ITID != in_Request.ITIDList.end(); ++ITID)
	{
		std::vector<const CData*> found;
		if (in_Request.SearchType & CRequestData::SEARCH_ITEM)
		{
			const ITEMID key = *ITID;
			const std::pair<ITEMLIST::iterator, ITEMLIST::iterator> range = map->second.equal_range(key);
			for (ITEMLIST::iterator iter = range.first; iter != range.second; ++iter)
			{
				found.push_back(&iter->second);
			}
			if (found.empty())
				continue;
		}
		if (in_Request.SearchType & CRequestData::SEARCH_CARD)
		{
			std::vector<const CData*> from(found.begin(), found.end());
			found.clear();
			for (std::vector<const CData*>::iterator iter = from.begin(); iter != from.end(); ++iter)
			{
				for (std::vector<ITEMID>::const_iterator card = in_Request.CardList.begin();
					card != in_Request.CardList.end(); ++card)
				{
					const CData* const data = *iter;
					for (int slot = 0; slot < 4; slot++)
					{
						if (data->CardSlot.info[slot] == (*card))
						{
							found.push_back(data);
							break;
						}
					}
				}
			}
			if (found.empty())
				continue;
		}
		if (in_Request.SearchType & CRequestData::SEARCH_PRICE)
		{
			std::vector<const CData*> from(found.begin(), found.end());
			found.clear();
			for (std::vector<const CData*>::iterator iter = from.begin(); iter != from.end(); ++iter)
			{
				const CData* const data = *iter;
				if (in_Request.SearchType & CRequestData::SEARCH_PRICE_MAX)
				{
					if (in_Request.MaxPrice >= (unsigned int)data->price)
						found.push_back(data);
				}
				else if (in_Request.SearchType & CRequestData::SEARCH_PRICE_MIN)
				{
					if (in_Request.MinPrice <= (unsigned int)data->price)
						found.push_back(data);
				}
				else if (in_Request.SearchType & CRequestData::SEARCH_PRICE_BOTH)
				{
					if (in_Request.MinPrice <= (unsigned int)data->price && in_Request.MaxPrice >= (unsigned int)data->price)
						found.push_back(data);
				}
			}
			if (found.empty())
				continue;
		}
		for (std::vector<const CData*>::iterator iter = found.begin(); iter != found.end(); ++iter)
			result.push_back(**iter);
	}
	return result;
}

// OFFSET: 0x00742552
// FUNCTION: fn_21139
CStoreSerachRequest2::CStoreSerachRequest2()
{
}

// OFFSET: 0x00742611
// FUNCTION: fn_21142
CStoreSerachRequest2::~CStoreSerachRequest2()
{
}

void CStoreSerachRequest2::InsertData(const CRequestData& in_Request)
{
	m_Queue.push(in_Request);
}

// OFFSET: 0x0074267F
// FUNCTION: fn_21144
std::pair<bool, CRequestData> CStoreSerachRequest2::GetData()
{
	if (m_Queue.empty())
		return std::make_pair(false, CRequestData());
	CRequestData request = m_Queue.front();
	m_Queue.pop();
	return std::make_pair(true, request);
}

CStoreSearchMgr2* CStoreSearchMgr2::m_pSelf = NULL;

// OFFSET: 0x00741E46
// FUNCTION: fn_21113
CStoreSearchMgr2::CStoreSearchMgr2() : m_SSI_ID(1), m_isOK(true)
{
}

// OFFSET: 0x00741ED7
// FUNCTION: fn_21115
CStoreSearchMgr2::~CStoreSearchMgr2()
{
}

// OFFSET: 0x00741F75
// FUNCTION: fn_21119
bool CStoreSearchMgr2::CreateInstance()
{
	if (m_pSelf != NULL)
		return false;
	m_pSelf = new (std::nothrow) CStoreSearchMgr2;
	if (m_pSelf == NULL)
		return false;
	return m_pSelf->m_isOK ? true : false;
}

// OFFSET: 0x00742031
// FUNCTION: fn_21123
void CStoreSearchMgr2::DestroyInstance()
{
	if (m_pSelf != NULL)
	{
		delete m_pSelf;
		m_pSelf = NULL;
	}
}

// OFFSET: 0x00742049
// FUNCTION: fn_21124
unsigned int CStoreSearchMgr2::GeneratorSSI_ID()
{
	++m_SSI_ID;
	if (m_SSI_ID > 200000000)
		m_SSI_ID = 1;
	return m_SSI_ID;
}

// OFFSET: 0x0074205D
// FUNCTION: fn_21125
CData CStoreSearchMgr2::GetMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID)
{
	return m_StoreData.GetMCStore(in_MapID, in_ITID, in_SSI_ID);
}

// OFFSET: 0x00741F69
// FUNCTION: fn_21118
void CStoreSearchMgr2::InsertMCStore(int in_MapID, const CData& in_Data)
{
	m_StoreData.InsertMCStore(in_MapID, in_Data);
}

// OFFSET: 0x00741F5D
// FUNCTION: fn_21117
void CStoreSearchMgr2::InsertBuyingStore(int in_MapID, const CData& in_Data)
{
	m_StoreData.InsertBuyingStore(in_MapID, in_Data);
}

// results found before keep the old count; an item sold out goes from them too
// OFFSET: 0x00742454
// FUNCTION: fn_21135
void CStoreSearchMgr2::UpdateMCStore(int in_MapID, unsigned int in_SSI_ID, short in_Count)
{
	m_StoreData.UpdateMCStore(in_MapID, in_SSI_ID, in_Count);
	if (0 >= in_Count)
		m_SearchedData.DeleteBySSI_ID(in_SSI_ID);
}

// OFFSET: 0x00742425
// FUNCTION: fn_21134
void CStoreSearchMgr2::UpdateBuyingStore(int in_MapID, unsigned int in_SSI_ID, short in_Count)
{
	m_StoreData.UpdateBuyingStore(in_MapID, in_SSI_ID, in_Count);
	if (0 >= in_Count)
		m_SearchedData.DeleteBySSI_ID(in_SSI_ID);
}

// OFFSET: 0x00741FED
// FUNCTION: fn_21121
void CStoreSearchMgr2::DeleteMCStore(int in_MapID, unsigned int in_AID)
{
	m_StoreData.DeleteMCStore(in_MapID, in_AID);
	m_SearchedData.DeleteByAID(in_AID);
}

// OFFSET: 0x00741FC9
// FUNCTION: fn_21120
void CStoreSearchMgr2::DeleteBuyingStore(int in_MapID, unsigned int in_AID)
{
	m_StoreData.DeleteBuyingStore(in_MapID, in_AID);
	m_SearchedData.DeleteByAID(in_AID);
}

// OFFSET: 0x0074212E
// FUNCTION: fn_21128
void CStoreSearchMgr2::InsertRequest(const CRequestData& in_Request)
{
	m_Request.InsertData(in_Request);
}

// OFFSET: 0x00742180
// FUNCTION: fn_21130
bool CStoreSearchMgr2::PossibleTime(unsigned int in_AID)
{
	return m_SearchedData.PossibleTime(in_AID);
}

// OFFSET: 0x00742011
// FUNCTION: fn_21122
void CStoreSearchMgr2::DeleteSearchData(unsigned int in_AID)
{
	m_SearchedData.DeleteDataFromReqAID(in_AID);
	m_SearchedData.DeleteSearchInfo(in_AID);
}

// OFFSET: 0x00742097
// FUNCTION: fn_21126
std::vector<ResultItemInfo> CStoreSearchMgr2::GetSearchingData(unsigned int in_AID , int in_Count)
{
	return m_SearchedData.SearchData(in_AID , in_Count);
}

// OFFSET: 0x0074233D
// FUNCTION: fn_21132
int CStoreSearchMgr2::Search(const CRequestData& in_Request)
{
	if (m_SearchedData.GetCurSearchingDataCnt(in_Request.ReqAID) > 0)
		m_SearchedData.DeleteDataFromReqAID(in_Request.ReqAID);
	if (in_Request.StoreType != STORE_TYPE_VENDING && in_Request.StoreType != STORE_TYPE_BUYING)
		return 0;
	if ((in_Request.SearchType & CRequestData::SEARCH_ITEM) == 0)
		return 0;
	std::vector<CData> found = m_StoreData.Search(in_Request);
	if (found.size() != 0)
	{
		m_SearchedData.InsertData(in_Request.ReqAID, found);
		m_SearchedData.SetSearchingInfo(in_Request.ReqAID, in_Request.StoreType);
		m_SearchedData.Sort(in_Request.ReqAID);
	}
	return (int)found.size();
}

// OFFSET: 0x007420CE
// FUNCTION: fn_21127
tagPOINTS CStoreSearchMgr2::GetStorePos(unsigned int in_ReqAID, int in_MapID, ITEMID in_ITID,
	unsigned int in_SSI_ID)
{
	unsigned char StoreType = m_SearchedData.GetSearchingStoretype(in_ReqAID);
	if (StoreType == STORE_TYPE_VENDING)
		return m_StoreData.GetMCStorePos(in_MapID, in_ITID, in_SSI_ID);
	if (StoreType == STORE_TYPE_BUYING)
		return m_StoreData.GetBuyingStorePos(in_MapID, in_ITID, in_SSI_ID);
	tagPOINTS pos;
	pos.x = -1;
	pos.y = -1;
	return pos;
}

// OFFSET: 0x0074213A
// FUNCTION: fn_21129
bool CStoreSearchMgr2::IsExistSSI_ID(unsigned int in_ReqAID, int in_MapID, ITEMID in_ITID,
	unsigned int in_SSI_ID)
{
	unsigned char StoreType = m_SearchedData.GetSearchingStoretype(in_ReqAID);
	if (StoreType == STORE_TYPE_VENDING)
		return m_StoreData.IsExistMCStore(in_MapID, in_ITID, in_SSI_ID);
	if (StoreType == STORE_TYPE_BUYING)
		return m_StoreData.IsExistBuyingStore(in_MapID, in_ITID, in_SSI_ID);
	return false;
}

// Runs the next search and sends the first page of its results: header and items in one packet (CSSIMgr::Proc sent
// two). Nothing found: the empty page, then the failure.
// OFFSET: 0x0074218C
// FUNCTION: fn_21131
void CStoreSearchMgr2::Proc()
{
	std::pair<bool, CRequestData> next = m_Request.GetData();
	if (!next.first)
		return;
	const CRequestData& request = next.second;
	CPC* pc = (CPC*)InstanceCCharacterMgr()->FindCharacter(request.ReqAID, PC_TYPE);
	if (pc == NULL)
		return;
	int limit = pc->m_SSI_LimitSearchCnt;
	if (limit <= 0)
	{
		SendFailedPakcet(request.ReqAID, 2);
		return;
	}
	pc->m_SSI_LimitSearchCnt = limit - 1;
	int count = Search(request);
	std::vector<ResultItemInfo> result = GetSearchingData(request.ReqAID , 10);
	const int packetSize = (int)(result.size() * sizeof(ResultItemInfo) + sizeof(PACKET_SSI_RESULT));
	PACKET_SSI_RESULT* packet = (PACKET_SSI_RESULT*)_malloca(packetSize);
	if (packet != NULL)
	{
		const int size = (int)(result.size() * sizeof(ResultItemInfo));
		packet->PacketType = HEADER_ZC_SEARCH_STORE_INFO_ACK;
		packet->HasNext = count > 10;
		packet->Remaining = (unsigned char)(limit - 1);
		packet->First = result.size() > 0;
		if (!result.empty())
			memcpy_s(packet + 1, packetSize - sizeof(PACKET_SSI_RESULT), &result[0], size);
		packet->PacketLength = (short)(sizeof(PACKET_SSI_RESULT) + size);
		InstanceCCharacterMgr()->SendMsg(NULL, request.ReqAID, CM_SEND_PACKET, packet->PacketLength, (int)packet, 0,
			MSGpar::CVar());
		if (result.size() == 0)
			SendFailedPakcet(request.ReqAID, 0);
		_freea(packet);
	}
}
}
