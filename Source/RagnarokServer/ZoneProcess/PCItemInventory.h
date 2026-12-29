// CPCItemInventory (PCItemInventory.cpp, base build PDB): a character's item list (body, cart, storage, exchange,
// mail...), the base of CPCBodyItemIV and the other *ItemIV classes; m_owner is the CPCItemInventoryMgr that holds
// it. Members as the PDB declares them.
#pragma once
#include "AegisBuilds.h"  // ITEMID
#include <vector>
#include "AegisBuilds.h"
#include "Inventory.h"

class IVItItem;
#include "CRecycleARItemMgr.h"
class CPCItemInventoryMgr;
class CItemDBFmtBuffer;

class CPCItemInventory : public CInventory
{
public:
	CPCItemInventory();
	virtual ~CPCItemInventory();

	virtual void Init();
	virtual IVItItem* Add(CARItemPtr item, int par1, int isIndexChangable);
	virtual int Delete(short index);
	virtual int Delete(short index, short count);
	virtual CARItemPtr Remove(short index, short count);
	void DeleteAll();
	void GetAllItemWithDBFormat(CItemDBFmtBuffer& io_ItemDBFmtBuffer, const bool in_bSetItemType);
	void GetAllNormalItemInfoWithBinaryFormat3(std::vector<unsigned char>& io_vecBuffer) const;
	void GetAllEquipedItemInfoWithBinaryFormat3(std::vector<unsigned char>& io_vecBuffer ) const;
	// FOLDED: fn_00180
	virtual int OnRequest(Request* request) { return 0; }
	void PlusWeight(int weight) { m_weight += weight; }
	void MinusWeight(int weight);
	int GetWeight() { return m_weight; }
	// OFFSET: 0x00436759
	// FUNCTION: fn_01693
	virtual int GetSize() { return (int)m_itemData.size(); }
	int IsAlreadyExist(IVItItem* item);
	void SetOwner(CPCItemInventoryMgr* owner) { m_owner = owner; }
	IVItItem* SearchItemByUniqueIdentityNum(const __int64 in_UID);
	IVItItem* SearchItemByIndex(short index);
	IVItItem* SearchItemByID(ITEMID ITID, bool in_IsIdentified);
	IVItItem* SearchItem(ITEMID ITID, unsigned long GID, const __int64 in_UID);
	IVItItem* SearchItemByID_GID(ITEMID ITID, unsigned long GID);
	std::vector<CARItemPtr>::iterator GetDataBeginIterator() { return m_itemData.begin(); }
	std::vector<CARItemPtr>::iterator GetDataEndIterator() { return m_itemData.end(); }
	CARItemPtr GetFirstItem();
	IVItItem* PeekFirstItem() { return m_itemData.size() != 0 ? (m_itemData.front()).get() : NULL; }
	void SendNotifyQuest();
	virtual void Reset();
	virtual void Clear();  // vt+0x30, ASB6: empties the list and leaves the items allocated

protected:
	CPCItemInventoryMgr* m_owner;
	short m_indexIncrement;
	friend class CPC;  // ours: the cart skills read m_weight
	int m_weight;
	std::vector<CARItemPtr> m_itemData;
};
