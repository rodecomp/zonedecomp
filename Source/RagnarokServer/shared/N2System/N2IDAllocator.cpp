#include "stdafx.h"

#include "N2IDAllocator.h"
#include <assert.h>

N2IDAllocator* N2IDAllocator::m_cpSelf = NULL;

// OFFSET: 0x0077E858
// FUNCTION: fn_22996
N2IDAllocator::N2IDAllocator(void)
{
	m_bOK = false;
	::InitializeCriticalSection(&m_CS);
	if(false == Create()) return;

	m_bOK = true;
}

// OFFSET: 0x0077E8A4
// FUNCTION: fn_22997
N2IDAllocator::~N2IDAllocator(void)
{
	Destroy();
	::DeleteCriticalSection(&m_CS);

}

// OFFSET: 0x0077E9A5
// FUNCTION: fn_23000
void N2IDAllocator::Destroy(void)
{
	for(GROUPCONTAINERITOR itor = m_GroupContainer.begin(); itor != m_GroupContainer.end(); ++itor){
		N2IDGenerator* cpIDGenerator = itor->second;
		if(NULL != cpIDGenerator){ delete cpIDGenerator; cpIDGenerator=NULL; }
		itor->second=NULL;
	}
}


// FOLDED: fn_00608
bool N2IDAllocator::Create(void)
{
	return true;
}

/*
N2IDAllocator* N2IDAllocator::GetObj(void)
{
	assert(NULL != m_cpSelf);
	return m_cpSelf;
}
/**/


// OFFSET: 0x0077E929
// FUNCTION: fn_22999
bool N2IDAllocator::CreateInstance(void)
{
	assert(NULL == m_cpSelf);
	if(NULL != m_cpSelf) return false;
	m_cpSelf = new N2IDAllocator();
	if(NULL == m_cpSelf) return false;
	if(false == m_cpSelf->isOK()){ delete m_cpSelf; m_cpSelf=NULL; return false; }
	return true;
}


// OFFSET: 0x0077E98D
// FUNCTION: fn_24750
void N2IDAllocator::DestoryInstance(void)
{
	assert(NULL != m_cpSelf);
	if(NULL != m_cpSelf){ delete m_cpSelf; m_cpSelf=NULL; }

}


/*
const int N2IDAllocator::GetGroupID(const unsigned int in_ID)
{
	return (in_ID >> 24) & 0xff;
}
/**/

/*
const int N2IDAllocator::GetGroupID(const string in_strGroupName)
{
	N2SyncObject sync(m_CS);
	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if(itor == m_GroupContainer.end()){ 		
		assert(false);  
		return 0; 
	}
	return (itor->second)->GetGroupID();
}
/**/


/*
const bool   N2IDAllocator::IsGroup(const unsigned int in_ID,const string in_strGroupName)
{
	N2SyncObject sync(m_CS);
	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if(itor == m_GroupContainer.end()){ 		
		assert(false);  
		return false;
	}
	return (GetGroupID(in_ID) == (itor->second)->GetGroupID());
}
/**/


/*
const string N2IDAllocator::GetGroupName(const unsigned int in_ID)
{

	N2SyncObject sync(m_CS);
	const int GroupID = GetGroupID(in_ID);
	for(GROUPCONTAINERITOR iter = m_GroupContainer.begin(); iter !=  m_GroupContainer.end(); ++iter){
		if(GroupID == (iter->second)->GetGroupID()) return iter->first;
	}
	return string("unknown");
}
/**/


