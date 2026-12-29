// CSimpleCashShopScript: the simple cash shop's tabs (SimpleCashItemShopScript.cpp, base build PDB), read from
// SimpleCashShopScript.lua, whose main() calls add_cash_item(tab, item name, price) per item. Members as the base
// build's PDB declares them; parameter names are ours.
#pragma once
#include <map>
#include <vector>
#include <functional>
#include <set>
#include "AegisBuilds.h"

#pragma pack(push, 1)
struct CASH_ITEM_LIST2
{
	bool operator==(const CASH_ITEM_LIST2& in_rhs) { return item_id == in_rhs.item_id; } // the PDB's; GetPrice's std::find
	CASH_ITEM_LIST2(ITEMID in_item_id, int in_price) : item_id(in_item_id), price(in_price) {}

	ITEMID item_id;
	int price;
};
#pragma pack(pop)

class CSimpleCashShopScript
{
public:
	bool isOK() const { return m_bOK; }
	void Add(const int tab, ITEMID ITID, int price);
	int GetLastTab() const { return m_map.empty() ? 0 : m_map.begin()->first; }  // name ours, inline in 0x4599e7
	const std::vector<CASH_ITEM_LIST2>& GetTab(int tab);
	int GetPrice(short tab, int ITID);
	static bool CreateInstance();
	static void DestroyInstance();
	static CSimpleCashShopScript* GetObj() { return m_cpSelf; }
private:
	CSimpleCashShopScript();
	~CSimpleCashShopScript();
	bool Create();
	bool Init();

	std::map<short, std::vector<CASH_ITEM_LIST2>, std::greater<short> > m_map;
	std::set<__int64> m_itemIDs;  // +8, name ours: filled (0x6a5276), read nowhere
	bool m_bOK;

	static CSimpleCashShopScript* m_cpSelf;
};
