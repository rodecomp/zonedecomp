// CCheckUseItemList: the items whose use is limited (those that create items: package and special item scripts).
// Members as the base build's PDB declares them.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <map>

class CCheckUseItemList
{
private:
	CCheckUseItemList();
	~CCheckUseItemList();

public:
	static bool CreateInstance();
	static void DestroyInstance();
	static CCheckUseItemList* GetObj() { return m_self; }

public:
	void AddItemID_Create(ITEMID in_ITID);
	bool IsLimited_Create(ITEMID in_ITID);

private:
	std::map<ITEMID, char> m_createItemList;
	static CCheckUseItemList* m_self;
};
