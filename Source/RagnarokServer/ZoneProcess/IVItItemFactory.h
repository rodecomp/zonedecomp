// CIVItItemFactory (IVItItemFactory.cpp, base build PDB): the item pools of a character's CPCItemInventoryMgr, one
// CMemoryMgr per item class; AllocInventoryItem takes an item of the ITID's class from its pool, FreeInventoryItem
// gives it back.
#pragma once
#include "../NetLib/MemoryMgr.h"
#include "InventoryItemFactory.h"
#include "IVItItem.h"

class CIVItItemFactory : public CInventoryItemFactory
{
public:
	CIVItItemFactory();
	virtual ~CIVItItemFactory();
	void Init();
	void Reset();
	virtual IVItItem* AllocInventoryItem(ITEMID ID, short count);
	void FreeInventoryItem(InventoryItem* item);

private:
	CMemoryMgr<IVItNormalItem> m_NIMPool;  // +0x4
	CMemoryMgr<IVItNormalArrowItem> m_NAIMPool;  // +0x28
	CMemoryMgr<IVItEquipItem> m_EIMPool;  // +0x4c
	CMemoryMgr<IVItQuestItem> m_QIMPool;  // +0x70
	CMemoryMgr<IVItCashPointItem> m_CPIPool;  // +0x94
};
