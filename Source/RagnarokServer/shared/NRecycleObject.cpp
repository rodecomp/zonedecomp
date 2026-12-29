// NRecycleObject and NRecycleObjectPoolMgr (NRecycleObject.h). ASB7 only.
#include "NRecycleObject.h"

// OFFSET: 0x006C579A
// FUNCTION: fn_17807
NRecycleObject::NRecycleObject(const std::string in_Name) : m_Name(in_Name)
{
}

// FOLDED: fn_00152
const std::string NRecycleObject::GetName() const
{
	return m_Name;
}

// OFFSET: 0x0076EAB1
// FUNCTION: fn_22498
NRecycleObject* NRecycleObjectPoolMgr::Alloc(const std::string in_Name)
{
	stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
	if (iter == m_PoolMap.end())
		return NULL;
	return iter->second->Alloc();
}

// OFFSET: 0x0076EAFB
// FUNCTION: fn_22499
bool NRecycleObjectPoolMgr::Free(const std::string in_Name, NRecycleObject* in_pObject)
{
	stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
	if (iter == m_PoolMap.end())
		return false;
	return iter->second->Free(in_pObject);
}

NRecycleObjectPoolMgr::~NRecycleObjectPoolMgr()
{
}
