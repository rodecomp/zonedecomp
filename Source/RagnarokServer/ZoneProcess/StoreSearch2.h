// The search store of ASB6 (and ASB7): STORE_SEARCH2::CStoreSearchMgr2 replaces CSSIMgr, CSSIList and
// CSearchingSSIList. A store's item is a plain value (CData) now: the open stores' items are held by map and ITID in
// CStoreSearchData2, one searcher's results are a copy of them in CSerachedData2, and the searches wait in
// CStoreSerachRequest2. Class and namespace names are the target's (RTTI), its spelling included; member names are
// ours. StoreSearch2Asb6.inc holds the functions.
#pragma once
#include "AegisBuilds.h"  // ITEMID

#include <queue>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "SSIListBase.h"       // ResultItemInfo, the packet form of a result
#include "SearchingSSIList.h"  // SearchingInfo
#include "SSIReqList.h"

namespace STORE_SEARCH2
{
	enum
	{
		STORE_TYPE_VENDING = 0,
		STORE_TYPE_BUYING = 1,
		STORE_TYPE_NONE = 99,  // the searcher has no search
	};

	// one item of an open store
	class CData
	{
	public:
		// OFFSET: 0x00428D97
		// FUNCTION: fn_01302
		CData() { Clear(); }  // 0x428d97
		// OFFSET: 0x004292E7
		// FUNCTION: fn_01322
		virtual ~CData() {}

		void Clear();  // 0x42955c, name ours
		ResultItemInfo ToResultItemInfo() const;
		CData& operator=(const CData& other);

		unsigned int SSI_ID;           // +4
		unsigned int AID;              // +8
		std::string StoreName;         // +0xc
		short x;                       // +0x28
		short y;                       // +0x2a
		int price;                     // +0x2c
		ITEMID ITID;           // +0x30
		unsigned char ItemType;        // +0x32
		unsigned short count;          // +0x34
		unsigned char refiningLevel;   // +0x36
		EQUIPSLOTINFO CardSlot;        // +0x37
		unsigned char randomOption[25];  // +0x49, name ours: the item's random options
		__int64 m_unknown68;  // Clear (0x42955c) zeroes these two; no reader found
		__int64 m_unknown70;
	};

	// one search
	class CRequestData
	{
	public:
		enum
		{
			SEARCH_ITEM = 1,
			SEARCH_CARD = 2,
			SEARCH_PRICE = 4,
			SEARCH_PRICE_MIN = 8,
			SEARCH_PRICE_MAX = 0x10,
			SEARCH_PRICE_BOTH = 0x20,
		};

		CRequestData();
		virtual ~CRequestData();

		void Clear();
		// false without an ITID to look for: the request then finds nothing
		bool Set(unsigned int in_MaxPrice, unsigned int in_MinPrice, unsigned int in_ReqAID, unsigned char in_StoreType,
			unsigned int in_MapID, const ITEMID* in_pITIDList, unsigned char in_ITIDCount,
			const ITEMID* in_pCardList, unsigned char in_CardCount);
		void InsertITIDList(const ITEMID* in_pITIDList, int in_ITIDCount);
		void InsertCardList(const ITEMID* in_pCardList, int in_CardCount);

		std::vector<ITEMID> ITIDList;  // +4
		/* 0010 */ std::vector<ITEMID> CardList;
		unsigned int MaxPrice;                 // +0x24
		unsigned int MinPrice;                 // +0x28
		unsigned int SearchType;               // +0x2c
		unsigned int ReqAID;                   // +0x30
		unsigned char StoreType;               // +0x34
		unsigned int MapID;                    // +0x38
	};

	// the found items not sent yet, by the searcher's AID, and each searcher's store type and next search time
	class CSerachedData2
	{
	public:
		CSerachedData2();
		virtual ~CSerachedData2();

		void InsertData(unsigned int in_AID, const std::vector<CData>& in_List);
		std::vector<ResultItemInfo> SearchData(unsigned int in_AID , int in_Count);  // takes the next page
		void DeleteBySSI_ID(unsigned int in_SSI_ID);
		void DeleteByAID(unsigned int in_AID);
		void DeleteDataFromReqAID(unsigned int in_AID);
		void DeleteSearchInfo(unsigned int in_AID);
		int GetCurSearchingDataCnt(unsigned int in_AID);
		unsigned char GetSearchingStoretype(unsigned int in_AID);
		void SetSearchingInfo(unsigned int in_AID, unsigned char in_StoreType);
		bool PossibleTime(unsigned int in_AID);
		void Sort(unsigned int in_AID);

	private:
		std::map<unsigned int, std::vector<CData> > m_List;         // +4
		std::map<unsigned int, SearchingInfo> m_SearchingInfoList;  // +0x14
	};

	// the items of the open stores, by map and ITID
	class CStoreSearchData2
	{
	public:
		typedef std::multimap<ITEMID, CData> ITEMLIST;
		typedef std::map<int, ITEMLIST> MAPLIST;

		CStoreSearchData2();
		virtual ~CStoreSearchData2();

		void InsertMCStore(int in_MapID, const CData& in_Data);
		void InsertBuyingStore(int in_MapID, const CData& in_Data);
		void UpdateMCStore(int in_MapID, unsigned int in_SSI_ID, short in_Count);
		void UpdateBuyingStore(int in_MapID, unsigned int in_SSI_ID, short in_Count);
		void DeleteMCStore(int in_MapID, unsigned int in_AID);
		void DeleteBuyingStore(int in_MapID, unsigned int in_AID);
		CData GetMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);  // 0x741466, name ours
		tagPOINTS GetMCStorePos(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		tagPOINTS GetBuyingStorePos(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		bool IsExistMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		bool IsExistBuyingStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		std::vector<CData> Search(const CRequestData& in_Request);

	private:
		MAPLIST m_MCStoreList;      // +4
		MAPLIST m_BuyingStoreList;  // +0x14
	};

	// the searches to run, first in first out
	class CStoreSerachRequest2
	{
	public:
		CStoreSerachRequest2();
		virtual ~CStoreSerachRequest2();

		void InsertData(const CRequestData& in_Request);
		std::pair<bool, CRequestData> GetData();  // first: false when there is none

	private:
		std::queue<CRequestData> m_Queue;  // +4
	};

	class CStoreSearchMgr2
	{
	public:
		static bool CreateInstance();
		static void DestroyInstance();
		static CStoreSearchMgr2* GetObj() { return m_pSelf; }

		unsigned int GeneratorSSI_ID();
		void InsertMCStore(int in_MapID, const CData& in_Data);
		void InsertBuyingStore(int in_MapID, const CData& in_Data);
		void UpdateMCStore(int in_MapID, unsigned int in_SSI_ID, short in_Count);
		void UpdateBuyingStore(int in_MapID, unsigned int in_SSI_ID, short in_Count);
		void DeleteMCStore(int in_MapID, unsigned int in_AID);
		void DeleteBuyingStore(int in_MapID, unsigned int in_AID);
		// a copy of an open vending store's item, empty when it isn't there (0x74205d, name ours)
		CData GetMCStore(int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		void InsertRequest(const CRequestData& in_Request);
		void DeleteSearchData(unsigned int in_AID);
		bool PossibleTime(unsigned int in_AID);
		int GetCurSearchingDataCnt(unsigned int in_AID) { return m_SearchedData.GetCurSearchingDataCnt(in_AID); }
		unsigned char GetSearchingStoretype(unsigned int in_AID) { return m_SearchedData.GetSearchingStoretype(in_AID); }
		std::vector<ResultItemInfo> GetSearchingData(unsigned int in_AID , int in_Count);
		tagPOINTS GetStorePos(unsigned int in_ReqAID, int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		bool IsExistSSI_ID(unsigned int in_ReqAID, int in_MapID, ITEMID in_ITID, unsigned int in_SSI_ID);
		void Proc();

	private:
		CStoreSearchMgr2();
		virtual ~CStoreSearchMgr2();

		int Search(const CRequestData& in_Request);

		CSerachedData2 m_SearchedData;   // +4
		CStoreSearchData2 m_StoreData;   // +0x28
		CStoreSerachRequest2 m_Request;  // +0x4c
		unsigned int m_SSI_ID;           // +0x68
		bool m_isOK;                     // +0x6c

		static CStoreSearchMgr2* m_pSelf;  // target 0x860bd8
	};
}
