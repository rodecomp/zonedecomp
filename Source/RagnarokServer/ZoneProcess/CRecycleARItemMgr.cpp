// CRecycleARItemMgr and CARItemPtr (ASB7, see the header).
#include "ITPMgr.h"  // first: ODBC.h brings winsock2.h before windows.h
#include "CRecycleARItemMgr.h"

// OFFSET: 0x00703468
// FUNCTION: fn_19356
CARItemPtr::CARItemPtr() : m_pItem(NULL)
{
}

// OFFSET: 0x00703421
// FUNCTION: fn_19354
CARItemPtr::CARItemPtr(IVItItem* in_pItem) : m_pItem(in_pItem)
{
	if (m_pItem != NULL)
		m_pItem->AddRef();
}

// OFFSET: 0x00703443
// FUNCTION: fn_19355
CARItemPtr::CARItemPtr(const CARItemPtr& in_Other)
{
	if (in_Other.m_pItem != NULL)
	{
		m_pItem = in_Other.m_pItem;
		m_pItem->AddRef();
	}
}

// OFFSET: 0x00703475
// FUNCTION: fn_19357
CARItemPtr::~CARItemPtr()
{
	if (m_pItem != NULL)
	{
		m_pItem->Release();
		if (m_pItem->GetRefCount() == 0)
		{
			CRecycleARItemMgr::GetObj()->Free(m_pItem);
			m_pItem = NULL;
		}
		else
			m_pItem->GetRefCount();  // the result is not used
	}
}

// OFFSET: 0x007034E2
// FUNCTION: fn_19358
void CARItemPtr::operator=(const CARItemPtr& in_Other)
{
	if (m_pItem != in_Other.m_pItem && in_Other.m_pItem != NULL)
	{
		if (m_pItem != NULL)
		{
			m_pItem->Release();
			if (m_pItem->GetRefCount() == 0)
			{
				CRecycleARItemMgr::GetObj()->Free(m_pItem);
				m_pItem = NULL;
			}
		}
		m_pItem = in_Other.m_pItem;
		m_pItem->AddRef();
	}
}

CRecycleARItemMgr* CRecycleARItemMgr::m_cpSelf = NULL;

// OFFSET: 0x00704AD4
// FUNCTION: fn_19426
CARItemPtr CRecycleARItemMgr::AllocBlankInventoryItem(const int in_Type)
{
	switch (in_Type)
	{
	case INVENTORYITEMTYPE_NORMALITEM:
		return CARItemPtr(m_NormalPool.Alloc());
	case INVENTORYITEMTYPE_NORMALARROWITEM:
		return CARItemPtr(m_ArrowPool.Alloc());
	case INVENTORYITEMTYPE_EQUIPITEM:
		return CARItemPtr(m_EquipPool.Alloc());
	case INVENTORYITEMTYPE_MONEYITEM:
		return CARItemPtr(m_MoneyPool.Alloc());
	case INVENTORYITEMTYPE_QUESTITEM:
		return CARItemPtr(m_QuestPool.Alloc());
	case INVENTORYITEMTYPE_CASHPOINTITEM:
		return CARItemPtr(m_CashPointPool.Alloc());
	}
	return CARItemPtr(NULL);
}

// OFFSET: 0x00704B70
// FUNCTION: fn_19427
CARItemPtr CRecycleARItemMgr::AllocInventoryItem(const ITEMID in_ITID, const short in_Count)
{
	switch (g_itpMgr.GetInventoryItemType(in_ITID))
	{
	case INVENTORYITEMTYPE_NORMALITEM:
		{
			IVItItem* const item = m_NormalPool.Alloc();
			if (item != NULL)
			{
				item->InitVirtual();
				item->m_ID = in_ITID;
				item->m_count = in_Count;
			}
			item->GetRefCount();  // the result is not used
			return CARItemPtr(item);
		}
	case INVENTORYITEMTYPE_NORMALARROWITEM:
		{
			IVItItem* const item = m_ArrowPool.Alloc();
			if (item != NULL)
			{
				item->InitVirtual();
				item->m_ID = in_ITID;
				item->m_count = in_Count;
			}
			item->GetRefCount();  // the result is not used
			return CARItemPtr(item);
		}
	case INVENTORYITEMTYPE_EQUIPITEM:
		{
			IVItItem* const item = m_EquipPool.Alloc();
			if (item != NULL)
			{
				item->InitVirtual();
				item->m_ID = in_ITID;
				item->m_count = in_Count;
			}
			item->GetRefCount();  // the result is not used
			return CARItemPtr(item);
		}
	case INVENTORYITEMTYPE_QUESTITEM:
		{
			IVItItem* const item = m_QuestPool.Alloc();
			if (item != NULL)
			{
				item->InitVirtual();
				item->m_ID = in_ITID;
				item->m_count = in_Count;
			}
			item->GetRefCount();  // the result is not used
			return CARItemPtr(item);
		}
	case INVENTORYITEMTYPE_CASHPOINTITEM:
		{
			IVItItem* const item = m_CashPointPool.Alloc();
			if (item != NULL)
			{
				item->InitVirtual();
				item->m_ID = in_ITID;
				item->m_count = in_Count;
			}
			item->GetRefCount();  // the result is not used
			return CARItemPtr(item);
		}
	}
	return CARItemPtr(NULL);
}

// OFFSET: 0x00704C5C
// FUNCTION: fn_19429
bool CRecycleARItemMgr::CreateInstance()
{
	if (m_cpSelf != NULL)
		return false;
	m_cpSelf = new(std::nothrow) CRecycleARItemMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->m_bOK)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	if (!m_cpSelf->Init())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x00704CE2
// FUNCTION: fn_19430
void CRecycleARItemMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x00704CFB
// FUNCTION: fn_19431
void CRecycleARItemMgr::Free(IVItItem* in_pItem)
{
	if (in_pItem == NULL)
		return;
	switch (in_pItem->GetType())
	{
	case INVENTORYITEMTYPE_NORMALITEM:
		m_NormalPool.Free(static_cast<IVItNormalItem*>(in_pItem));
		break;
	case INVENTORYITEMTYPE_NORMALARROWITEM:
		m_ArrowPool.Free(static_cast<IVItNormalArrowItem*>(in_pItem));
		break;
	case INVENTORYITEMTYPE_EQUIPITEM:
		m_EquipPool.Free(static_cast<IVItEquipItem*>(in_pItem));
		break;
	case INVENTORYITEMTYPE_MONEYITEM:
		m_MoneyPool.Free(static_cast<IVItMoneyItem*>(in_pItem));
		break;
	case INVENTORYITEMTYPE_QUESTITEM:
		m_QuestPool.Free(static_cast<IVItQuestItem*>(in_pItem));
		break;
	case INVENTORYITEMTYPE_CASHPOINTITEM:
		m_CashPointPool.Free(static_cast<IVItCashPointItem*>(in_pItem));
		break;
	}
}

// OFFSET: 0x00704D79
// FUNCTION: fn_19432
std::string CRecycleARItemMgr::GetName() const
{
	return "CRecycleARItemMgr";
}

// OFFSET: 0x00704DAC
// FUNCTION: fn_19433
int CRecycleARItemMgr::GetFreeCount() const
{
	if (this == NULL)
		return 0;
	return m_FreeCount;
}

// OFFSET: 0x00704DBA
// FUNCTION: fn_19434
int CRecycleARItemMgr::GetTotalCount() const
{
	if (this == NULL)
		return 0;
	return m_TotalCount;
}

// OFFSET: 0x00705202
// FUNCTION: fn_19445
bool CRecycleARItemMgr::Init()
{
	if (!m_NormalPool.Init())
		return false;
	if (!m_ArrowPool.Init())
		return false;
	if (!m_EquipPool.Init())
		return false;
	if (!m_QuestPool.Init())
		return false;
	if (!m_CashPointPool.Init())
		return false;
	if (!m_MoneyPool.Init())
		return false;
	return true;
}

// OFFSET: 0x0070528F
// FUNCTION: fn_19452
void CRecycleARItemMgr::Process()
{
	m_TotalCount = m_NormalPool.GetTotalCount() + m_ArrowPool.GetTotalCount() + m_EquipPool.GetTotalCount()
		+ m_QuestPool.GetTotalCount() + m_CashPointPool.GetTotalCount() + m_MoneyPool.GetTotalCount();
	m_FreeCount = m_NormalPool.GetFreeCount() + m_ArrowPool.GetFreeCount() + m_EquipPool.GetFreeCount()
		+ m_QuestPool.GetFreeCount() + m_CashPointPool.GetFreeCount() + m_MoneyPool.GetFreeCount();
}
