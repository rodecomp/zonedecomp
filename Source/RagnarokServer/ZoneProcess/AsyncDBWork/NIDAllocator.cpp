// LTCG passes the constructor's `this` on the stack, Destory's in edi and the generator's Alloc and Free theirs in
// esi; GetGroupID(ID) takes the ID in eax.
#include "NIDAllocator.h"
#include "NSyncObject.h"

NIDAllocator* NIDAllocator::m_cpSelf = NULL;

// OFFSET: 0x006D511C
// FUNCTION: fn_18226
NIDAllocator::NIDAllocator()
{
	m_bOK = false;
	m_LastAlloGroupNum = 0;
	::InitializeCriticalSection(&m_CS);
	if (false == Create())
		return;
	m_bOK = true;
}

// OFFSET: 0x006D5238
// FUNCTION: fn_18228
NIDAllocator::~NIDAllocator()
{
	Destory();
	::DeleteCriticalSection(&m_CS);
}

// FOLDED: fn_18242
bool NIDAllocator::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D549E
// FUNCTION: fn_18235
void NIDAllocator::Destory()
{
	for (GROUPCONTAINERITOR itor = m_GroupContainer.begin(); itor != m_GroupContainer.end(); ++itor)
	{
		NIDGenerator* cpIDGenerator = itor->second;
		if (NULL != cpIDGenerator)
		{
			delete cpIDGenerator;
			cpIDGenerator = NULL;
		}
		itor->second = NULL;
	}
}

// OFFSET: 0x006D54EF
// FUNCTION: fn_18236
void NIDAllocator::Free(const std::string in_strGroupName, const unsigned int in_ID)
{
	NSyncObject sync(m_CS);
	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if (itor == m_GroupContainer.end())
		return;
	(itor->second)->Free(in_ID);
}

// OFFSET: 0x006D536C
// FUNCTION: fn_18232
unsigned int NIDAllocator::Alloc(const std::string in_strGroupName)
{
	NSyncObject sync(m_CS);
	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if (itor == m_GroupContainer.end())
		return 0;
	return (itor->second)->Alloc();
}

// OFFSET: 0x006D5611
// FUNCTION: fn_18241
bool NIDAllocator::RegisterGroup(const std::string in_strGroupName, const unsigned int in_MinID,
	const unsigned int in_MaxID)
{
	NSyncObject sync(m_CS);
	if (m_LastAlloGroupNum >= 0xff)
		return false;

	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if (itor != m_GroupContainer.end())
		return false;

	NIDGenerator* cpIDGenerator = new NIDGenerator(m_LastAlloGroupNum + 1, in_MinID, in_MaxID);
	if (NULL == cpIDGenerator)
		return false;
	if (false == cpIDGenerator->isOK())
	{
		delete cpIDGenerator;
		cpIDGenerator = NULL;
		return false;
	}

	std::pair<GROUPCONTAINERITOR, bool> ret = m_GroupContainer.insert(std::make_pair(in_strGroupName, cpIDGenerator));
	if (false == ret.second)
		return false;

	++m_LastAlloGroupNum;
	return true;
}

// FOLDED: fn_00608
bool NIDAllocator::Create()
{
	return true;
}

// OFFSET: 0x006D560B
// FUNCTION: fn_18240
NIDAllocator* NIDAllocator::GetObj()
{
	return m_cpSelf;
}

// OFFSET: 0x006D5433
// FUNCTION: fn_18234
bool NIDAllocator::CreateInstance()
{
	if (NULL != m_cpSelf)
		return false;
	m_cpSelf = new NIDAllocator();
	if (NULL == m_cpSelf)
		return false;
	if (false == m_cpSelf->isOK())
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
		return false;
	}
	return true;
}

// OFFSET: 0x006D54D7
// FUNCTION: fn_24744
void NIDAllocator::DestoryInstance()
{
	if (NULL != m_cpSelf)
	{
		delete m_cpSelf;
		m_cpSelf = NULL;
	}
}

// OFFSET: 0x006D5597
// FUNCTION: fn_18238
const int NIDAllocator::GetGroupID(const unsigned int in_ID)
{
	return in_ID >> 24;
}

// OFFSET: 0x006D55A4
// FUNCTION: fn_18239
const int NIDAllocator::GetGroupID(const std::string in_strGroupName)
{
	NSyncObject sync(m_CS);
	GROUPCONTAINERITOR itor = m_GroupContainer.find(in_strGroupName);
	if (itor == m_GroupContainer.end())
		return 0;
	return (itor->second)->GetGroupID();
}

// OFFSET: 0x006D516B
// FUNCTION: fn_18227
NIDAllocator::NIDGenerator::NIDGenerator(const unsigned int in_GroupID, const unsigned int in_MinID,
	const unsigned int in_MaxID)
	: m_GroupID(in_GroupID), m_MinID(in_MinID), m_MaxID(in_MaxID)
{
	m_bOK = false;

	if (m_GroupID <= 0)
		return;
	if (m_GroupID > 0xff)
		return;
	if (m_MinID <= 0)
		return;
	if (m_MaxID >= 0xffffff)
		return;
	if (m_MinID >= m_MaxID)
		return;

	for (unsigned int num = m_MinID; num <= m_MaxID; ++num)
	{
		unsigned int genID = (m_GroupID << 24) + (num & 0xffffff);
		std::pair<IDCONTAINERITOR, bool> ret = m_IDContainer.insert(std::make_pair(genID, false));
		if (false == ret.second)
			return;
		m_StandbyIDqueue.push(genID);
	}

	m_bOK = true;
}

// FOLDED: fn_18118
bool NIDAllocator::NIDGenerator::isOK() const
{
	return m_bOK;
}

// OFFSET: 0x006D529B
// FUNCTION: fn_18229
NIDAllocator::NIDGenerator::~NIDGenerator()
{
	IDCONTAINER& container = m_IDContainer;
	for (IDCONTAINERITOR itor = container.begin(); itor != container.end(); ++itor)
		itor->second = false;
}

// OFFSET: 0x006D53D6
// FUNCTION: fn_18233
unsigned int NIDAllocator::NIDGenerator::Alloc()
{
	if (true == m_StandbyIDqueue.empty())
		return 0;

	unsigned int allocID = m_StandbyIDqueue.front();
	IDCONTAINERITOR itor = m_IDContainer.find(allocID);
	if (itor == m_IDContainer.end())
		return 0;
	if (true == itor->second)
		return 0;

	itor->second = true;
	m_StandbyIDqueue.pop();
	return allocID;
}

// OFFSET: 0x006D5554
// FUNCTION: fn_18237
void NIDAllocator::NIDGenerator::Free(const unsigned int in_ID)
{
	IDCONTAINERITOR itor = m_IDContainer.find(in_ID);
	if (itor == m_IDContainer.end())
		return;
	if (false == itor->second)
		return;

	itor->second = false;
	m_StandbyIDqueue.push(in_ID);
}

