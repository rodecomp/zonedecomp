// LTCG passes `this` on the stack to the constructor and in eax to Init and Process.
#include "CPubScheduler.h"

CPubScheduler::CPubScheduler()
{
}

CPubScheduler::~CPubScheduler()
{
}

// FOLDED: fn_03459
void CPubScheduler::Init()
{
	m_JobContainer.clear();
}

// OFFSET: 0x00478197
// FUNCTION: fn_03460
void CPubScheduler::Process(unsigned long time, CPC* pc)
{
	std::multimap<unsigned long, CPubSchedulerJob>::iterator iter = m_JobContainer.begin();
	if (iter == m_JobContainer.end())
		return;
	if (iter->first > time)
		return;

	CPubSchedulerJob& job = iter->second;
	if (job.m_FuncPtr != NULL)
		job.m_FuncPtr(pc, &job);
	m_JobContainer.erase(iter);
}

