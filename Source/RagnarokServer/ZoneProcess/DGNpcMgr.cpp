// LTCG passes `this` on the stack to the constructor, in eax to Clear, in edx to AddInstantMap (the name in ecx) and
// in ebx to FindDunGeonBin.
#include <new>
#include "DGNpcMgr.h"
#include "DGNpcBin.h"

CDGNpcMgr* CDGNpcMgr::m_cpSelf = NULL;

// OFFSET: 0x00692A42
// FUNCTION: fn_16503
CDGNpcMgr::CDGNpcMgr()
{
	this->Clear();
}

// OFFSET: 0x00692A78
// FUNCTION: fn_16504
CDGNpcMgr::~CDGNpcMgr()
{
	this->Clear();
}

// OFFSET: 0x00692B7B
// FUNCTION: fn_16507
void CDGNpcMgr::Clear()
{
	// (the iterator never moves on: Gravity's)
	std::map<std::string, CDGNpcBin*>::iterator iter = m_map.begin();
	while (iter != m_map.end())
	{
		delete iter->second;
	}
	m_map.clear();
}

// OFFSET: 0x00692AF3
// FUNCTION: fn_16506
bool CDGNpcMgr::AddInstantMap(const char* name)
{
	if (this->FindDunGeonBin(name) == NULL)
	{
		CDGNpcBin* bin = new(std::nothrow) CDGNpcBin();
		if (bin != NULL && bin->LoadScriptBin(name))
		{
			m_map.insert(std::make_pair(name, bin));
			return true;
		}
	}
	return false;
}

// OFFSET: 0x00692BA2
// FUNCTION: fn_16508
CDGNpcBin* CDGNpcMgr::FindDunGeonBin(const char* name)
{
	std::map<std::string, CDGNpcBin*>::iterator iter;
	iter = m_map.find(name);
	if (iter != m_map.end())
		return iter->second;
	return NULL;
}

// OFFSET: 0x00692BF2
// FUNCTION: fn_16509
CDGNpcMgr* CDGNpcMgr::GetObj()
{
	if (m_cpSelf == NULL)
		m_cpSelf = new CDGNpcMgr();
	return m_cpSelf;
}
