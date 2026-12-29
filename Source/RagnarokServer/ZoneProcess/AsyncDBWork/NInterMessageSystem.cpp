// LTCG passes `this` on the stack to the constructor, in edi to Insert and in ecx to Remove and PostInterMessage,
// and folds m_cpSelf into isOK. Every caller (NAsyncDBMgr, NAsyncDBThread: stand-ins) posts with in_Param 0, which
// LTCG propagates.
#include "NInterMessageSystem.h"
#include "NInter.h"
#include "NSyncObject.h"

NInterMessageSystem* NInterMessageSystem::m_cpSelf = NULL;

// OFFSET: 0x006D5974
// FUNCTION: fn_18254
NInterMessageSystem::NInterMessageSystem()
{
	m_bOK = false;
	::InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x006D59B5
// FUNCTION: fn_18255
NInterMessageSystem::~NInterMessageSystem()
{
	::DeleteCriticalSection(&m_CS);
}

// FOLDED: fn_18242
bool NInterMessageSystem::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D5AAF
// FUNCTION: fn_18259
NInterMessageSystem* NInterMessageSystem::GetObj()
{
	return m_cpSelf;
}

// OFFSET: 0x006D5A35
// FUNCTION: fn_18257
bool NInterMessageSystem::CreateInstance()
{
	m_cpSelf = new NInterMessageSystem();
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

// OFFSET: 0x006D5A97
// FUNCTION: fn_18258
void NInterMessageSystem::DestoryInstance()
{
	if (m_cpSelf != NULL)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006D5AB5
// FUNCTION: fn_18260
bool NInterMessageSystem::Insert(const unsigned int in_hID, NInter* in_cpInter)
{
	NSyncObject sync(m_CS);
	std::pair<IOBJCONTAINERITOR, bool> ret = m_InterObjContainer.insert(std::make_pair(in_hID, in_cpInter));
	return ret.second;
}

// OFFSET: 0x006D5B85
// FUNCTION: fn_18262
void NInterMessageSystem::Remove(const unsigned int in_hID, NInter* in_cpInter)
{
	NSyncObject sync(m_CS);
	IOBJCONTAINERITOR itor = m_InterObjContainer.find(in_hID);
	if (itor == m_InterObjContainer.end())
		return;
	if (itor->second != in_cpInter)
		return;
	m_InterObjContainer.erase(itor);
}

// OFFSET: 0x006D5B15
// FUNCTION: fn_18261
bool NInterMessageSystem::PostInterMessage(const unsigned int in_ToInter, const unsigned int in_FromInter,
	const unsigned long in_Msg, const int in_wParam, const int in_lParam, const int in_Param)
{
	NSyncObject sync(m_CS);
	IOBJCONTAINERITOR itor = m_InterObjContainer.find(in_ToInter);
	if (itor == m_InterObjContainer.end())
		return false;
	itor->second->PostInterMessage(in_FromInter, in_Msg, in_wParam, in_lParam, in_Param);
	return true;
}
