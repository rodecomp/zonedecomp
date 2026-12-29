// CImitationInventory: would these items still go into the player's inventory? It counts the weight and the places that
// they would take. ASB7 only (the cash shop, the attendance and other mails, packages: 0x42d31b, 0x430d3f, 0x43680e, 0x492060,
// 0x49284e, 0x516f8b). The class name is Gravity's (RTTI), the members' are ours.
#pragma once
#include "AegisBuilds.h"

#include <vector>

class CPCItemInventoryMgr;

class CImitationInventory  // 0x20 bytes
{
public:
	enum enumResult
	{
		RESULT_OK = 1,
		RESULT_WEIGHT = 2,
		RESULT_PLACE = 3,
		RESULT_RUNE_COUNT = 4,  // more of a rune than one may have
		RESULT_COUNT = 5  // more than 30000 of an item
	};
	struct lcItem  // 0x18 bytes
	{
		int ITID;
		int Count;
		__int64 UniqueID;
		int HireExpireDate;  // +0x10: a rental item always takes a place of its own
		int MakerGID = 0;  // +0x14: card slots 2 and 3 of a named item

		// OFFSET: 0x004452B2
		// FUNCTION: fn_02227
		bool operator==(const lcItem& in_rhs) const  // 0x4452b2
		{
			return ITID == in_rhs.ITID && UniqueID == in_rhs.UniqueID && MakerGID == in_rhs.MakerGID && HireExpireDate == 0
				&& in_rhs.HireExpireDate == 0;
		}
	};

	CImitationInventory(CPCItemInventoryMgr& in_Inventory, const int in_MaxWeight, const int in_MaxCount,
		const std::vector<lcItem>& in_List);  // 0x47b2a5
	virtual ~CImitationInventory() {}
	int GetResult() const { return m_Result; }

private:
	void Add(lcItem in_Item);  // 0x47b330
	int Check(const int in_MaxWeight, const int in_MaxCount) const;  // 0x47b434

	CPCItemInventoryMgr& m_Inventory;  // +0x4
	int m_Weight;  // +0x8
	int m_Count;  // +0xc: the places
	std::vector<lcItem> m_List;  // +0x10
	int m_Result;  // +0x1c
};

// CImitationExchangeInventory: would this item still fit in the player's own side of the exchange window? The class name is
// Gravity's (RTTI), the members' are ours.
class CImitationExchangeInventory  // 0x1c bytes
{
public:
	enum enumResult
	{
		RESULT_OK = 1,
		RESULT_PLACE = 2  // more than ten places
	};
	typedef CImitationInventory::lcItem lcItem;

	CImitationExchangeInventory(CPCItemInventoryMgr& in_Inventory, const lcItem in_Item);  // 0x4451e8
	virtual ~CImitationExchangeInventory() {}
	int GetResult() const { return m_Result; }

private:
	void Add(const lcItem in_Item);  // 0x445346
	int Check(const lcItem in_Item);  // 0x445390

	CPCItemInventoryMgr& m_Inventory;  // +0x4
	int m_Count;  // +0x8: the places
	std::vector<lcItem> m_List;  // +0xc
	int m_Result;  // +0x18
};
