#include "NAsyncDBWork.h"
#include "NAsyncWork.h"
#include "NSystemAsb6.h"

// OFFSET: 0x0076E739
// FUNCTION: fn_22486
NAsyncWorkResponseQueue::NAsyncWorkResponseQueue()
{
	m_bOK = false;
	InitializeCriticalSection(&m_CS);
	m_bOK = true;
}

// OFFSET: 0x0076E7CF
// FUNCTION: fn_22488
NAsyncWorkResponseQueue::~NAsyncWorkResponseQueue()
{
	DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0076E923
// FUNCTION: fn_22491
void NAsyncWorkResponseQueue::Put(const NAsyncWorkPtr& in_Work)
{
	NSYSTEM::NSyncObject sync(m_CS);
	m_List.push_back(in_Work);
}

// OFFSET: 0x0076E848
// FUNCTION: fn_22490
std::pair<bool, NAsyncWorkPtr> NAsyncWorkResponseQueue::Get()
{
	NSYSTEM::NSyncObject sync(m_CS);
	if (m_List.empty())
		return std::make_pair(false, NAsyncWorkPtr(NULL, ""));

	NAsyncWorkPtr work(m_List.front());
	m_List.pop_front();
	return std::make_pair(true, work);
}
