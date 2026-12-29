// CMVPInfo: LTCG folds g_mvpInfo, the one object (ZoneProcess2nd.cpp's in the base build), in for `this`. Monster
// names become jobs through g_monParameter.
#include "MVPInfo.h"
#include "AegisChanges.h"
#include "MonParameterMgr.h"
#include "DSNFiles.h"
#include <new>

extern char g_GlobaldbPWD[];


CMVPInfo::CMVPInfo()
{
}

CMVPInfo::~CMVPInfo()
{
	this->Reset();
}

// OFFSET: 0x0044DC1F
// FUNCTION: fn_02474
void CMVPInfo::Init()
{
	this->LoadInfoFromDB();
}

// OFFSET: 0x0044DECF
// FUNCTION: fn_02476
void CMVPInfo::Reset()
{
	std::map<unsigned long, MVPINFO*>::iterator iter = m_info.begin();
	while (iter != m_info.end())
	{
		delete iter->second;
		iter = m_info.erase(iter);
	}
}

#include "MVPInfoAsb6.inl"

// OFFSET: 0x0044DBCB
// FUNCTION: fn_02472
void CMVPInfo::AddInfo(unsigned long job, MVPINFO* info)
{
	m_info[job] = info;
}

// FOLDED: fn_02473
MVPINFO* CMVPInfo::GetInfo(unsigned long job)
{
	std::map<unsigned long, MVPINFO*>::iterator iter = m_info.find(job);
	if (iter != m_info.end())
		return iter->second;
	return NULL;
}

