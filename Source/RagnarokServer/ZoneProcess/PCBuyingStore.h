// CPCBuyingStore: a character's buying store (PCBuyingStore.cpp, base build PDB): its name, money limit and the items
// it buys (each with its SSI_ID in the search store item list). CPCItemInventoryMgr owns one.
#pragma once
#include "AegisBuilds.h"  // ITEMID

#include <map>
#include <vector>
#include <utility>

#pragma pack(push, 1)
struct BUYING_STORE_ITEMLIST
{
	int price;
	short count;
	unsigned char type;
	ITEMID ITID;

	BUYING_STORE_ITEMLIST() : price(0), count(0), type(0), ITID(0) {}
	BUYING_STORE_ITEMLIST(const ITEMID in_ITID, const int in_price, const short in_count,
		const unsigned char in_type)
		: price(in_price), count(in_count), type(in_type), ITID(in_ITID)
	{
	}
};
#pragma pack(pop)

struct BUYINGSTORE_ITEMEXTRA_INFO
{
	unsigned long SSI_ID;
};

class CPCBuyingStore
{
public:
	enum
	{
		MAX_BUYING_STORE_ITEM = 5,
	};
	typedef std::vector<BUYING_STORE_ITEMLIST> vITEMLIST;

	CPCBuyingStore();
	~CPCBuyingStore();

	void Init();
	void Reset();
	void CreateStore(const char* storeName, const int nMoney);
	bool SetItem(const ITEMID ITID, const int price, const short count, const unsigned char type);
	void SubItmeCount(const ITEMID ITID, const int subcount);
	const char* GetStoreName() { return m_StoreName; }
	const int GetLimitMoney() { return m_nLimitMoney; }
	bool IsStoreOpen() { return m_isStoreOpen; }
	const unsigned long GetID() { return m_ID; }
	const int GetListSize() { return (int)m_ItemList.size(); }
	const unsigned long SubLimitMoney(const int money)
	{
		m_nLimitMoney -= money;
		return m_nLimitMoney;
	}
	const bool IsTradeBuyingStore(const int money);
	const int GetPrice(const ITEMID ITID) const;
	const vITEMLIST& GetItemList() { return m_ItemList; }
	vITEMLIST::const_iterator List_begin() { return m_ItemList.begin(); }
	vITEMLIST::const_iterator List_end() { return m_ItemList.end(); }
	const std::pair<int, short> GetPriceAndCnt(const ITEMID ITID) const;
	const unsigned int GetSSI_ID(const ITEMID ITID);

private:
	void DeleteExtraInfo(short ITID);

	std::map<ITEMID, BUYINGSTORE_ITEMEXTRA_INFO> m_item_extraInfo;
	char m_StoreName[80];
	friend class CPC;  // ours: reads m_isStoreOpen
	bool m_isStoreOpen;
	unsigned long m_ID;
	int m_nLimitMoney;
	static unsigned long m_GeratorID;
	vITEMLIST m_ItemList;
};
