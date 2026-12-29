// LTCG passes `this` on the stack to the constructor and in edi to Insert, Remove and Post.
#include "N3MessageMgr.h"
#include "N3Inter.h"
#include "N3SyncObject.h"
#include "NSystemAsb6.h"
#include "NMessageMgr.h"
#include "NSystemAsb6.h"
#include <new>

N3MessageMgr* N3MessageMgr::m_cpSelf = NULL;

// OFFSET: 0x007543BB
// FUNCTION: fn_21798
N3MessageMgr::N3MessageMgr()
{
	m_bOK = false;
	::InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x007543FC
// FUNCTION: fn_21799
N3MessageMgr::~N3MessageMgr()
{
	::DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0075447C
// FUNCTION: fn_21801
bool N3MessageMgr::CreateInstance()
{
	m_cpSelf = new (std::nothrow) N3MessageMgr();
	if (m_cpSelf == NULL)
		return false;
	if (!m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x007544DD
// FUNCTION: fn_21802
void N3MessageMgr::DestroyInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x007544F5
// FUNCTION: fn_21803
bool N3MessageMgr::Insert(const unsigned int in_hID, N3Inter* in_cpInter)
{
	NSYSTEM::NSyncObject sync(m_CS);
	OBJCONTAINER::value_type value(in_hID, in_cpInter);
	std::pair<OBJCONTAINERITOR, bool> ret = m_ObjContainer.insert(value);
	return ret.second;
}

// OFFSET: 0x007545BF
// FUNCTION: fn_21805
void N3MessageMgr::Remove(const unsigned int in_hID, N3Inter* in_cpInter)
{
	NSYSTEM::NSyncObject sync(m_CS);
	OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_hID);
	if (itor == m_ObjContainer.end())
		return;
	if (itor->second != in_cpInter)
		return;
	m_ObjContainer.erase(itor);
}

// OFFSET: 0x00754555
// FUNCTION: fn_21804
bool N3MessageMgr::Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam,
	const unsigned int in_lParam)
{
	NSYSTEM::NSyncObject sync(m_CS);
	OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_ToInter);
	if (itor == m_ObjContainer.end())
		return false;
	itor->second->Receive(in_Msg, in_wParam, in_lParam);
	return true;
}

// OFFSET: 0x0076AF4C
// FUNCTION: fn_22409
bool NMessageMgr::Insert(const unsigned int in_hID, NSYSTEM::NInter* in_cpInter)
{
	N3SyncObject sync(m_CS);
	OBJCONTAINER::value_type value(in_hID, in_cpInter);
	std::pair<OBJCONTAINERITOR, bool> ret = m_ObjContainer.insert(value);
	return ret.second;
}

// OFFSET: 0x0076AFAC
// FUNCTION: fn_22410
void NMessageMgr::Remove(const unsigned int in_hID, NSYSTEM::NInter* in_cpInter)
{
	N3SyncObject sync(m_CS);
	OBJCONTAINER::const_iterator itor = m_ObjContainer.find(in_hID);
	if (itor == m_ObjContainer.end())
		return;
	if (itor->second != in_cpInter)
		return;
	m_ObjContainer.erase(itor);
}

#include "NMessageMgrAsb6.inl"
#include "NSystemAsb6.inl"
