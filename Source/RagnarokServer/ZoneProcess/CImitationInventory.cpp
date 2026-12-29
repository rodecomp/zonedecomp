#include "PC.h"
#include "CImitationInventory.h"

#include "ITPMgr.h"
#include "IVItItem.h"
#include "RuneItemInfo.h"
#include <algorithm>

extern CITPMgr g_itpMgr;
extern CRuneItemInfo g_runeItemInfo;

// OFFSET: 0x0047B2A5
// FUNCTION: fn_03626
CImitationInventory::CImitationInventory(CPCItemInventoryMgr& in_Inventory, const int in_MaxWeight, const int in_MaxCount,
	const std::vector<lcItem>& in_List)
	: m_Inventory(in_Inventory), m_Weight(in_Inventory.GetBodyItemWeight()), m_Count(in_Inventory.GetBodyItemSize()), m_Result(0)
{
	for (std::vector<lcItem>::const_iterator iter = in_List.begin(); iter != in_List.end(); ++iter)
		this->Add(*iter);
	m_Result = this->Check(in_MaxWeight, in_MaxCount);
}

// OFFSET: 0x0047B330
// FUNCTION: fn_03627
void CImitationInventory::Add(lcItem in_Item)
{
	const std::vector<lcItem>::iterator iter = std::find(m_List.begin(), m_List.end(), in_Item);
	if (iter != m_List.end())
	{
		iter->Count += in_Item.Count;
		m_Weight += g_itpMgr.GetItemWeight(in_Item.ITID) * in_Item.Count;
		return;
	}
	if (in_Item.HireExpireDate != 0)
	{
		m_List.push_back(in_Item);
		m_Weight += g_itpMgr.GetItemWeight(in_Item.ITID) * in_Item.Count;
		++m_Count;
		return;
	}
	IVItItem* item = m_Inventory.m_bodyItem.SearchItem(in_Item.ITID, in_Item.MakerGID, in_Item.UniqueID);
	if (item == NULL)
	{
		item = m_Inventory.GetEquipedArrow();
		if (item != NULL && in_Item.ITID == item->GetID())
		{
			m_Weight += g_itpMgr.GetItemWeight(in_Item.ITID) * in_Item.Count;
			in_Item.Count += item->GetCount();
			m_List.push_back(in_Item);
			return;
		}
		m_List.push_back(in_Item);
		m_Weight += g_itpMgr.GetItemWeight(in_Item.ITID) * in_Item.Count;
		++m_Count;
		return;
	}
	m_Weight += g_itpMgr.GetItemWeight(in_Item.ITID) * in_Item.Count;
	in_Item.Count += item->GetCount();
	m_List.push_back(in_Item);
}

// OFFSET: 0x0047B434
// FUNCTION: fn_03628
int CImitationInventory::Check(const int in_MaxWeight, const int in_MaxCount) const
{
	if (in_MaxWeight < m_Weight)
		return RESULT_WEIGHT;
	if (in_MaxCount < m_Count)
		return RESULT_PLACE;
	for (std::vector<lcItem>::const_iterator iter = m_List.begin(); iter != m_List.end(); ++iter)
	{
		if ((unsigned int)iter->Count > 30000)
			return RESULT_COUNT;
		const int runeMax = g_runeItemInfo.GetRuneItemMaxCount(iter->ITID);
		if (runeMax > 0 && iter->Count > runeMax)
			return RESULT_RUNE_COUNT;
	}
	return RESULT_OK;
}

// OFFSET: 0x004451E8
// FUNCTION: fn_02225
CImitationExchangeInventory::CImitationExchangeInventory(CPCItemInventoryMgr& in_Inventory, const lcItem in_Item)
	: m_Inventory(in_Inventory), m_Result(0)
{
	m_Count = 0;
	m_Inventory.ForEachItem(3, [this](CARItemPtr in_cpItem)
	{
		const lcItem item = { (int)in_cpItem->m_ID, in_cpItem->GetCount(), in_cpItem->m_unique_identity_number, in_cpItem->m_hire_expire_date,
			(int)(in_cpItem->m_slotInfo.info[3] << 16 | in_cpItem->m_slotInfo.info[2]) };
		this->Add(item);
	});
	m_Result = this->Check(in_Item);
}

// OFFSET: 0x00445346
// FUNCTION: fn_02229
void CImitationExchangeInventory::Add(const lcItem in_Item)
{
	if (in_Item.HireExpireDate != 0)
	{
		m_List.push_back(in_Item);
		++m_Count;
		return;
	}
	const std::vector<lcItem>::iterator iter = std::find(m_List.begin(), m_List.end(), in_Item);
	if (iter != m_List.end())
	{
		iter->Count += in_Item.Count;
		return;
	}
	m_List.push_back(in_Item);
	++m_Count;
}

// OFFSET: 0x00445390
// FUNCTION: fn_02230
int CImitationExchangeInventory::Check(const lcItem in_Item)
{
	this->Add(in_Item);
	return m_Count > 10 ? RESULT_PLACE : RESULT_OK;
}
