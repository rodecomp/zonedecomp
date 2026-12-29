// CMobileEvent: a player's mobile event rewards (zeny, items, coupons), loaded from the DB when first asked and
// deleted in it as the player takes them (MobileEvent.cpp, base build PDB). CPC's member; the script's functions ask
// it by the reward's number in the list (counted from 1).
#pragma once
#include <string>
#include <vector>
#include "MEventDB.h"

class CMobileEvent
{
public:
	std::vector<_MEventItemInfo> m_zenyList;
	std::vector<_MEventItemInfo> m_itemList;
	std::vector<_MEventItemInfo> m_couponList;
	bool m_isLoaded;  // +0x34
	int m_GID;
	int m_AID;
	CMobileEvent();
	virtual ~CMobileEvent();
	void Init(const int in_AID, const int in_GID);
	bool GetMEventZeny(const int in_Index, int& out_Money);
	bool GetMEventItem(const int in_Index, int& out_ItemID, short& out_Count);
	void GetMEventZenyName(const int in_Index, std::string& out_Name);
	void GetMEventItemName(const int in_Index, std::string& out_Name);
	void GetMEventItemID(const int in_Index, int& out_ItemID);
	bool Load(const int in_AID);
	bool DeleteMEventZeny(int in_Index);
	bool DeleteMEventItem(int in_Index);
	bool ReLoad(const int in_AID);
	int CheckExpireTime(const unsigned short in_Year, const unsigned short in_Month, const unsigned short in_Day);
};
