#include "stdafx.h"



#include "N2InterMessageSystem.h"
#include <assert.h>

N2InterMessageSystem* N2InterMessageSystem::m_cpSelf = NULL;

// OFFSET: 0x0077E9DE
// FUNCTION: fn_23001
N2InterMessageSystem::N2InterMessageSystem(void)
{
	m_bOK=false;

	::InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0077EA1F
// FUNCTION: fn_23002
N2InterMessageSystem::~N2InterMessageSystem(void)
{
	::DeleteCriticalSection(&m_CS);
}



// OFFSET: 0x006D5708
// FUNCTION: fn_18242
bool N2InterMessageSystem::isOK(void) const
{
	return m_bOK;
}


/*
N2InterMessageSystem* N2InterMessageSystem::GetObj(void)
{
	assert(NULL != m_cpSelf);
	return m_cpSelf;
}
/**/

// OFFSET: 0x0077EA9F
// FUNCTION: fn_23004
bool N2InterMessageSystem::CreateInstance(void)
{
	assert(NULL == m_cpSelf);
	m_cpSelf = new N2InterMessageSystem();
	if(NULL == m_cpSelf) return false;
	if(false == m_cpSelf->isOK()){ delete m_cpSelf; m_cpSelf=NULL; return false; }
	return true;
}



void N2InterMessageSystem::DestoryInstance(void)
{
	assert(NULL != m_cpSelf);
	if(NULL != m_cpSelf){ delete m_cpSelf; m_cpSelf=NULL; }
}


