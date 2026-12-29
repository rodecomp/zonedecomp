// CPCStoreItemIV (PCStoreItemIV.cpp, base build PDB): the storage's items, a CPCItemInventory; removing items
// sends the storage's update packet through the owner.
#pragma once
#include "AegisBuilds.h"
#include "PCItemInventory.h"
#include <string>

class CPCAchievementMgr;
class CPCStoreItemIV : public CPCItemInventory
{
public:
	CPCStoreItemIV();
	virtual ~CPCStoreItemIV();
	virtual void Init();
	virtual int Delete(short index, short count);
	virtual CARItemPtr Remove(short index, short count);
	int IsOpen();
	virtual void Reset();
	void SetStoreOpenFlag(int flag) { m_isStoreOpen = flag; }
	// names ours; ASB6 inlines them, 0x43b2c6 (GetStoreName) and 0x4a7881 (SetStoreName) excepted
	// OFFSET: 0x0048B4F1
	// FUNCTION: fn_03978
	std::string GetStoreName() const { return m_storeName; }
	// OFFSET: 0x00503952
	// FUNCTION: fn_05709
	void SetStoreName(const std::string in_Name) { m_storeName = in_Name; }
	int GetStoreNumber() const { return m_storeNumber; }
	void SetStoreNumber(const int in_Number) { m_storeNumber = in_Number; }
	// names ours
	void UpdateAchievementOnOpen(CPCAchievementMgr& in_List) const;  // 0x53333c
	int GetCardCount() const;  // 0x53340b
	int GetKindCount() const;  // 0x53343a
private:
	int m_isStoreOpen;  // +0x20
	// an account has several storages: the second key of the storage's procedures (usp_getstore) and its name
	int m_storeNumber;  // +0x24: 1 unless the script asks for another one
	std::string m_storeName;  // +0x28: heads ZC_STORE_ITEMLIST_*_V5
};
