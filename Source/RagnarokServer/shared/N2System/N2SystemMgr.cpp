

#include "../stdafx.h"
#include "N2SystemMgr.h"
#include <assert.h>
#include "N2IDAllocator.h"
#include "N2InterMessageSystem.h"


N2SystemMgr* N2SystemMgr::m_cpSelf = NULL;

// OFFSET: 0x0076744D
// FUNCTION: fn_22274
N2SystemMgr::N2SystemMgr(void)
{
	m_bOK = false;

	if(false == Create()) return;
	m_bOK = true;
}

N2SystemMgr::~N2SystemMgr(void)
{
	Destory();
}

// FOLDED: fn_01124
const bool N2SystemMgr::isOK(void) const
{
	return m_bOK;
}


void N2SystemMgr::Destory(void)
{
	N2InterMessageSystem::DestoryInstance();
	N2IDAllocator::DestoryInstance();
}



// OFFSET: 0x007674C7
// FUNCTION: fn_22277
bool N2SystemMgr::Create(void)
{
	if(false == N2IDAllocator::CreateInstance()) return false;	
	if(false == N2InterMessageSystem::CreateInstance()) return false;

	return true;
}

/*
N2SystemMgr* N2SystemMgr::GetObj(void)
{
	assert(NULL != m_cpSelf);
	return m_cpSelf;
}
/**/

// OFFSET: 0x007674DF
// FUNCTION: fn_22278
bool N2SystemMgr::CreateInstance(void)
{
	assert(NULL == m_cpSelf);
	if(NULL != m_cpSelf) return false;

	m_cpSelf = new(nothrow) N2SystemMgr();
	if(NULL == m_cpSelf) return false;
	if(false == m_cpSelf->isOK()){ delete m_cpSelf; m_cpSelf=NULL; return false; }
	return true;
}

void N2SystemMgr::DestoryInstance(void)
{
	assert(NULL != m_cpSelf);
	if(NULL != m_cpSelf){ delete m_cpSelf; m_cpSelf=NULL; }
}

