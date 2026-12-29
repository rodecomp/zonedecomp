// CSSIList: the search store item list (SSIList.cpp, base build PDB): the items of the open stores by store type (0
// the vending stores, 1 the buying stores), by map and by ITID, and the searches on them (CSearchingSSIList). CSSIMgr
// owns one; CPCItemInventoryMgr adds and removes the stores' items.
#pragma once
#include "AegisBuilds.h"  // ITEMID

#include <map>
#include <memory>
#include <vector>
#include "SearchingSSIList.h"
#include "SSIReqList.h"

class CSSIList
{
public:
	enum
	{
		STORE_TYPE_MAX = 2,
	};

	CSSIList();
	virtual ~CSSIList();

	void InsertData(const unsigned char StoreType, const int MapID, std::tr1::shared_ptr<AllocSSIListInfoData> Data);
	void UpdateData(const unsigned char StoreType, const int MapID, const unsigned int SSI_ID, const short Count);
	void DeleteData(const unsigned char StoreType, const int MapID, const unsigned int AID);
	int SearchData(const SSIRequest& Request);
	const tagPOINTS GetStorePos(const unsigned int ReqAID, const int MapID, const ITEMID ITID,
		const unsigned int SSI_ID);
	void DeleteSearchData(const unsigned int AID);
	void GetSearchingData(const unsigned int AID, std::vector<ResultItemInfo>& rOut_list, const int Size);
	const int GetSearchingStoretype(const unsigned int AID) { return m_SearchingList.GetSearchingStoretype(AID); }
	const int GetCurSeachingDataCnt(const unsigned int AID) { return m_SearchingList.GetCurSearchingDataCnt(AID); }
	const bool PossibleTime(const unsigned int AID) { return m_SearchingList.PossibleTime(AID); }
	const int GetSize();
	bool IsExistSSI_ID(const unsigned int ReqAID, const int MapID, const ITEMID ITID, const unsigned int SSI_ID);
	const unsigned int GeneratorSSI_ID();
	void Output();

private:
	typedef std::multimap<ITEMID, std::tr1::shared_ptr<AllocSSIListInfoData> > ITEMLIST;
	typedef std::map<int, ITEMLIST> MAPLIST;

	MAPLIST m_List4[STORE_TYPE_MAX];
	CSearchingSSIList m_SearchingList;
	unsigned int m_SSI_ID;
};
