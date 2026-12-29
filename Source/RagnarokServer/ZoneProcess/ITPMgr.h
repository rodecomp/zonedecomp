// CITPMgr: the item manager (ITPMgr.cpp, base build PDB): every item type's properties (CITP, ITP.h) read from the
// script database by type, found by ITID and by name; the effect names, the combination items, the scroll items.
// CItemList, CBuyingStoreItemList and CItemListV2 are the item lists ITPMgr.cpp reads too. Members as the base
// build's PDB declares them; parameter names are ours.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include "InventoryItemType.h"
#include "ODBC.h"
#include "FuncResult.h"
#include <map>
#include <set>
#include <string>
#include <vector>

class CITP;


class CITPMgr  // no connection of its own (pooled sessions)
{
public:
	// --- items42 additions ---
	friend class CPCItem;
	CITPMgr();
	virtual ~CITPMgr();
	bool Save(const char* fileName);
	void Init();
	void LoadITP();
	CITP* GetITP(ITEMID ITID);
	CITP* FindITP(const ITEMID in_ITID) const;
	enumInventoryItemType GetInventoryItemType(ITEMID ITID);
	unsigned long GetEffectID(const char* name);
	ITEMID GetITID(const char* name);
	int FindITID(const char* name, unsigned long* ITID);
	short GetItemWeight(ITEMID ITID);
	int IsApparel(ITEMID ITID);
	bool IsCard(const ITEMID in_ITID);  // 0x6faffa, name ours
	bool IsShadowLocation(unsigned long in_Location) const;  // 0x6fb0eb, name ours
	const char* GetCombiItemName(const ITEMID in_ITID) const;  // 0x6f8eb7, name ours: of LoadCombiItemList's numbers
	int IsCashPointItem(ITEMID ITID);
	char* GetItemName(ITEMID ITID);
	bool IsScrollItem(ITEMID ITID);
	const bool IsCostumeItem(unsigned long location) const;
private:
	void GetQuest();
	void GetArmor(unsigned long type);
	void GetCannonball();
	void GetArrow();
	void GetAmmo();
	void GetGun();
	void GetWeapon();
	void GetBothhand();
	void GetBow();
	void GetEvent();
	void GetSpecial();
	void GetHeal();
	void GetCard();
	void GetCashPointItem();
	bool GetThrow();
	void LoadItemMoveInfo();
	bool LoadCashItemList();
	int LoadCombiItemList(const char* fileName);
	void LoadScrollItemList();
	void LoadItemBindOnEquip();
	int AddITP(CITP* itp);
	bool OnReCheckItemID();  // 0x6fbc32: every item of the script database has the number its name gives

	std::map<ITEMID, CITP*> m_itp;
	std::map<std::string, ITEMID> m_itemName;
	std::map<std::string, unsigned long> m_effect;
	std::map<int, std::vector<ITEMID> > m_combiItem;
	std::map<int, ITEMID> m_scrollItem;
	std::map<int, std::string> m_combiItemName;  // +0x2c, name ours: the names of the item lists from 2000000000 up
};

class CItemList
{
public:
	CItemList();
	~CItemList();

	void LoadFromFile(const char* fileName, int version);
	int GetNth(int n);

	int m_itemNum;
	int m_itemArray[1000];
};

class CBuyingStoreItemList
{
public:
	bool OpenFileBuyingStoreItemList();
	bool IsPossibleTradeItem(ITEMID ITID);

private:
	std::set<ITEMID> m_BuyingStoreItemList;
};

class CItemListV2
{
public:
	CItemListV2();
	~CItemListV2();

	FUNC_RESULT Load(const char* fileName);  // 0x6fb0fc
	bool IsPartOfItemList(ITEMID ITID);

private:
	std::set<ITEMID> m_ItemList;
};

extern CITPMgr g_itpMgr;
extern CItemListV2 g_NotDisappearAfterUsingItemList;
extern CBuyingStoreItemList g_BuyingStoreItemList;
