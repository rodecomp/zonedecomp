// LTCG folds g_buffInfoMgr, the one object (ZoneProcess2nd.cpp), into the destructor and Reset.
#include "BuffInfoMgr.h"


// OFFSET: 0x006BB23E
// FUNCTION: fn_17423
CBuffInfoMgr::~CBuffInfoMgr()
{
	this->Reset();
}

// OFFSET: 0x006BB307
// FUNCTION: fn_17425
void CBuffInfoMgr::Reset()
{
	std::map<int, CBuffInfo*>::iterator iter = m_buffInfoMap.begin();
	while (iter != m_buffInfoMap.end())
	{
		CBuffInfo* info = iter->second;
		if (info != NULL)
			delete info;
		++iter;
	}
	m_buffInfoMap.clear();
	m_buffInfoNames.clear();
}

