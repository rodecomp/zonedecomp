// CPCBodyItemIV: the body's items (base build: PCBodyItemIV.obj).
#include <algorithm>
#include "AegisChanges.h"
#include "PCBodyItemIV.h"
#include "IVItItem.h"
#include "ITPMgr.h"
#include "ITP.h"
#include "PCItemInventoryMgr.h"
#include "ZoneEnums.h"
#include "RuneItemInfo.h"

extern CITPMgr g_itpMgr;

// The constructor leaves m_questItemCount alone (base 0x4c0c73); Init and Reset clear it (base 0x4c3a45, 0x4c39bb, ICF
// twins of the other *ItemIV classes' Init and Reset). A pool PC's memory is reused heap in the base build too, so the
// count is only valid after CPCItemInventoryMgr::Init.

// OFFSET: 0x0052E43F
// FUNCTION: fn_06341
CPCBodyItemIV::CPCBodyItemIV()
{
}

// OFFSET: 0x0052E46B
// FUNCTION: fn_06342
CPCBodyItemIV::~CPCBodyItemIV()
{
}

// OFFSET: 0x0052E83A
// FUNCTION: fn_06350
void CPCBodyItemIV::Init()
{
	m_questItemCount = 0;
	CPCItemInventory::Init();
}

// OFFSET: 0x0052E843
// FUNCTION: fn_06351
void CPCBodyItemIV::Reset()
{
	m_questItemCount = 0;
	CPCItemInventory::Reset();
}

// OFFSET: 0x0052E7FA
// FUNCTION: fn_06348
int CPCBodyItemIV::GetSize()
{
	return (int)m_itemData.size() - m_questItemCount;
}

// OFFSET: 0x0052E4CF
// FUNCTION: fn_06344
IVItItem* CPCBodyItemIV::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	if (item == NULL)
		return NULL;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
		return NULL;
	bool isNewQuestItem = false;
	const unsigned short type = itp->GetType();
	switch (type)
	{
	case TYPE_ARROW:
	case TYPE_AMMO:
	case TYPE_THROWWEAPON:
	case TYPE_CANNONBALL:
	{
		IVItItem* arrow = m_owner->GetEquipedArrow();
		if (arrow != NULL && item->m_ID == arrow->m_ID)
		{
			item->m_index = arrow->GetIndex();
			return m_owner->Add(item, 4, 0x8000, 1, 0);
		}
		break;
	}
	case TYPE_QUEST:
		if (SearchItemByID(item->m_ID, false) == NULL)
		{
			if (m_questItemCount >= 1000)
				return NULL;
			isNewQuestItem = true;
		}
		break;
	}
	IVItItem* added = CPCItemInventory::Add(item, par1, isIndexChangable);
	if (added != NULL)
	{
		if (type == TYPE_QUEST && isNewQuestItem == true)
			++m_questItemCount;
		m_owner->HireItemCheckAdd(BODY, added);
	}
	return added;
}

// OFFSET: 0x0052E807
// FUNCTION: fn_06349
int CPCBodyItemIV::IdentifyItem(short index)
{
	IVItItem* item = SearchItemByIndex(index);
	if (item != NULL && item->GetType() == INVENTORYITEMTYPE_EQUIPITEM && !item->m_isIdentified)
	{
		item->m_isIdentified = true;
		return 1;
	}
	return 0;
}

// OFFSET: 0x0052E601
// FUNCTION: fn_06345
int CPCBodyItemIV::Delete(short index)
{
	IVItItem* item = SearchItemByIndex(index);
	if (item == NULL)
		return 0;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
		return 0;
	if (TYPE_QUEST == itp->GetType())
	{
		if (--m_questItemCount < 0)
			m_questItemCount = 0;
	}
	return CPCItemInventory::Delete(index);
}

// OFFSET: 0x0052E650
// FUNCTION: fn_06346
int CPCBodyItemIV::Delete(short index, short count)
{
	IVItItem* item = SearchItemByIndex(index);
	if (item == NULL)
		return 0;
	CITP* itp = g_itpMgr.GetITP(item->m_ID);
	if (itp == NULL)
		return 0;
	if (TYPE_QUEST == itp->GetType() && item->m_count == count)
	{
		if (--m_questItemCount < 0)
			m_questItemCount = 0;
	}
	return CPCItemInventory::Delete(index, count);
}

// the items of this list that appear more than once (by ITID) and aren't unique ones: their indexes
// OFFSET: 0x0052E6AD
// FUNCTION: fn_06347
std::vector<short> CPCBodyItemIV::GetIsMergeItemList() const
{
	struct Entry
	{
		ITEMID ITID;
		short index;
		// INLINED
		Entry(ITEMID in_ITID, short in_index) : ITID(in_ITID), index(in_index) {}
	};
	std::vector<Entry> entries;
	std::vector<short> result;
	for (std::vector<CARItemPtr>::const_iterator it = m_itemData.begin(); it != m_itemData.end(); ++it)
	{
		IVItItem* item = *it;
		if (g_runeItemInfo.GetRuneItemMaxCount(item->m_ID) > 0)
			continue;
		if (item->GetType() != INVENTORYITEMTYPE_NORMALITEM && item->GetType() != INVENTORYITEMTYPE_NORMALARROWITEM)
			continue;
		if (item->m_hire_expire_date > 0)
			continue;
		if (g_NotDisappearAfterUsingItemList.IsPartOfItemList(item->GetID()))
			continue;
		entries.push_back(Entry(item->GetID(), item->GetIndex()));
	}
	for (std::vector<Entry>::iterator it = entries.begin(); it != entries.end(); ++it)
	{
		const ITEMID ITID = it->ITID;
		if (std::count_if(entries.begin(), entries.end(), [ITID](const Entry& entry) { return entry.ITID == ITID; }) > 1)
			result.push_back(it->index);
	}
	return result;
}

