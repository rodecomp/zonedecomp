// CPCMCStoreItemIV: a vending store's items (base build: PCMCStoreItemIV.obj). Each item added gets a store search
// ID (SSI_ID) from the store search list and its price; both go when the last of an index is sold or removed.
// Parameter names are ours.
#include "AegisChanges.h"
#include "SSIMgr.h"  // first: SSIListBase.h brings windows.h
#include <string.h>
#include "PCMCStoreItemIV.h"
#include "IVItItem.h"


// OFFSET: 0x00532F55
// FUNCTION: fn_06461
CPCMCStoreItemIV::CPCMCStoreItemIV()
{
}

// OFFSET: 0x00532F89
// FUNCTION: fn_06462
CPCMCStoreItemIV::~CPCMCStoreItemIV()
{
}

// OFFSET: 0x0053316A
// FUNCTION: fn_06470
void CPCMCStoreItemIV::Init()
{
	m_isMCStoreOpen = FALSE;
	m_MCStoreName[0] = '\0';
	m_extraInfo.erase(m_extraInfo.begin(), m_extraInfo.end());
	CPCItemInventory::Init();
}

// OFFSET: 0x0053300A
// FUNCTION: fn_06464
IVItItem* CPCMCStoreItemIV::Add(CARItemPtr item, int par1, int isIndexChangable)
{
	if (item == NULL)
		return NULL;
	MCSTORE_ITEMEXTRA_INFO extrainfo;
	extrainfo.price = par1;
	extrainfo.SSI_ID = STORE_SEARCH2::CStoreSearchMgr2::GetObj()->GeneratorSSI_ID();
	IVItItem* tempResult = CPCItemInventory::Add(item, par1, isIndexChangable);
	m_extraInfo[item->GetIndex()] = extrainfo;
	return tempResult;
}

// OFFSET: 0x00533094
// FUNCTION: fn_06465
int CPCMCStoreItemIV::Delete(short index)
{
	DeleteExtraInfo(index);
	return CPCItemInventory::Delete(index);
}

// OFFSET: 0x005330B1
// FUNCTION: fn_06466
int CPCMCStoreItemIV::Delete(short index, short count)
{
	if (CPCItemInventory::Delete(index, count))
	{
		if (SearchItemByIndex(index) == NULL)
			DeleteExtraInfo(index);
		return TRUE;
	}
	return FALSE;
}

// OFFSET: 0x00533197
// FUNCTION: fn_06471
CARItemPtr CPCMCStoreItemIV::Remove(short index, short count)
{
	CARItemPtr item = CPCItemInventory::Remove(index, count);
	if ((item).get() != NULL && SearchItemByIndex(index) == NULL)
		DeleteExtraInfo(index);
	return item;
}

// OFFSET: 0x00533118
// FUNCTION: fn_06468
int CPCMCStoreItemIV::GetPrice(short index)
{
	std::map<short, MCSTORE_ITEMEXTRA_INFO>::iterator iter;
	iter = m_extraInfo.find(index);
	if (iter != m_extraInfo.end())
		return iter->second.price;
	return 0;
}

// OFFSET: 0x005330EA
// FUNCTION: fn_06467
void CPCMCStoreItemIV::DeleteExtraInfo(short index)
{
	std::map<short, MCSTORE_ITEMEXTRA_INFO>::iterator iter;
	iter = m_extraInfo.find(index);
	if (iter != m_extraInfo.end())
		m_extraInfo.erase(iter);
}

// OFFSET: 0x0053321A
// FUNCTION: fn_06473
void CPCMCStoreItemIV::SetMCStoreName(const std::string in_Name)
{
	memcpy_s(m_MCStoreName, sizeof(m_MCStoreName), in_Name.c_str(),
		in_Name.size() > sizeof(m_MCStoreName) ? sizeof(m_MCStoreName) : in_Name.size());
	m_MCStoreName[in_Name.size() > sizeof(m_MCStoreName) - 1 ? sizeof(m_MCStoreName) - 1 : in_Name.size()] = '\0';
	m_isMCStoreOpen = TRUE;
}

// OFFSET: 0x005331ED
// FUNCTION: fn_06472
void CPCMCStoreItemIV::Reset()
{
	m_isMCStoreOpen = FALSE;
	m_MCStoreName[0] = '\0';
	m_extraInfo.erase(m_extraInfo.begin(), m_extraInfo.end());
	CPCItemInventory::Reset();
}

// OFFSET: 0x00533141
// FUNCTION: fn_06469
const unsigned long CPCMCStoreItemIV::GetSSI_ID(const short index)
{
	std::map<short, MCSTORE_ITEMEXTRA_INFO>::iterator iter;
	iter = m_extraInfo.find(index);
	if (m_extraInfo.end() == iter)
		return 0;
	return iter->second.SSI_ID;
}
