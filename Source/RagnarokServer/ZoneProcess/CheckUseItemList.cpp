// LTCG passes `this` on the stack to the constructor and destructor, in edi to AddItemID_Create and in esi to
// IsLimited_Create.
#include <new>
#include "CheckUseItemList.h"

CCheckUseItemList* CCheckUseItemList::m_self = NULL;

// OFFSET: 0x0042F671
// FUNCTION: fn_01507
CCheckUseItemList::CCheckUseItemList()
{
}

// OFFSET: 0x0042F693
// FUNCTION: fn_01508
CCheckUseItemList::~CCheckUseItemList()
{
	m_createItemList.clear();
}

// OFFSET: 0x0042F702
// FUNCTION: fn_01510
bool CCheckUseItemList::CreateInstance()
{
	m_self = new(std::nothrow) CCheckUseItemList();
	if (m_self == NULL)
		return false;
	return true;
}

// OFFSET: 0x0042F743
// FUNCTION: fn_01511
void CCheckUseItemList::DestroyInstance()
{
	if (m_self != NULL)
		delete m_self;
	m_self = NULL;
}

// OFFSET: 0x0042F6E5
// FUNCTION: fn_01509
void CCheckUseItemList::AddItemID_Create(ITEMID in_ITID)
{
	m_createItemList[in_ITID] = 1;
}

// OFFSET: 0x0042F768
// FUNCTION: fn_01512
bool CCheckUseItemList::IsLimited_Create(ITEMID in_ITID)
{
	std::map<ITEMID, char>::iterator iter = m_createItemList.find(in_ITID);
	if (iter == m_createItemList.end())
		return false;
	return true;
}
