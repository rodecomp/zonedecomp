// CBroadCastingSpecialItemListMgr (BroadCastingSpecialItemListMgr.cpp, base build PDB): the items whose pickup is
// announced to everyone, read from BroadCastingSpecialItemList.lua's main(), which calls InsertItem({itemID, name}) once
// per item. Members as the PDB declares them; a singleton made by the zone's startup.
#pragma once
#include <set>

struct lua_State;
extern "C" int BroadCastingSpecialItemList_InsertItem(lua_State* L);

class CBroadCastingSpecialItemListMgr
{
public:
	bool InsertItem(const int in_ItemID);
	bool IsBroadCast(int in_ItemID) const;
	static bool CreateInstance();
	static void DestroyInstance();
private:
	friend CBroadCastingSpecialItemListMgr* InstanceCBroadCastingSpecialItemListMgr();
	static CBroadCastingSpecialItemListMgr* m_cpSelf;

	bool m_bOK;
	std::set<int> m_setItem;
	CBroadCastingSpecialItemListMgr();
	~CBroadCastingSpecialItemListMgr();
	bool Init();
};

inline CBroadCastingSpecialItemListMgr* InstanceCBroadCastingSpecialItemListMgr()
{
	return CBroadCastingSpecialItemListMgr::m_cpSelf;
}
